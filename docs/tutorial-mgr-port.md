<!-- =========== ai-ds add begin =========== -->
# 从零移植管理核最小工程（APM32F407）

> 以当前 `mgr/` 工程为基准，复现"官方例程 → 本板可跑"的全过程。
> 目标不是理解每一行 SDK 代码，而是掌握一套可重复的动作：**找最近邻 → 量化差异 → 只改差异 → 用最小现象验证**。

## 0. 完成标准

做完这份教程，应当得到：

| 项 | 验收值 |
|---|---|
| 编译 | `FLASH ≈ 14064 B (1.34%)`、`RAM ≈ 2248 B (1.72%)` |
| 烧录 | `pyocd flash` 成功，`skipped` 或 `programmed` 均可 |
| 串口 | 复位后输出 banner + 周期 `lyf`，板上红蓝灯交替 |
| 目录 | 六层：`app / service / device / bsp / platform / component` |

## 1. 前置检查

| 材料 | 本机路径 |
|---|---|
| APM32F4xx DAL SDK v1.3.2 | `D:/Embedded_learn/APM32/APM32F4/APM32F4xx_DAL_SDK_V1.3.2` |
| 官方例程 | `<SDK>/Examples/Board_APM32F407_Mini/CAN/CAN_LoopBack`（只取通用部分） |
| 日志组件 | `<SDK>/Boards/Components/LOG` |
| 极海 DFP 包 | `<SDK>/Package/Geehy.APM32F4xx_DFP.1.0.11.pack` |
| 工具链 | arm-none-eabi-gcc 15.2.1、CMake ≥3.20、Ninja、pyOCD、pyserial |

> 板载器件适配在 `device/voltduo_board/` 下按本板实现。

```bash
arm-none-eabi-gcc --version | head -1
cmake --version | head -1
ninja --version
pyocd --version
python -c "import serial; print(serial.__version__)"
```

五条都有输出再往下走。

## 2. 建目录骨架

```bash
SDK="D:/Embedded_learn/APM32/APM32F4/APM32F4xx_DAL_SDK_V1.3.2"
EX="$SDK/Examples/Board_APM32F407_Mini/CAN/CAN_LoopBack"
ROOT="D:/Embedded_learn/Lyf_EmbeddedProject/VoltDuo/mgr"

mkdir -p "$ROOT"/{app/{include,src},service/log/{include,src},device/voltduo_board/{include,src},bsp/{include,src},component,platform,ld,cmake}
```

为什么是这六层：`app` 业务、`service` 通用能力、`device` 器件语义、`bsp` 板级资源、`platform` 厂商库、`component` 横向工具。依赖只能 `app → service/device → bsp → platform`，`component` 谁都能用但不反向依赖。

## 3. 复制官方通用文件

只复制与板子无关的部分，**逐字复制**；`app` 入口在 4.4 节自己写。

```bash
# bsp ← 官方 Config + 中断向量
cp -p "$EX"/Config/Include/*        "$ROOT/bsp/include/"
cp -p "$EX"/Config/Source/*         "$ROOT/bsp/src/"
cp -p "$EX"/Include/apm32f4xx_int.h "$ROOT/bsp/include/"
cp -p "$EX"/Source/apm32f4xx_int.c  "$ROOT/bsp/src/"

# service ← 官方 LOG
cp -p "$SDK"/Boards/Components/LOG/log.h "$ROOT/service/log/include/"
cp -p "$SDK"/Boards/Components/LOG/log.c "$ROOT/service/log/src/"

# 链接脚本
cp -p "$EX"/Project/Eclipse/apm32f407xg_flash.ld "$ROOT/ld/"
```

复制完先验一遍（应全部无输出）：

```bash
for f in "$ROOT"/bsp/src/*.c; do
  b=$(basename "$f"); diff -q --strip-trailing-cr "$EX/Config/Source/$b" "$f" || echo "DIFF $b"
done
```

## 3b. 写 LED 三层

本板 LED 拆成三层，避免"驱动 / 行为 / 板级事实"混在一起：

1. **通用驱动** `device/generic/{include/led.h,src/led.c}`：参数化端口、引脚、极性。

   ```c
   typedef struct gen_led_s {
       GPIO_TypeDef *port;
       uint16_t      pin;
       uint8_t       active_low;
   } gen_led_t;

   void gen_led_bind(gen_led_t *led, GPIO_TypeDef *port, uint16_t pin, uint8_t active_low);
   void gen_led_on(gen_led_t *led);
   void gen_led_off(gen_led_t *led);
   void gen_led_toggle(gen_led_t *led);
   ```

2. **本板绑定** `device/voltduo_board/{include/led.h,src/led.c}`：把 PB0/PB1、低电平点亮绑定到 `gen_led_t`。

   ```c
   typedef enum led_id_e {
       LED_RED = 0, LED_BLUE, LED_COUNT
   } led_id_e;

   void led_init(void);
   void led_alternate_set(uint8_t red_on);
   ```

3. **闪烁引擎** `component/blink/{include/blink.h,src/blink.c}`：纯逻辑，`blink_tick(now_ms)` 每半周期翻转，通过回调写 LED。

同时要在板级绑定目录（`device/voltduo_board`）里补齐本板事实：

1. `include/led.h` 定义端口/引脚/时钟宏：
   ```c
   #define LED_RED_GPIO_PORT   GPIOB
   #define LED_RED_PIN         GPIO_PIN_0
   #define LED_BLUE_PIN        GPIO_PIN_1
   #define LED_ALL_PINS        (LED_RED_PIN | LED_BLUE_PIN)
   #define LED_GPIO_CLK_ENABLE()   __DAL_RCM_GPIOB_CLK_ENABLE()
   ```
2. `src/led.c` 的 `led_gpio_init()` 开 GPIOB 时钟、配推挽输出、上电置高（熄灭），由 `led_init()` 调用；
3. `include/board_modules.h` + `src/board_modules.c` 提供 `board_modules_register()`，`system_init()` 只依赖这个统一入口，不直接引用具体板型。

> 板载器件引脚放 `device/<board>/`，随 `BOARD` 变量选择；USART/CAN 等芯片外设引脚仍留在 `bsp/`。

`app/src/main.c` 用 `blink_init(&s_blink, 500U, App_LedWrite)`，回调里调用 `led_alternate_set(on)`。

## 4. 只改板级差异

本板晶振是 **25 MHz**，官方 Mini 板是 8 MHz。改 `bsp/src/apm32f4xx_device_cfg.c` 的 PLL 预分频：

```c
/* =========== ai-ds modify begin =========== */
RCM_OscInitStruct.PLL.PLLB          = 25U;   // 官方 Mini 板为 8U；本板 HSE=25MHz，故取 25U
/* =========== ai-ds modify end =========== */
```

同时必须让 `SystemCoreClock` 算对，否则串口波特率会错。`HSE_VALUE` 不改源码，走构建宏：

```cmake
HSE_VALUE=25000000U
```

**为什么不能只改一处**：PLL 寄存器按 `25/25×336/2 = 168 MHz` 输出；但 `SystemCoreClockUpdate()` 用 `HSE_VALUE` 反推，若宏仍是 8 MHz，它会认为主频只有 53.76 MHz，`USART_BR` 跟着算错，串口就是乱码。

### 4.1 CAN1 引脚改成本板的

官方例程用 **PA11/PA12**，本板是 **PB9(TX)/PB8(RX)**。改 `bsp/src/apm32f4xx_can_cfg.c` 的 `DAL_CAN_MspInit` / `DAL_CAN_MspDeInit`：

```c
/* =========== ai-ds modify begin =========== */
__DAL_RCM_GPIOB_CLK_ENABLE();
GPIO_InitStruct.Pin = GPIO_PIN_9 | GPIO_PIN_8;
...
DAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
/* =========== ai-ds modify end =========== */
```

回环模式下引脚不参与，但改成实总线前必须改对，否则收发器永远收不到信号。

### 4.2 CAN1 模式与速率（待实现）

CAN 的工作模式、时序、滤波器属于板级参数，`DAL_CAN1_Config()` 目前是 TODO 空函数：

```c
void DAL_CAN1_Config(void)
{
    /* TODO(用户): 配置 hcan1（模式 / 速率 / 滤波器） */
}
```

按本板填写时注意：APB1 = 42 MHz，500 kbps 需满足
`42MHz / (Prescaler × (1 + BS1 + BS2)) = 500k`，具体参数组合自行确定。

当前 app 不运行 CAN；写自己的业务代码时再调用 `DAL_CAN1_Config()`。

### 4.3 LED 引脚按本板接

本板 D2 红=PB0、D3 蓝=PB1，低电平点亮；引脚宏与初始化见 3b 节。

### 4.4 写应用入口

`app/src/main.c` 用最小验证逻辑：初始化板级 → 打印 banner → 循环发送 `lyf` + 红蓝交替。

```c
DAL_DeviceConfig();
led_init();
blink_init(&s_blink, 500U, App_LedWrite);
LOG_Print("%s", banner);

for (;;)
{
    uint32_t now = DAL_GetTick();

    blink_tick(&s_blink, now);

    if ((uint32_t)(now - last_beat) >= 500U)
    {
        last_beat = now;
        LOG_Print("%s", "lyf
");
    }

    DelayLoop(20000U);
}
```

输出走 `service/log` 的 `LOG_Print()`（内部 `fflush`），避免 newlib 全缓冲导致串口无输出。

## 5. 写构建系统

三个文件：`cmake/arm-none-eabi.cmake`、`CMakePresets.json`、`CMakeLists.txt`。

### 5.1 工具链文件

```cmake
set(CMAKE_SYSTEM_NAME      Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)
set(CMAKE_C_COMPILER   arm-none-eabi-gcc)
set(CMAKE_CXX_COMPILER arm-none-eabi-g++)
set(CMAKE_ASM_COMPILER arm-none-eabi-gcc)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
```

`CMAKE_TRY_COMPILE_TARGET_TYPE` 必须设，否则 CMake 会试着链接一个可执行文件来探测编译器，交叉环境下必然失败。

### 5.2 预设

```json
{
  "version": 3,
  "configurePresets": [{
    "name": "apm32-debug",
    "generator": "Ninja",
    "binaryDir": "${sourceDir}/build",
    "toolchainFile": "${sourceDir}/cmake/arm-none-eabi.cmake",
    "cacheVariables": {
      "CMAKE_BUILD_TYPE": "Debug",
      "APM32F4_SDK": "D:/Embedded_learn/APM32/APM32F4/APM32F4xx_DAL_SDK_V1.3.2",
      "BOARD": "voltduo_board"
    }
  }],
  "buildPresets": [{ "name": "apm32-debug", "configurePreset": "apm32-debug" }]
}
```

### 5.3 CMakeLists 的关键块

```cmake
# 1) 源文件按层收集
file(GLOB DAL_SOURCES "${SDK_LIB}/APM32F4xx_DAL_Driver/Source/*.c")
list(FILTER DAL_SOURCES EXCLUDE REGEX ".*_template\\.c$")   # 模板文件不是源码
file(GLOB_RECURSE BSP_SOURCES     "bsp/src/*.c")
file(GLOB_RECURSE SERVICE_SOURCES "service/*/src/*.c")
file(GLOB_RECURSE COMPONENT_SOURCES "component/*/src/*.c")
file(GLOB_RECURSE APP_SOURCES     "app/src/*.c")

# device/：通用驱动 + 当前 BOARD 选中的一块板
set(BOARD "voltduo_board" CACHE STRING "选择 device/<BOARD>/ 作为目标板")
set(BOARD_DIR "${CMAKE_CURRENT_SOURCE_DIR}/device/${BOARD}")
if(NOT EXISTS "${BOARD_DIR}/include/board_modules.h")
    message(FATAL_ERROR "无效的 BOARD='${BOARD}'")
endif()
file(GLOB DEVICE_GENERIC_SOURCES "device/generic/src/*.c")
file(GLOB BOARD_SOURCES "${BOARD_DIR}/src/*.c")

set(PROJECT_SOURCES
    ${DAL_SOURCES}
    ${DEVICE}/Source/system_apm32f4xx.c
    ${DEVICE}/Source/gcc/startup_apm32f407xx.S
    ${BSP_SOURCES} ${DEVICE_GENERIC_SOURCES} ${BOARD_SOURCES}
    ${SERVICE_SOURCES} ${COMPONENT_SOURCES} ${APP_SOURCES})

# 2) 宏
target_compile_definitions(${PROJECT_NAME}.elf PUBLIC
    USE_DAL_DRIVER APM32F407xx HSE_VALUE=25000000U)

# 3) MCU 选项（列表变量不要加引号）
set(MCU_FLAGS -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard)

# 4) 链接
target_link_options(${PROJECT_NAME}.elf PUBLIC
    ${MCU_FLAGS}
    -T${CMAKE_CURRENT_SOURCE_DIR}/ld/apm32f407xg_flash.ld
    --specs=nano.specs
    --specs=nosys.specs
    -Wl,--gc-sections -Wl,-Map=${PROJECT_NAME}.map -Wl,--print-memory-usage)

# 5) 产物
add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
    COMMAND arm-none-eabi-objcopy -O ihex   $<TARGET_FILE:${PROJECT_NAME}.elf> ${PROJECT_NAME}.hex
    COMMAND arm-none-eabi-objcopy -O binary $<TARGET_FILE:${PROJECT_NAME}.elf> ${PROJECT_NAME}.bin)
```

`nano.specs` + `nosys.specs` 缺一不可：`log.c` 用了 `vprintf`，会拉进 newlib 的 `_write/_sbrk/_read` 等系统调用；`nosys` 提供空实现，否则链接报 `undefined reference to _sbrk`。

**板型选择**：`device/` 下每块板必须提供 `include/board_modules.h` 并实现 `board_modules_register()`；`BOARD` 只让选中的板目录参与编译。新增板子时复制板级目录、改引脚与器件，再 `-DBOARD=<目录名>`，`app/` 与 CMake 主体不动。`BOARD` 是 cache 变量，切换后要重新 configure。

## 6. 编译

```bash
cd "$ROOT"
cmake --preset apm32-debug
cmake --build --preset apm32-debug
```

**预期**：

```
Memory region         Used Size  Region Size  %age Used
           FLASH:       14064 B         1 MB      1.34%
             RAM:        2248 B       128 KB      1.72%
```

产物：`build/voltduo_mgr.elf/.hex/.bin/.map`，以及给 clangd 用的 `compile_commands.json`。

## 7. 烧录

```bash
PACK="$SDK/Package/Geehy.APM32F4xx_DFP.1.0.11.pack"
pyocd flash --pack "$PACK" -t apm32f407vg build/voltduo_mgr.hex
pyocd reset --pack "$PACK" -t apm32f407vg
```

- 目标名只能是 `apm32f407vg`，来自极海 DFP 包；
- `--pack` 每次都要带，pyOCD 不会自动记住本地包；
- `pyocd list` 的 `Target` 列显示的是**探针固件自报型号**（本机是某 F103 板），不是目标芯片，别被它误导。

## 8. 验证

程序**只打印一次**，所以要先开串口再复位：

```bash
python - <<'PY'
import serial, subprocess, time, sys
PACK = r"D:/Embedded_learn/APM32/APM32F4/APM32F4xx_DAL_SDK_V1.3.2/Package/Geehy.APM32F4xx_DFP.1.0.11.pack"
s = serial.Serial("COM15", 115200, timeout=0.5); time.sleep(0.2)
subprocess.run(["pyocd","reset","--pack",PACK,"-t","apm32f407vg"],
               stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
end = time.time() + 3; buf = b""
while time.time() < end: buf += s.read(256)
s.close(); sys.stdout.write(buf.decode("utf-8","replace"))
PY
```

**预期**：banner + 周期 `lyf`（示例见第七节），同时板上红蓝灯交替。

这组现象同时证明三件事：25 MHz 时钟链、USART1 通路、LED 控制。

## 9. 常见坑（本工程实际踩过的）

| 现象 | 根因 | 处理 |
|---|---|---|
| `Parse error. Function missing ending ")"` | CMake 少括号；**配置缓存可能让你以为它没坏** | `rm -rf build` 重新 configure，错误立刻暴露 |
| `unrecognized -mcpu target: cortex-m4 -mthumb ...` | `set(MCU_FLAGS "...")` 加了引号，整串被当成一个参数 | 列表变量不加引号 |
| `unknown type name 'TMR_HandleTypeDef'` | GLOB 把 SDK 的 `*_template.c` 收进来了 | `list(FILTER ... EXCLUDE ".*_template\\.c$")` |
| `multiple definition of 'SystemCoreClock'` | 项目里和 SDK 里各有一份 `system_apm32f4xx.c` | 只保留 SDK 那份 |
| `undefined reference to '_sbrk'` / `_write` | 缺 `nosys.specs` | 链接加 `--specs=nosys.specs` |
| `Target type apm32f407vg not recognized` | 漏了 `--pack` | 显式指定极海 DFP 包 |
| 烧录成功但串口无输出 | 开串口太晚（banner 只在启动时打印一次） | 先开串口再 `pyocd reset` |
| 串口乱码 | `HSE_VALUE` 与 `PLLB` 不匹配 | 两者必须同为 25 MHz 口径 |
| `pyocd list` 显示 F103 | 探针自报自身固件型号 | 用 `read32 0xE0042000` 读 `0x0009a413` 校验 |
| 自检通过但板上灯不亮 | 驱动的是官方板引脚（PE5/PE6），不是本板 PB0/PB1 | 用 `led_*()`；确认引脚宏与硬件一致 |

## 10. 完成检查表

- [ ] 六层目录齐全，每层有 README
- [ ] 官方文件 `diff` 一致（除 `PLLB`）
- [ ] `PLLB = 25U` 且 `HSE_VALUE=25000000U`
- [ ] `cmake --preset` 无警告、`--build` 输出内存占用
- [ ] `pyocd flash` 成功
- [ ] `DAL_CAN1_Config()` 已按本板填写（当前为 TODO）
- [ ] 串口收到 banner + `lyf`，LED 红蓝交替
- [ ] `compile_commands.json` 生成（clangd 可用）

## 11. 下一步

1. 把 `app/src/main.c` 换成自己的业务骨架（`app_init()` / `app_start()`）；
2. 第一次加真实外设时，在 `device/` 建器件目录，在 `bsp/` 加 `*_cfg.c`；
3. 第一个共用件（CAN 环形缓冲）出现时，建 `component/ringbuffer/`，并补 include 路径；
4. 第 9 周迁 RT-Thread 时，按 BSP 布局换壳：`app→applications`、`bsp→board`、`device→drivers`、`platform→libraries`。
<!-- =========== ai-ds add end =========== -->
