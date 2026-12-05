<!-- =========== ai-ds add begin =========== -->
# 日志系统 v1 实施规划

> 对应设计：[`design-log-system.md`](design-log-system.md)。
> 本规划只覆盖 **v1**：帧编解码 + 任务环 + UART DMA + 过滤/统计 + Memory 后端。
> v2（ISR 环、RTT、崩溃保存）与 v3（Flash 持久化、解析工具）不在本阶段。
> 代码由你实现；本文只给顺序、接口、验收和坑。

---

## 1. v1 范围与完成标准

| 项 | 内容 |
|---|---|
| 输入 | `LOG_x(mod, fmt, ...)` 文本日志 |
| 输出 | UART1 @921600，DMA 发送；Memory 后端用于单测 |
| 能力 | 5 级过滤、模块级过滤、编译期裁剪、溢出计数、`LOG_FLUSH`、统计查询 |
| 不做 | ISR 事件、RTT、Flash、崩溃保存、RTC 时间同步 |

**完成标准**：

1. 1 ms 任务里打一条文本日志，任务周期抖动 < 5 µs；
2. 连续 10 万条不丢（`dropped == 0`），或丢时有准确计数；
3. 串口输出的帧可被 PC 脚本按帧格式解析；
4. `component/ringbuffer` 与帧编解码在 PC 上单测通过。

---

## 2. 文件清单

```
component/ringbuffer/
├── include/rb.h
├── src/rb.c
└── README.md

service/log/
├── include/log.h          # 对外 API（LOG_x / LOG_EVENT / LOG_FLUSH / stats）
├── include/log_cfg.h      # 级别、模块、队列大小、帧上限、波特率
├── include/log_frame.h    # 帧布局、CRC8、编解码
├── src/log_frame.c
├── src/log_core.c         # 过滤、格式化、入队、消费、统计
├── src/log_backend.c      # 后端注册、分发、Memory 后端
├── src/log_compat.c       # LOG_Print 兼容包装
└── README.md
```

**与官方 LOG 的关系**：建议直接替换 `service/log/include/log.h` 与 `src/log.c`，在 `log_compat.c` 里保留 `LOG_Print(fmt, ...)` 兼容包装；`app/src/main.c` 不改。若你想保留官方文件，则新 API 改名为 `logsys.h`，但两套宏容易冲突，不推荐。

---

## 3. 分步实施

### Step 0：配置与骨架（0.5 天）

- 建上述目录；`log_cfg.h` 先写死常量：

```c
#define LOG_TASK_RING_SIZE   4096u
#define LOG_ISR_RING_SIZE    1024u
#define LOG_FRAME_MAX        252u
#define LOG_TEXT_MAX         120u
#define LOG_UART_BAUD        921600u
#define LOG_MOD_MAX          16u
```

- 级别：`FATAL=0, ERROR=1, WARN=2, INFO=3, DEBUG=4`；
- 模块：`SYS, SPI, CAN, MODBUS, FSM, LOG, OTA, PARAM, WDG`；
- CMake 增加 include：`component/ringbuffer/include`。

**验收**：工程能编译（空实现）。

---

### Step 1：SPSC 环形缓冲（1 天）

`rb.h`：

```c
typedef struct rb_s {
    uint8_t *buf;
    uint32_t size;      // 2 的幂
    volatile uint32_t head;  // 写
    volatile uint32_t tail;  // 读
} rb_t;

void     rb_init(rb_t *rb, uint8_t *buf, uint32_t size);
uint32_t rb_free(const rb_t *rb);
uint32_t rb_used(const rb_t *rb);
uint32_t rb_write(rb_t *rb, const uint8_t *data, uint32_t len);
uint32_t rb_read(rb_t *rb, uint8_t *data, uint32_t len);
void     rb_reset(rb_t *rb);
```

要点：

- `size` 必须是 2 的幂，索引用 `& (size-1)`；
- 单生产者只改 `head`，单消费者只改 `tail`，不需要锁；
- 写完数据再更新 `head`（release），读侧先读 `head` 再读数据；必要时 `__DMB()`；
- `rb_write` 空间不足时**整条丢弃**并返回 0，不写半条。

**PC 单测**：空/满、回绕、随机读写比对、1 万次压力。

---

### Step 2：帧编解码（1 天）

`log_frame.h`：

```c
#define LOG_SYNC 0xAAu
typedef struct log_frame_s {
    uint8_t  mod;
    uint8_t  level;
    uint8_t  evt;
    uint32_t ts_ms;
    uint16_t len;        // payload 长度
    const uint8_t *payload;
} log_frame_t;

uint16_t log_frame_encode(const log_frame_t *f, uint8_t *out, uint16_t cap);
int      log_frame_decode(const uint8_t *buf, uint16_t len, log_frame_t *out);
int      log_frame_resync(const uint8_t *buf, uint16_t len);  // 返回下一个 0xAA 偏移
uint8_t  log_crc8(const uint8_t *data, uint16_t len);
```

要点：

- 布局：`SYNC|LEN|TS(4)|MOD|LVL|EVT|PARAMS|CRC8`；
- `LEN` = 后续字节数（不含 SYNC/LEN），最大 242；
- CRC8 多项式 `0x07`，覆盖 `LEN..PARAMS`；
- 解码必须校验：`SYNC`、`LEN` 与缓冲长度、CRC；任一失败返回负值；
- 文本日志：`EVT=0`，payload 为 UTF-8；
- 二进制事件：`EVT≠0`，payload 为定长参数。

**PC 单测**：已知向量、截断帧、坏 CRC、连续多帧、半帧后重同步。

---

### Step 3：生产者（1.5 天）

`log.h` 对外：

```c
#define LOGD(mod, fmt, ...)  log_write_text((mod), LOG_LVL_DEBUG, fmt, ##__VA_ARGS__)
#define LOGI(mod, fmt, ...)  log_write_text((mod), LOG_LVL_INFO,  fmt, ##__VA_ARGS__)
#define LOGW(mod, fmt, ...)  log_write_text((mod), LOG_LVL_WARN,  fmt, ##__VA_ARGS__)
#define LOGE(mod, fmt, ...)  log_write_text((mod), LOG_LVL_ERROR, fmt, ##__VA_ARGS__)
#define LOGF(mod, fmt, ...)  log_write_text((mod), LOG_LVL_FATAL, fmt, ##__VA_ARGS__)
```

实现顺序：

1. 编译期过滤：`if (lvl > LOG_COMPILE_LEVEL) return;`
2. 模块级过滤：`if (lvl > g_mod_level[mod]) return;`
3. 采样/限速（v1 可先只做每模块每秒上限）；
4. `vsnprintf` 到栈缓冲 `char text[LOG_TEXT_MAX]`；**禁止 `%f`**；
5. 组帧（`EVT=0`）→ `rb_write`；
6. 失败：`g_stats.dropped[mod]++`；成功：`total++`。

要点：

- 格式化在临界区外；v1 裸机单生产者，入队不需要关中断；
- `vsnprintf` 返回值 ≥ `LOG_TEXT_MAX` 时截断，仍发已写部分；
- 时间戳通过 `bsp_time_tick_ms()` 获取（弱符号，未实现时返回 0）。

**验收**：任务里 `LOGI(MOD_SYS, "boot %u", n)` 不阻塞；用 GPIO 翻转测 <15 µs。

---

### Step 4：消费者与后端（1.5 天）

`log_backend.h`：

```c
typedef struct log_backend_s {
    const char *name;
    int  (*init)(void);
    int  (*write)(const uint8_t *frame, uint16_t len);
    void (*flush)(void);
    uint8_t min_level;
} log_backend_t;

int log_backend_register(const log_backend_t *b);
void log_poll(void);       // 主循环调用
void log_flush(void);      // 排空，带超时
```

`log_poll()` 流程：

1. 从任务环读一条帧（v1 只有任务环）；
2. `log_frame_decode`；失败则 `log_frame_resync` 跳过错帧，`crc_err++`；
3. 遍历后端，`entry.level <= backend->min_level` 才 `write`；
4. 直到环空或达到单次上限（防止饿死业务）。

Memory 后端（单测用）：存最近 64 帧，提供 `memory_backend_count()` / `memory_backend_get(i)`。

UART 后端（你实现 bsp）：

```c
bool bsp_log_uart_write(const uint8_t *buf, uint16_t len);  // 非阻塞
```

`write()` 返回 0 表示已接受，非 0 表示丢弃（计数）。

**验收**：Memory 后端能拿到帧；UART 后端发送 1 万帧无丢。

---

### Step 5：兼容与集成（0.5 天）

- `log_compat.c`：

```c
void LOG_Print(const char *format, ...)
{
    va_list ap;
    va_start(ap, format);
    log_write_text_v(MOD_LOG, LOG_LVL_INFO, format, ap);
    va_end(ap);
}
```

- `app/src/main.c` 不改；
- CMake 确认 `component/*/src`、`service/*/src` 已收集；新增 include 路径；
- bsp 把 USART1 波特率改为 **921600**（你的活）。

---

### Step 6：验证（1 天）

| 测试 | 方法 | 通过标准 |
|---|---|---|
| 单元测试 | PC 编译 `rb.c + log_frame.c` + 测试 main | 全部断言通过 |
| 编译期裁剪 | `LOG_COMPILE_LEVEL=INFO`，反汇编查 DEBUG 字符串 | 字符串不存在 |
| 延迟 | GPIO 翻转包住 `LOGI`，示波器/逻辑分析仪 | <15 µs |
| 吞吐 | 1 万条连续日志，统计 `dropped` | dropped=0（921600 下） |
| 长稳 | 跑 1 小时典型日志 | `high_water < 70%`，dropped=0 |
| 解析 | PC 脚本按帧格式解析串口数据 | 帧完整、CRC 全通过 |

---

## 4. 接口契约（v1）

| 方向 | 接口 | 说明 |
|---|---|---|
| 上层 → 日志 | `LOG_x` / `LOG_Print` | 不返回值，调用者不处理错误 |
| 日志 → bsp | `bsp_log_uart_write(buf,len)` | 非阻塞，返回是否接受 |
| 日志 → bsp | `bsp_time_tick_ms()` | 毫秒 tick，弱符号 |
| 日志 → bsp | `log_port_lock/unlock()` | v1 空实现；RTOS 阶段换 mutex |

---

## 5. 常见坑

| 坑 | 处理 |
|---|---|
| `vsnprintf` 用了 `%f` | 禁止；定点数转整数打印 |
| 帧长超过 255 | `LOG_TEXT_MAX` 限 120，编码时截断 |
| 环回绕写半条 | `rb_write` 空间不足直接返回 0 |
| 串口输出交错 | v1 单生产者 + 单消费者，天然有序；RTOS 才需 mutex |
| newlib 缓冲 | 不走 `printf`，UART 后端直接写 DMA，无缓冲问题 |
| ISR 里调用文本日志 | v1 禁止；v2 提供 `LOG_EVENT` |
| 丢帧无感知 | 每条失败都进 `stats.dropped[mod]`，并周期性输出 `LOG LOST` |

---

## 6. 提交建议

按 Step 分批提交，每个 Step 一个提交：

```
feat(log): 新增 SPSC 环形缓冲（component/ringbuffer）
feat(log): 帧编解码与 CRC8
feat(log): 文本日志生产者与模块过滤
feat(log): 消费者、后端注册与 Memory 后端
refactor(log): 用新核心替换官方 LOG，保留 LOG_Print 兼容
```

---

## 7. 为 v2/v3 预留

- `log_write_event(mod, evt, args...)`：v1 可先留空实现；
- `log_poll()` 里预留 ISR 环分支；
- 后端注册表预留 RTT/RAM/Flash 槽位；
- 帧格式不再变，v2/v3 只加后端和事件表。
<!-- =========== ai-ds add end =========== -->
