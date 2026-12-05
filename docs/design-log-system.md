<!-- =========== ai-ds add begin =========== -->
# 管理核日志系统设计（定稿）

> 适用范围：`mgr`（APM32F407VGT7，168 MHz，128 KB RAM）。
> 目标：**高度异步、阻塞最小、可定位问题**；裸机能跑，迁 RT-Thread 只换三个钩子。
> 定位：基础设施层，与 OS 抽象、时间服务同级，不属于任何业务模块。

---

## 1. 设计目标与约束

| 项 | 要求 |
|---|---|
| 生产者阻塞 | 任务内文本日志 ≤15 µs；ISR 事件 ≤5 µs |
| 最坏关中断 | v1 裸机为 0（SPSC）；RTOS 多任务时仅包 memcpy |
| 内存 | 全静态，启动后不 malloc |
| 失败安全 | 日志失败不影响业务；不递归、不死锁 |
| 可定位 | 时间戳、模块过滤、结构化事件、掉电/崩溃保留 |
| 可移植 | 裸机 / RT-Thread 共用核心，只换锁、唤醒、时间 |

**明确不做**：浮点格式化、日志内动态分配、在 HardFault 里调用日志、在 ISR 里格式化字符串、完整文件系统。

---

## 2. 总体架构

```
任务                           ISR
 │ LOG_x()                     │ LOG_EVENT()
 ▼                             ▼
[前端] 编译期级别 → 模块级别 → 采样/限速
 │ 文本：vsnprintf（禁浮点）    │ 二进制：只写参数
 ▼                             ▼
[任务环 4KB]                [ISR 环 1KB]
 │ SPSC（v1 无锁）              │ SPSC 无锁
 └──────────┬──────────────────┘
            ▼
     [消费者 log_poll()]
            │
   ┌────────┼─────────┬──────────┬─────────┐
   ▼        ▼         ▼          ▼         ▼
 UART DMA   RTT     RAM crash   Flash    Memory(单测)
 现场       开发     崩溃兜底     持久化
```

三层职责：

| 层 | 职责 |
|---|---|
| 前端 | 过滤、格式化（仅文本）、组帧、入队 |
| 核心 | 环形缓冲、帧编解码、溢出统计、后端分发 |
| 后端 | 具体输出通道；必须非阻塞；各自有 `min_level` |

---

## 3. 统一帧格式

在参考实现 `SYNC|LEN|TS|MOD|LVL|EVT_ID(2B)|PARAMS|CRC` 的基础上，去掉模块字段的重复：

| 偏移 | 长度 | 字段 | 说明 |
|---|---|---|---|
| 0 | 1 | `SYNC` | 固定 `0xAA`，失步后按此重同步 |
| 1 | 1 | `LEN` | 后续字节数（不含 SYNC/LEN），≤242 |
| 2 | 4 | `TS` | tick 毫秒，小端 |
| 6 | 1 | `MOD` | 模块 ID |
| 7 | 1 | `LVL` | 0=FATAL 1=ERROR 2=WARN 3=INFO 4=DEBUG |
| 8 | 1 | `EVT` | 模块内事件号；完整事件 ID = `(MOD << 8) | EVT` |
| 9 | N | `PARAMS` | `EVT=0` 时为文本；否则为定长二进制参数 |
| 9+N | 1 | `CRC8` | 覆盖 `LEN..PARAMS`，多项式 `0x07` |

- 最大帧 **252 B**（≤ Flash 页 256 B，保证单次写入）；
- 文本与二进制**共用一种帧**，解析器只写一套；
- 事件表用 `(MOD, EVT)` 索引，新增事件不改解析器，只更新表。

### 3.1 模块与事件

```c
typedef enum log_module_e {
    MOD_SYS = 0, MOD_SPI, MOD_CAN, MOD_MODBUS,
    MOD_FSM, MOD_LOG, MOD_OTA, MOD_PARAM, MOD_WDG,
    MOD_MAX
} log_module_t;
```

事件示例（`EVT` 低字节）：

| 事件 | 含义 | 参数 |
|---|---|---|
| `EVT_STATE_CHANGE` | 状态迁移 | from, to, reason |
| `EVT_FRAME_TIMEOUT` | 核间帧超时 | seq, elapsed_ms |
| `EVT_CAN_RX_ERR` | CAN 接收错误 | err_cnt, last_id |
| `EVT_MODBUS_TIMEOUT` | 轮询超时 | addr, retry |
| `EVT_TIME_SYNC` | 时间同步点 | rtc_epoch, tick |
| `0x00` | 文本日志 | UTF-8 文本 |

---

## 4. 生产者路径

### 4.1 文本路径（任务）

1. 编译期 `LOG_COMPILE_LEVEL` 过滤；
2. 运行期 `g_mod_level[MOD]` 过滤；
3. 采样/限速检查；
4. `vsnprintf` 到栈上缓冲（**禁止 `%f`**，定点数用整数+缩放）；
5. 组帧、入任务环。

### 4.2 事件路径（ISR / 高频点）

只写 `MOD/EVT/参数`，不格式化、不加锁；参数按事件表定义为定长整数。

```c
LOG_EVENT(MOD_CAN, EVT_CAN_RX_ERR, err_cnt, last_id);
```

### 4.3 采样与限速

```c
LOG_SAMPLE(MOD_SPI, 100, "seq=%u", seq);   // 每 100 次记一条
```

每模块维护 `{max_per_sec, count, last_sec}`；超限只累加 `suppressed`，不阻塞、不刷屏。

---

## 5. 日志内容规范

| 原则 | 做法 | 反例 |
|---|---|---|
| 记状态变迁 | `idle -> polling` | 每周期打印 `state=running` |
| 记决策点 | `retry>=MAX, give up` | 打印每一步执行 |
| 记 I/O 边界 | 收到/发出/返回值 | 只写"通信异常" |
| 记异常上下文 | 地址、重试次数、耗时 | 只写"read failed" |

ERROR 日志必须能回答：**在哪、对谁、什么值、试了几次、耗时多少**。

---

## 6. 队列与溢出

| 队列 | 生产者 | 消费者 | 大小 | 保护 |
|---|---|---|---|---|
| 任务环 | 主循环（裸机）/ 日志任务（RTOS） | 消费者 | 4 KB | v1 SPSC 无锁；RTOS 多任务加互斥 |
| ISR 环 | 仅 ISR | 消费者 | 1 KB | SPSC 无锁，不关中断 |

- **溢出**：丢弃新记录，`dropped[MOD]++`，消费者输出一条 `LOG LOST n`；
- **crash tail**：2 KB 独立环形区，始终覆盖写最近帧，panic/复位后保留；
- **失步恢复**：CRC 错或 `LEN` 越界时，消费者向后扫描 `0xAA` 重新对齐；
- 发布顺序：先拷贝帧，再更新写指针（release），消费者只读到已发布区域；必要时 `__DMB()`。

---

## 7. 后端

```c
typedef struct log_backend_s {
    const char *name;
    int  (*init)(void);
    int  (*write)(const uint8_t *frame, uint16_t len);  // 非阻塞
    void (*flush)(void);
    uint8_t min_level;
} log_backend_t;
```

| 后端 | 用途 | 要点 |
|---|---|---|
| UART DMA | 现场 | 921600；写入 1 KB DMA 发送环即返回；完成中断续传 |
| RTT | 开发 | 默认 Debug 开、Release 关（`LOG_USE_RTT`）；up 缓冲 **2 KB**；`SEGGER_RTT_WriteNoLock`；pyOCD 0.43.1 已验证 `pyocd rtt` 可用 |
| RAM crash | 崩溃 | 写 noinit 区，保留最近 2 KB |
| Flash | 持久化 | 只收 WARN 以上；扇区环（见第 9 节） |
| Memory | 单测 | 固定数组，PC 上验证帧与过滤 |

规则：

1. 后端失败只禁用自己并计数，不影响业务、不影响其它后端；
2. 各后端有独立 `min_level`：串口/ RTT 收全部，Flash 只收 WARN+；
3. `write()` 不得阻塞、不得调用日志 API（防递归）。

---

## 8. 时间戳

- 帧内只存 **4 B tick 毫秒**，生产者零开销；
- 每 60 s 或 RTC 校准后写一条 `EVT_TIME`：`rtc_epoch(4B) + tick(4B)`；
- 解析器用"最近 TIME 事件 + tick 差值"还原绝对时间；
- 无电池时，epoch 从 Flash 上次保存值恢复；
- 跨设备对齐（DSP/管理核）留到 v3，沿用同一 `EVT_TIME` 机制，通过 SPI 帧下发同步点。

---

## 9. Flash 持久化（v3）

```
Sector0 | Sector1 | ... | SectorN-1     环形，写满覆盖最旧
每个 Sector：Header(magic, seq, first_ts) + 若干帧 + 空闲区
```

| 设计点 | 做法 |
|---|---|
| 管理单位 | 4 KB 扇区；写满换下一扇区 |
| 扇区头 | `magic + seq + first_ts`，启动扫描取 `seq` 最大者为当前区 |
| 掉电原子性 | 每帧写完后写 1 B 完成标记；无标记视为无效 |
| 扇区切换 | 先确认当前扇区数据完整，再擦除最旧扇区 |
| 磨损均衡 | 环形写入本身即均衡；暂不做擦除计数 |
| 介质 | **W25Q80**（丝印 `BYT 25Q80ESTIG 2512`）：1 MB = 256 × 4 KB 扇区 |
| 容量估算 | 100 条/秒 × 20 B ≈ 160 MB/天 → 内部 Flash 不可行，必须 SPI Flash 或强过滤 |

**Flash 分区**（W25Q80，1 MB）：

| 地址范围 | 大小 | 用途 |
|---|---|---|
| `0x00000 – 0x0FFFF` | 64 KB（16 扇区） | 参数区（双备份） |
| `0x10000 – 0xFFFFF` | 960 KB（240 扇区） | 日志环形区；按 50 B/帧约 1.9 万帧 |

---

## 10. 崩溃保存（v2）

```c
typedef struct crash_dump_s {
    uint32_t magic;
    uint32_t r0, r1, r2, r3, r12, lr, pc, xpsr;
    uint32_t cfsr, hfsr, mmfar, bfar;
    uint32_t sp;
    uint32_t tail_len;
    uint8_t  tail[2048];   // crash tail 快照
} crash_dump_t;
```

- 放在 `.noinit` 段（链接脚本 `NOLOAD`），启动不清零；
- HardFault 里**不调用日志系统**，直接写结构体、置 magic、复位；
- 开机检测 magic → UART/RTT 输出 → 转存 Flash → 清零；
- 预留关键全局变量快照钩子。

---

## 11. 失败安全、初始化与可测试性

| 项 | 方案 |
|---|---|
| API 失败 | 返回 `void`；溢出丢弃；调用者不需要处理错误 |
| 内部错误 | 只累加 `g_log_internal_err`，绝不再打日志 |
| 初始化顺序 | 时钟/UART 就绪 → `log_init()` → 其它服务 → `log_storage_init()`（渐进式就绪） |
| 依赖方向 | `service/log` 只依赖 bsp 的"写字节/取时间"钩子，不依赖 app/device |
| 单测 | `component/ringbuffer` 与帧编解码 PC 单测；Memory 后端断言输出 |
| 统计 | `log_get_stats()`：total/dropped/suppressed/crc_err/backend_err/水位 |

---

## 12. 六层落位与接口

| 层 | 内容 |
|---|---|
| `component/ringbuffer/` | SPSC 字节环，纯 C，PC 可测 |
| `service/log/` | `log.h`（API）、`log_core.c`（过滤/组帧/入队）、`log_frame.c`（编解码/CRC8）、`log_backend.c`（注册/分发）、`backend_*.c` |
| `bsp/` | UART1 DMA 发送、SysTick/RTC、`.noinit` 段、HardFault 钩子 |
| `platform/` | SEGGER RTT 源码（第三方，只读） |
| `tools/` | `log_parser.py` + 事件表（由头文件生成） |

对上层只暴露：

```c
LOG_F/E/W/I/D(mod, fmt, ...);
LOG_EVENT(mod, evt, ...);
LOG_SAMPLE(mod, n, fmt, ...);
LOG_FLUSH();
LOG_PANIC(...);
log_set_level(mod, level);
log_get_stats(&stats);
```

bsp 需要提供（接口先定，实现按约定留给用户）：

```c
bool     bsp_log_uart_write(const uint8_t *buf, uint16_t len);  // 非阻塞，返回是否接受
uint32_t bsp_time_tick_ms(void);
bool     bsp_rtc_get_epoch(uint32_t *epoch);
```

---

## 13. 性能预算

| 场景 | 目标 |
|---|---|
| 级别过滤掉 | < 0.2 µs |
| 文本（≤120 B，无浮点） | 5–15 µs |
| 二进制事件 | 2–5 µs |
| 最坏临界区 | v1 裸机 0；RTOS 仅 memcpy |
| 日志 CPU 占用 | < 空闲时间 5% |
| RAM | 4 KB 任务环 + 1 KB ISR 环 + 2 KB crash tail + 1 KB DMA + 2 KB RTT ≈ **10 KB** |

---

## 14. 三期计划与验收

| 期 | 内容 | 验收 |
|---|---|---|
| v1 | 帧编解码 + 任务环 + UART DMA + 级别/模块过滤 + 统计 + Memory 后端单测 | 1 ms 任务打日志抖动 <5 µs；串口帧可被 Python 解析 |
| v2 | ISR 环 + 二进制事件 + RTT + 采样/限速 + noinit 崩溃保存 | ISR 打点 <5 µs；`pyocd rtt` 实时可见；HardFault 后能读回现场 |
| v3 | W25Q80 扇区环 + 完成标记 + 解析工具 + RTC 同步事件 | 断电后取回最后 N 条；跨复位时间轴可还原 |

---

## 15. 与参考实现的主动取舍

| 参考做法 | 本方案 | 理由 |
|---|---|---|
| `EVT_ID` 2 B（高字节=模块）+ 独立 MOD | `MOD + EVT(1B)` | 省 1 字节、无重复；`(MOD,EVT)` 等价 |
| 溢出覆盖旧日志 | 主环丢新 + crash tail 覆盖 | 字节环覆盖旧日志会与消费者竞态；crash tail 满足"最近日志最重要" |
| 调用时格式化 / 延迟格式化二选一 | 任务文本、ISR 二进制 | 任务可接受 5–15 µs；ISR 必须 2–5 µs |
| 完整文件系统（LittleFS） | 扇区环形区 + 完成标记 | 满足掉电安全，复杂度低得多 |
| 仅串口 | UART + RTT 双后端 | RTT 开发期零串口、高带宽；现场仍用 UART |

---

## 16. 参数决定记录

| 参数 | 定稿值 | 依据 |
|---|---|---|
| 串口波特率 | **921600** | 突发 200 条/s × 50 B ≈ 10 KB/s，115200 会积压；CH343 支持 |
| RTT | **Debug 默认开、Release 关**（`LOG_USE_RTT`），up 缓冲 **2 KB** | 开发期零串口；现场无调试器 |
| SPI Flash | **W25Q80**（`BYT 25Q80ESTIG 2512`）：1 MB，256 × 4 KB 扇区；前 64 KB 参数区，其余 960 KB 日志区 | 板载型号 |
| 任务环 | **4 KB** | 正常 10 条/s 可撑约 8 s；突发 200 条/s 撑 0.4 s，921600 下 0.1 s 排空 |
| ISR 环 | **1 KB** | CAN 500 帧/s × 16 B ≈ 8 KB/s，约 125 ms 缓冲 |
| RTOS 互斥 | **mutex + 优先级继承**，ISR 走独立无锁环 | 临界区仅 memcpy，不全局关中断 |
| RAM 合计 | **约 10 KB** | 4 + 1 + 2 + 1 + 2 |

剩余待确认（不阻塞 v1）：

1. W25Q80 的 JEDEC ID 实测校验（丝印已确认，驱动就绪后读 `0x9F` 复核）；
2. 上线 1 小时后的 `high_water / dropped` 实测值，决定是否调整 4 KB / 1 KB 队列。

## 17. 参考

- 《别再用 printf 了！手把手教你设计嵌入式异步日志系统》——分级、异步缓冲、Flash 存储、crash dump 能力金字塔。
- 《嵌入式日志系统：从"能打印"到"能定位问题"的架构跃迁》——模块级过滤、三层架构、结构化帧、持久化、性能与定位方法。
- SEGGER RTT 官方文档、EasyLogger（armink）、RT-Thread ulog、Zephyr deferred logging。
<!-- =========== ai-ds add end =========== -->
