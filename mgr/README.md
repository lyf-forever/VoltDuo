<!-- =========== ai-ds add begin =========== -->
# VoltDuo · mgr —— 管理核（APM32F407 + 六层架构）

> 毫秒级系统管理、多总线通信与功率限值仲裁。**设计铁律：RTOS 内不做阻塞式协议解析；任务间只走消息队列与内存池；启动后堆用量必须恒定。**

本目录既是管理核的说明文档，也是**工程根**：`CMakeLists.txt`、源码分层、构建产物都在这一层。

## 一、平台选项（V1.2 第 11.2 节）

| 选项 | 平台 | 以太网 | CAN | 说明 |
|---|---|---|---|---|
| A（默认） | 极海 APM32F407 工业级核心板 | 片上 MAC + PHY | 双路 CAN 2.0B | 与既有项目解耦，选型可复制 |
| B | 自制 GD32H7 PCB（复用资产） | W5500 模块（SPI，约 15 元） | TJA1051 模块（约 10 元） | 省 60-120 元，里程碑不受影响 |

语言 / 工具链：C · 当前为 **VS Code + CMake + Ninja + arm-none-eabi-gcc + pyOCD**；转 RT-Thread 后切 Env + SCons。上位对接 PC `../ems/`（以太网 Modbus TCP），下接 BMS 模拟器（CAN 2.0B @500kbit/s）与电表模拟（RS-485 Modbus-RTU）。

## 二、任务划分

| 任务 | 周期 | 职责 | 状态 |
|---|---|---|---|
| 通信代理 | 1ms | SPI DMA 核间帧收发、序号校验、心跳维护 | 待开发 |
| 管理状态机 | 10ms | 待机/预充/运行/故障迁移、指令仲裁 | 待开发 |
| 功率限值仲裁 | 10ms | 将 EMS 设定与安全约束折叠后的功率区间二次校验后下发 | 待开发 |
| Modbus 服务 | 100ms | Modbus TCP/RTU 寄存器映射、轮询调度、遥测遥信遥调 | 待开发 |
| CAN 处理 | 事件驱动 | BMS 报文解析、SOC/限流提取、丢帧与超时统计 | 待开发 |
| 日志任务 | 事件+1s | 环形缓冲、掉电保存、时间戳 | 待开发 |
| 看门狗 | 独立 IWDG | 各任务活性上报，统一喂狗 | 待开发 |

## 三、代码结构（六层）

```
mgr/
├── README.md                   # 本文件
├── app/                        # 应用层：业务编排
│   ├── include/main.h
│   ├── include/system.h        # CONFIG_MODULE_* 开关 + system_init
│   └── src/{main.c, system.c}  # main 最小验证；system.c 模块组合根
├── service/                    # 服务层：通用能力
│   ├── log/                    # 日志（官方 LOG 组件，已实现）
│   ├── can/                    # BMS CAN 处理（规划，第 9-10 周）
│   ├── comm/                   # SPI 核间帧（规划，第 9-10 周）
│   ├── modbus/                 # Modbus TCP/RTU（规划，第 11-12 周）
│   └── ota/                    # A/B 分区 OTA（规划，第 13-14 周）
├── device/                     # 设备层：器件语义 + 板级绑定
│   ├── generic/                # 通用器件驱动（LED 等，参数化引脚）
│   └── voltduo_board/          # 本板绑定；BOARD 变量只选一块板编译
├── bsp/                        # 板级层：时钟/引脚/外设实例/中断
│   ├── include/                # 7 个 *_cfg.h + int.h + bsp_board_module.h
│   └── src/                    # 6 个 *_cfg.c + int.c + bsp_board_module.c
├── component/                  # 组件层：纯逻辑、可单测
│   ├── blink/                  # 闪烁引擎（不依赖硬件）
│   └── module/                 # 模块注册与初始化表（类 initcall）
├── platform/                   # 平台层：厂商库（外部 SDK）
├── ld/apm32f407xg_flash.ld     # 链接脚本
├── cmake/arm-none-eabi.cmake   # 工具链文件
├── CMakeLists.txt              # 构建脚本
├── CMakePresets.json           # preset apm32-debug
└── .vscode/                    # 本机 VS Code 配置（被 .gitignore 忽略）
```

> 每一级目录都有自己的 README.md，写的是该层"放什么 / 不放什么 / 依赖谁"。

| 层 | 职责 | 允许依赖 |
|---|---|---|
| app | 业务编排、状态机 | service / device |
| service | 日志、协议、存储等通用能力 | device / bsp / component |
| device | 器件语义（LED、按键、传感器） | bsp / component |
| bsp | 板级资源：引脚、时钟、外设、中断 | platform / component |
| platform | 厂商库、CMSIS、启动文件 | — |
| component | 环形缓冲、CRC、PID | 不依赖任何层 |

**禁止**：app 直接碰寄存器/HAL；device 越过 bsp 访问 platform；component 反向依赖上层。

## 四、任务 → 代码位置

| 任务 | 代码位置 |
|---|---|
| 管理状态机 / 功率限值仲裁 | `app/` |
| 通信代理（SPI 核间帧） | `service/comm/` |
| Modbus 服务 | `service/modbus/` |
| CAN 处理 | `service/can/` |
| 日志任务 | `service/log/` |
| OTA 与参数备份 | `service/ota/` |
| 看门狗 | `bsp/` + `app/` |
| 板级适配 | `bsp/`、`device/` |

## 五、分层依据（参考文章）

| 来源 | 分层 |
|---|---|
| 《MCU项目软件分层设计规范》（崔工漫谈嵌入式） | app / service / device / bsp / platform / component |
| 《一套可落地的 STM32 六层架构》（掘金、CSDN） | 同上，且给出目录与初始化顺序 |
| 《软件框架设计好了，代码跨平台移植不再是噩梦》（嵌入式ARM / EET-China） | app / bsp / driver / libraries / protocol |

共识：**按"变化的来源"分层，依赖单向，业务不碰寄存器**。落地为 `app → service / device → bsp → platform`，`component` 横向复用。

## 六、移植来源与板级差异

以 `Examples/Board_APM32F407_Mini/CAN/CAN_LoopBack` 为基线，**通用部分**逐字复制；板载器件适配在 `device/` 下按本板实现：

| 官方位置 | 本工程位置 | 处理 |
|---|---|---|
| `Config/*` | `bsp/{include,src}/` | 逐字复制，仅改板级差异 |
| `Source/main.c`、`Include/main.h` | `app/` | 逐字复制，仅替换 LED 调用 |
| `Source/apm32f4xx_int.c`、`Include/apm32f4xx_int.h` | `bsp/` | 逐字复制 |
| `Boards/Components/LOG/*` | `service/log/` | 逐字复制 |
| `Project/Eclipse/apm32f407xg_flash.ld` | `ld/` | 逐字复制 |

与官方的全部差异：

| 项 | 官方 | 本工程 | 位置 |
|---|---|---|---|
| HSE | 8 MHz | **25 MHz** | `bsp/src/apm32f4xx_device_cfg.c` 的 `PLLB`：`8U` → `25U` |
| LED 引脚 | PE5/PE6 | **PB0/PB1** | `device/voltduo_board/`（引脚宏 + GPIO 初始化） |
| CAN1 引脚 | PA11/PA12 | **PB9/PB8** | `bsp/src/apm32f4xx_can_cfg.c` |
| CAN1 模式/速率 | — | **待实现（TODO）** | `bsp/src/apm32f4xx_can_cfg.c` |
| 应用入口 | 官方 CAN 回环自检 | **串口心跳 + LED 交替** | `app/src/main.c` |
| `HSE_VALUE` | 默认 8 MHz | **25000000U** | `CMakeLists.txt` 编译宏 |
| 链接库 | `nano` + `nosys` | 同官方 | `CMakeLists.txt` |

初始化编排：`system_init()`（`app/src/system.c`）注册 `bsp_board` 与当前板型的模块，交给
`component/module` 按 level/order 初始化；`DAL_DeviceConfig()` 由 `bsp_board_module` 包装。

> **当前状态**：`DAL_CAN1_Config()` 是 TODO 空函数，CAN 暂不参与运行；`main.c` 只验证
> 时钟、USART1、LED 三条链路（banner + 心跳 + 红蓝交替）。

## 七、构建与验证

```bash
cd "D:/Embedded_learn/Lyf_EmbeddedProject/VoltDuo/mgr"
cmake --preset apm32-debug
cmake --build --preset apm32-debug

PACK="D:/Embedded_learn/APM32/APM32F4/APM32F4xx_DAL_SDK_V1.3.2/Package/Geehy.APM32F4xx_DFP.1.0.11.pack"
pyocd flash --pack "$PACK" -t apm32f407vg build/voltduo_mgr.hex
pyocd reset --pack "$PACK" -t apm32f407vg
```

板型用 `BOARD` cache 变量选择，默认 `voltduo_board`；新增板子后切 `-DBOARD=<目录名>`：

```bash
cmake --preset apm32-debug -DBOARD=voltduo_board
```

`device/` 下只有被选中的板级目录参与编译，且该目录必须提供 `include/board_modules.h`；
非法值会在 configure 阶段报错并列出可选板型。切换板型或增删源文件后需重新执行 `cmake --preset`。

当前编译占用：**FLASH 14064 B (1.34%) / RAM 2248 B (1.72%)**。

串口 COM15 @115200，**先开串口再复位**：

```
================================
 VoltDuo mgr minimal template
 HSE = 25 MHz, SYSCLK = 168 MHz
 UART1 = PA9/PA10 @115200
 LED   = PB0(red) / PB1(blue), active-low
================================
lyf
lyf
```

同时板上红蓝灯交替亮灭；`GPIOB ODR` 在 `0x00000002`（红亮）与 `0x00000001`（蓝亮）之间切换。

板级事实：LED 已按本板接到 **PB0（红）/ PB1（蓝）**，低电平点亮；CAN1 引脚已改为 **PB9/PB8**，模式与 500 kbps 时序待配置。

## 八、里程碑与验收

| 周次 | 任务 | 成果物 | 验收标准 |
|---|---|---|---|
| 第 9-10 周 | SPI 核间帧协议 + CAN 与 BMS 模拟器联调 | 双核通信链路 | 心跳/丢帧统计/拔线降级测试通过 |
| 第 11-12 周 | 任务架构、以太网 Modbus TCP、RS-485、日志、内存池 | 管理核固件 | 初步 24h 长跑通过 |
| 第 13-14 周 | 三级保护任务级兜底、状态机、A/B 分区 OTA | 完整保护链 | 保护延迟实测 + 回滚演示 |
| 第 15-16 周 | 系统联调、72h 老化、故障注入 | 完整作品 | 全部量化指标通过 |

量化指标：CAN 负载 <60%（丢帧可统计）、Modbus 轮询 <100ms、看门狗恢复 <2s、72h 无复位/无丢帧/堆栈水位恒定、OTA 坏包拒刷断电回滚。

## 九、OTA 与参数存储设计要点

- A/B 双分区 + CRC 校验 + 启动计数回滚：新镜像经以太网由 PC 下发写入备用分区，校验通过切换启动标志；连续两次启动失败自动回滚。
- 参数区双备份带版本号，防升级中断导致参数丢失。

## 十、C 语言训练点（对应全局地图 L3/L4）

SPSC 无锁环形队列（日志与报文缓冲）、DMA 双缓冲与缓冲生命周期、区间求交与约束折叠（仲裁任务）、CRC16 查表与异常防护、函数指针状态机（预充/运行/故障迁移）、A/B 固件与参数双备份。

## 十一、关联

- 帧协议单一事实来源：[`../common/README.md`](../common/README.md)
- BMS / 电表仿真对端：[`../ems/README.md`](../ems/README.md)
- 验收指标与故障注入记录：[`../docs/README.md`](../docs/README.md)
- 实时进度：[`../docs/PROGRESS.md`](../docs/PROGRESS.md)
<!-- =========== ai-ds add end =========== -->
