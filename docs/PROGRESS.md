# VoltDuo · 工作进度（Progress Log）

> **更新规则**：每次动手后，在「进度日志」追加一条（日期 + 做了什么 + 结果/证据）；「当前状态」随时改；「下一步」保持最近 3 天内的动作。
> 技术细节不写这里——细节进技术报告（`YYYYMMDD-主题.md`），这里只记"做过什么、到哪一步"。

---

## 一、当前状态（随时更新）

| 项 | 内容 |
|---|---|
| 项目阶段 | 阶段 0（环境与硬件准备）基本完成，即将进入第 1-2 周 DSP 主线 |
| 最近完成 | DSP 侧工具链闭环：CCS 21 编译 → XDS110 下载 → LED4 每秒翻转 |
| 正在进行 | 第一批硬件到货验收（APM32 板 + USB-CAN + 隔离 485 + MAX3485 + 线材） |
| 阻塞/风险 | 无硬阻塞；APM32 板**无原理图**，需靠卖家例程反推引脚 |
| 下一节点 | 第 2 周末前下单第二批（功率板 + 限流电源） |

---

## 二、进度日志（按时间正序追加）

### 2026-10-24 · 母方案整理
- 整理两份母方案集（GLM 双核骨架 / DS 方法学），形成 V1.0 融合方案。

### 2026-10 下旬 · V1.1
- 融合三份行业资源：BMS 实战框架（SOC 安时积分 + OCV 校正）、开源储能 EMS 参考实现（约束折叠 / 状态机 / 策略仲裁）、行业 EMS 技术方案（四层拓扑 / 指标基线 / 协议矩阵）。
- 硬件选型调整：管理核 GD32H7 → **APM32F407**；监控端 ESP32S3+Android → **PC 上位机（Python）**；CAN-FD → **经典 CAN 2.0B**。

### 2026-11 中旬 · V1.2
- 项目命名 **VoltDuo**；新增第十一章硬件采购清单（三批下单策略、成品模块路线、自制 GD32H7 板复用选项）；预算口径更新为 500–1400 元。

### 2026-11-27 · 仓库初始化
- 创建 GitHub 仓库 `lyf-forever/VoltDuo`，确立"单仓库三工程"结构。
- 写出六个模块 README（dsp / mgr / ems / common / docs / tools）、17 个子目录骨架与占位说明。
- `.gitignore` 合并 C 模板 + CCS/Keil/RT-Thread/Python 规则；`docs/` 归档母方案与 V1.1；绘制架构图 `docs/figs/arch.png`。
- 建立 `docs/procurement.md` 采购跟踪（已下单 / 待下单 / 触发条件三张表）。

### 2026-12-01 · 工具链安装（第一轮）
- 安装 **CCS 21.1** 到 `D:\TI\ccs2110`（含 CGT 25.11.1.LTS、XDS110 支持）。
- 尝试用 TI 官方 GitHub 镜像（`c2000ware-core-sdk`）替代 2.5GB 安装包：下载 257MB/30 秒成功，但**无法通过 CCS 产品注册校验**（导入报 `Product C2000WARE ... not installed`），该方案放弃。

### 2026-12-02 · 工具链闭环（关键里程碑）
- 官方 **C2000Ware 26.02.00.00** 安装完成：`D:\TI\c2000ware_26_02_00_00`。
- 解决三个环境问题：产品注册、targetConfig 悬空引用、workspace/`ti` 目录迁移（junction 到 `D:\TI`）。
- 导入 `gpio_ex2_toggle`，SysConfig 改引脚 **GPIO28 → GPIO23**，重编译后 **LED4 每秒亮灭** → 编译/下载/调试全链路打通。
- 第一批硬件到货。

### 2026-12-04 · 管理核工程按官方原样重新移植
- 撤销提交 `fd61986`（此前自写的 main.c / 驱动 / 文档收尾一并回退），本地与远端均回到 `4b0b7d4`。
- 以官方例程 `Examples/Board_APM32F407_Mini/CAN/CAN_LoopBack` 为基线重新移植：`Config/*`、`main.c`、`apm32f4xx_int.c`、LOG 组件、链接脚本全部**逐字复制**，用 `diff` 校验一致。
- 目录按 **board / drivers / components / app** 四层组织；文件名保持厂商原名，便于与 SDK 例程对照。
- 唯一代码改动：`bsp/src/apm32f4xx_device_cfg.c` 的 `PLLB` 由 `8U` 改为 `25U`（对应本板 25MHz HSE）；`HSE_VALUE=25000000U` 放在 CMake 编译宏。
- 链接补 `--specs=nosys.specs`（官方 Eclipse 工程同款），解决 newlib syscall 未定义。
- 构建：**FLASH 15528 B (1.48%) / RAM 2136 B (1.63%)**。
- 烧录 + 串口验证：复位前先开 COM15，捕获到 `[main] CAN1 polling test is PASSED` → 时钟、USART1、CAN1 内部回环全部正常。
- 已知差异（不影响本次结论）：官方 BSP 的 LED2/LED3 = PE5/PE6、CAN1 = PA11/PA12，与本板（PB0/PB1、PB8/PB9）不同；回环模式不经过引脚。
- 新增仓库级约定 [`AGENTS.md`](../AGENTS.md)：AI 在已有文件中新增/修改代码必须用 `ai-ds add/modify begin/end` 成对注释包裹；本次 `PLLB` 一行已按此标记。

### 2026-12-04 · 目录改为六层架构（app/service/device/bsp/platform/component）
- 参考三篇取共识：崔工《MCU项目软件分层设计规范》（六层）、掘金《一套可落地的 STM32 六层架构》（六层 + 目录/初始化顺序）、嵌入式ARM《软件框架设计好了…》（app/bsp/driver/libraries/protocol 五层）。
- 撤销上一版 `board/drivers/components/app` 四层结构，按六层重排：`bsp/` ← 官方 `Config/*` + 中断向量；`device/` ← 本板 BSP；`service/log/` ← 官方 LOG；`app/` ← 官方 `main.c`。
- `component/` 与 `platform/` 暂为文档占位：前者等第一个真实组件（环形缓冲/CRC）再建子目录；后者指外部 SDK（DAL/CMSIS/启动文件），不复制入库。两者 README 写明了边界与启用时机。
- 官方文件继续逐字复制，`diff` 逐文件校验；唯一代码改动仍是 `PLLB`（`ai-ds` 标记块），另加构建宏 `HSE_VALUE=25000000U`。
- 构建：**FLASH 15528 B (1.48%) / RAM 2136 B (1.63%)**；串口捕获 `[main] CAN1 polling test is PASSED`。
- 有意保留的偏离：官方 `main.c` 仍直接调 `DAL_DeviceConfig()`，未改成 `bsp_board_init → device_init_all → service_init_all → app_init` 的编排形态；等自写 app 时再落地，避免改动官方文件。

### 2026-12-04 · 统一 AI 改动标记与注释规则
- 标记改为带装饰的块注释：C 系用 `/* =========== ai-ds add/modify begin/end =========== */`；CMake / Markdown / JSON 因语法限制，改用 `#` / `<!-- -->` / `//` 并保持同样的 `===========` 装饰。
- 普通注释规则：单行代码/改动用行尾注释（`//` 或 `#`），多行/整块说明用块注释放在块前；只写"为什么/约束/来源"。
- `AGENTS.md` 同步更新（规则表 + 四条注释约定）；`PLLB` 的原值说明改为行尾注释。
- 纯注释改动，编译占用不变：FLASH 15528 B (1.48%) / RAM 2136 B (1.63%)。

### 2026-12-04 · 补齐各级目录 README
- 按"每一级目录一个 README"补齐 16 个：`app|bsp|service|device` 各层及其 `include/`、`src/`，外加 `service/log/`、`ld/`、`cmake/`、`.vscode/`。
- 统一格式：该层职责 → 放什么 / 不放什么 → 依赖规则 → 当前内容；层与层之间只写边界，不重复上层说明。
- `component/`、`platform/` 沿用原有 README；顶层 `README.md` 增加"每级目录都有 README"的指引。
- 纯文档改动，不影响构建。

### 2026-12-04 · 合并 mgr 双结构为单一代码树
- 问题：`mgr/{app,board,can,comm,logger,ota,protocol}`（11-27 按任务划分建的占位目录）与 `firmware/` 六层并行，存在同名冲突（app/board/logger），且不在 CMake 收集范围内——以后写了代码也不会被编译。
- 迁移：`app` → `firmware/app/`（README 增"规划"段）；`can` → `service/can/`；`comm` → `service/comm/`；`protocol` → `service/modbus/`；`logger` → `service/log/`（规划段）；`ota` → `service/ota/`。
- `board/` 仅剩 3 行占位，内容与 `mgr/README.md` 的"平台选项"表重复，删除。
- 当时 `mgr/` 只有 `README.md` + `firmware/`；`mgr/README.md` 增加"任务 → 代码位置"对应表。
- 校验：全仓库内部链接有效；`firmware` 下所有目录 README 覆盖；构建 `ninja: no work to do`（无源码变化）。

### 2026-12-04 · 取消 firmware 层级，mgr 直接作为工程根
- 理由：`dsp/`、`ems/` 都是模块根直接放分层目录；`mgr/` 下只剩 `README.md + firmware/`，唯一子目录没有存在意义，且与兄弟模块不对称。
- 移动：`firmware/{app,bsp,service,device,component,platform,ld,cmake,CMakeLists.txt,CMakePresets.json,.vscode}` 全部上提到 `mgr/` 同级。
- `firmware/README.md` 内容并入 `mgr/README.md`（任务划分 + 六层结构 + 官方移植 + 构建验证），原文件删除。
- 构建根改为 `mgr/`：`cmake --preset apm32-debug` 在 `mgr` 下执行，产物 `mgr/build/`。
- 验证：**FLASH 15528 B (1.48%) / RAM 2136 B (1.63%)**；串口 `[main] CAN1 polling test is PASSED`。
- 遗留：空的 `mgr/firmware` 目录被 VS Code 工作区句柄占用无法删除，关闭该窗口（改用 `mgr/` 打开）后 `rmdir` 即可。

### 2026-12-05 · 新增从零移植教程；修复 CMake 缺括号
- 新增 [`tutorial-mgr-port.md`](tutorial-mgr-port.md)：11 步完整流程（前置检查 → 建骨架 → 复制官方文件 → 只改 PLLB → 三份构建文件 → 编译 → 烧录 → 串口验证 → 10 条踩坑表 → 检查清单 → 下一步），并登记进 `docs/README.md` 架构文档索引。
- 修复 `mgr/CMakeLists.txt` 的 `target_compile_definitions` 缺右括号：干净构建会直接 `Parse error`，之前被 CMake 配置缓存掩盖；`rm -rf build` 后重配、重编已通过。
- 构建占用不变：**FLASH 15528 B (1.48%) / RAM 2136 B (1.63%)**。

### 2026-12-05 · 去掉官方板 BSP，改为本板适配
- 删除 `device/board_apm32f407_mini/`：它适配官方 Mini 板（LED 在 PE5/PE6、按键 PA0/PA1），与本板无关，复制它等于把别人的板子焊进工程。
- 新增 `device/voltduo_board/`：本板 LED 驱动，接口 `voltduo_gen_led_on/off/toggle/all_off`，引脚 PB0（红）/ PB1（蓝），低电平点亮。
- `bsp/` 板级改动：`gpio_cfg` 实现 LED 引脚初始化；`device_cfg` 注释掉官方 `LED_Config` 与 `board_apm32f407_mini.h`；`can_cfg` 引脚由 PA11/PA12 改为本板 PB9/PB8。
- `app/src/main.c`：`BOARD_gen_led_on(LED2/LED3)` 换为 `voltduo_gen_led_on(VOLTDUO_LED_RED/BLUE)`（`ai-ds` 标记）。
- 构建：去掉 `BOARD_APM32F407_MINI` 宏，include 改指 `device/voltduo_board/include`。
- 验证：**FLASH 15436 B (1.47%) / RAM 2128 B (1.62%)**；串口 `PASSED`；`GPIOB ODR = 0x00000001`（红灭蓝亮），证明本板 BSP 真正生效。
- 文档：`mgr/README`、各层 README、移植教程同步删除官方 BSP 引用。

### 2026-12-05 · BSP 只清官方参数，不写板级适配（CAN 留 TODO）
- 按用户要求：具体适配代码由用户编写，AI 只负责清除官方板参数、保留已确认的板级事实。
- `bsp/src/apm32f4xx_can_cfg.c`：删除官方 `LOOPBACK / Prescaler=56 / BS1=2TQ / BS2=3TQ`，`DAL_CAN1_Config()` 改为空函数 + TODO；保留 `DAL_CAN_MspInit` 的 PB9/PB8 引脚适配。
- `app/src/main.c`：CAN 自检用 `#if 0` 暂时禁用（注释说明改回方法），避免 `hcan1` 未配置时进 HardFault。
- 构建：**FLASH 7700 B (0.73%) / RAM 1664 B (1.27%)**；烧录后 PC 停在 `main` 的 `while(1)`，说明时钟/串口/LED 初始化正常；串口静默属预期。
- `AGENTS.md` 新增第六节「lyf-git整理习惯-撤销重来」：撤销上一版提交、合成单提交、`--force-with-lease` 推送。

### 2026-12-05 · app 恢复最小验证逻辑（串口心跳 + 闪灯）
- `app/src/main.c` 重写为最小验证：banner → 循环发送 `lyf` + 红蓝交替（`gen_led_toggleAlternate` 用相位控制，一亮一灭），不再跑 CAN 自检。
- 输出走 `service/log` 的 `LOG_Print()`（内部 `fflush`），避免 newlib 全缓冲导致串口无输出。
- `DAL_CAN1_Config()` 保持 TODO，CAN 暂不参与运行。
- 验证：**FLASH 12960 B (1.24%) / RAM 2088 B (1.59%)**；串口 banner + 周期 `lyf`；`GPIOB ODR` 在 `0x00000002`（红亮）/`0x00000001`（蓝亮）间交替。
- 文档：`mgr/README`、移植教程、`app/src/README` 同步。

### 2026-12-05 · 管理核日志系统方案定稿
- 综合两篇公众号文章（第一篇完整；第二篇为付费预览，正文与截图补全）及 SEGGER RTT、EasyLogger、Zephyr deferred logging 资料，定稿 [`design-log-system.md`](design-log-system.md)。
- 核心设计：统一帧 `SYNC|LEN|TS|MOD|LVL|EVT|PARAMS|CRC8`；任务环 4 KB + ISR 环 1 KB（v1 双 SPSC，裸机零关中断）；文本/二进制双载荷；UART DMA / RTT / RAM crash / Flash 多后端；RTC + tick 复合时间戳；Flash 4 KB 扇区环 + 完成标记；noinit 崩溃保存；每模块采样与限速。
- 主动取舍：`EVT` 由 2 B 降为 1 B（去掉模块重复）；主环丢新 + crash tail 覆盖写；v1 裸机不关中断，RTOS 多任务再加互斥。
- 待定项（已于同日定稿，见下）：现场波特率、RTT 默认、SPI Flash 型号、队列容量、RTOS 互斥。

### 2026-12-05 · 管理核心APM32-日志系统搭建
- 方案确立：
  - 定位：基础设施层；早初始化、失败不影响业务、内部错误不递归打日志。
  - 统一帧：`SYNC|LEN|TS|MOD|LVL|EVT|PARAMS|CRC8`，最大 252 B；文本与二进制共用一套帧。
  - 生产者：任务走文本（5–15 µs）；ISR 走二进制事件（2–5 µs），不格式化。
  - 队列：任务环 4 KB + ISR 环 1 KB，双 SPSC；v1 裸机零关中断，RTOS 阶段用 mutex + 优先级继承。
  - 后端：UART DMA（921600）/ RTT（Debug 开、Release 关，up 缓冲 2 KB）/ RAM crash / W25Q80 Flash / Memory 单测。
  - 时间与存储：tick + 周期 `EVT_TIME`（RTC epoch）；W25Q80（丝印 `BYT 25Q80ESTIG 2512`，1 MB）前 64 KB 参数区、其余 960 KB 日志环（240 扇区）+ 完成标记。
  - 崩溃保存：`.noinit` 保存寄存器、CFSR、SP 与最后 2 KB 日志。
  - RAM 合计约 10 KB（任务环 4 + ISR 环 1 + crash tail 2 + DMA 1 + RTT 2）。
  - 定稿文档：[`design-log-system.md`](design-log-system.md)。

### 2026-12-05 · 板载 LED 驱动文件改名
- `device/voltduo_board/{voltduo_board.h,.c}` → `{drv_led.h,.c}`：原文件名像"整板初始化"，实际只含 LED 亮/灭/翻转，名称与内容不符。
- 未采用 `bsp_` 前缀：`bsp/` 是独立层（引脚/时钟/外设），LED 语义属于 `device/`；`drv_` 与目录对应。
- 更新 `main.c` 的 include、各级 README 与移植教程；编译占用不变（FLASH 12960 B），烧录 skipped。

### 2026-12-05 · 日志系统 v1 实施规划与 git 策略调整
- 新增 [`logSystem_implyment.md`](logSystem_implyment.md)：v1 六步实施（SPSC 环 → 帧编解码 → 文本生产者 → 消费者/后端 → 集成兼容 → 验证），含接口契约、验收标准与常见坑；**代码由用户实现，AI 只出规划**。
- 参数定稿：921600、RTT 2 KB（Debug 开/Release 关）、W25Q80（`BYT 25Q80ESTIG 2512`，64 KB 参数区 + 960 KB 日志区）、任务环 4 KB + ISR 环 1 KB、RTOS 用 mutex，RAM 约 10 KB。
- Git 策略自本次起改用「叠加」：普通提交 + 普通推送，不改写历史；`AGENTS.md` 新增第七节，说明「撤销重来 / 叠加」的选择规则。

---

### 2026-12-06 · 拆分通用 LED 驱动 / 本板绑定 / 闪烁引擎
- `device/generic/led`：参数化 `gen_led_t`（port/pin/active_low），提供 `gen_led_bind/on/off/toggle/write`，不绑定具体板。
- `device/voltduo_board/led`：把 PB0/PB1、低电平点亮绑定到 `gen_led_t`，对外 `led_*`。
- `component/blink`：纯逻辑闪烁引擎，`blink_tick(now_ms)` 每半周期翻转，通过回调写 LED，可在 PC 单测。
- 删除 `drv_led.h/.c` 与空的 `device/common` 占位；`main.c` 改为 `led_init()` + `blink_init(..., 500ms, ...)`，心跳与 LED 均用 `DAL_GetTick()` 定时。
- 验证：**FLASH 13320 B (1.27%) / RAM 2120 B (1.62%)**；串口 banner + 周期 `lyf`；`GPIOB ODR` 在 `0x2`/`0x1` 间切换。
- 文档：各级 README、`mgr/README` 目录树、移植教程同步。

### 2026-12-06 · 模块注册与初始化表（类 Linux initcall）
- `component/module/`：静态槽位数组 + 插入排序；四级顺序 BOARD → DEVICE → SERVICE → APP，同层按 `order`；初始化失败逆序回滚；按名查状态；无动态内存、无 RTOS 依赖。
- `bsp/src/bsp_board_module.c`：把 `DAL_DeviceConfig()` 包装成 BOARD 级模块。
- `device/voltduo_board/src/led.c`：导出 `g_led_module`（DEVICE 级），`init` 调 `led_init()`。
- `app/include/system.h` + `src/system.c`：**组合根**；`CONFIG_MODULE_BSP_BOARD` / `CONFIG_MODULE_BOARD_LED` 条件注入，`system_init()` 一次完成注册与初始化。
- `app/src/main.c`：不再直接调 `DAL_DeviceConfig()`/`led_init()`，改为 `system_init()`；失败进 `Error_Handler()`。
- 验证：**FLASH 14024 B (1.34%) / RAM 2248 B (1.72%)**；串口 banner + `lyf`；LED 红蓝交替正常。
- 顺带修正：`bsp/src/apm32f4xx_gpio_cfg.c` 适配重命名后的 `LED_RED_GPIO_PORT` 宏。

### 2026-12-06 · device 板型选择机制
- CMake 新增 `BOARD` cache 变量（默认 `voltduo_board`）：校验 `device/<BOARD>/include/board_modules.h`，只编译 `device/generic` + 选中板目录，并生成 `BOARD_VOLTDUO_BOARD=1` 宏；非法值在 configure 阶段报错并列出可选板型。
- 板级目录新增 `board_modules_register()` 统一注册入口；`app/src/system.c` 不再直接引用 `g_led_module`，`CONFIG_MODULE_BOARD_LED` 合并为 `CONFIG_MODULE_BOARD`。
- LED 引脚宏与 GPIO 初始化从 `bsp` 移到 `device/voltduo_board`：`led.h` 提供端口/引脚/时钟宏，`led_init()` 自行配置推挽输出；`DAL_GPIO_Config()` 留空，待板级公共引脚使用。
- 新增板子时：复制板级目录 → 改 `led.h` 与 `board_modules.c` → `-DBOARD=<名字>`，app 与 CMake 主体不动。
- 验证：**FLASH 14064 B (1.34%) / RAM 2248 B (1.72%)**；烧录后串口 banner + `lyf` 正常；`-DBOARD=not_a_board` 报错并列出 `voltduo_board`。

### 2026-12-07 · 状态返回值统一为 int8_t
- 模块注册/初始化、`system_init()`、`board_modules_register()` 等状态返回统一 `int8_t`（0 成功，-1 失败）；错误码不能用 `uint8_t`，否则 -1 会变成 255。
- `main`、`_write`、`fputc`、`LOG_FUNC_T` 等 libc/厂商固定签名保持 `int`。
- 实测：RAM 不变（2248 B），FLASH +4 B（符号扩展）；`int8_t` 的收益是取值范围明确，不是省内存/提速。
- `AGENTS.md` 新增第十一节，记录该约定。

### 2026-12-07 · 函数命名：动作词统一放最后
- `system_module_init_all` → `system_module_all_init`，`system_module_deinit_all` → `system_module_all_deinit`，`system_module_get_state` → `system_module_state_get`。
- `led_set_alternate` → `led_alternate_set`。
- 同步 module/blink/board README 与移植教程；`AGENTS.md` 第八节新增“动作词永远放最后”规则。
- 仅改名，编译占用不变：**FLASH 14068 B / RAM 2248 B**。

### 2026-12-07 · 声明对齐规范
- `module.h`：结构体成员按类型列/声明符列/注释列对齐，连续函数声明按返回类型/函数名/行尾注释对齐。
- `system.h`：`void` 补齐空格，与 `int8_t` 的函数名对齐，行尾注释同列。
- `AGENTS.md` 新增 9.3：声明对齐要求与示例，明确只用空格、不用 Tab。

### 2026-12-07 · 变量定义必须写用途注释
- `module.c`：`s_slots` / `s_count`、槽位结构体成员、各局部变量补用途注释，并保持类型/变量名/注释列对齐。
- `main.c`：`banner` / `s_blink` / `last_beat` / `now`；`gen_led.c`：`state`；`led.c`：`s_led` / `gpio_init` / `i`。
- `AGENTS.md` 新增第十二节：所有变量定义必须在声明行尾说明用途。
- 验证：编译通过，**FLASH 14056 B / RAM 2248 B** 不变。

### 2026-12-07 · module.h 注释补全
- `system_module_level_t` / `system_module_state_t` 每个枚举成员补用途注释，`LEVEL_COUNT` 也说明用途。
- 两个函数指针 typedef 补注释和对齐：`system_module_init_fn_t` 标明 0 成功 / -1 失败。
- `AGENTS.md` 第十二节补充：枚举成员、函数指针 typedef 同样要写用途注释。

### 2026-12-07 · 枚举/结构体定义补类型说明
- `module.h`：`system_module_level_t` / `system_module_state_t` / `system_module_t` 定义前补块注释，说明类型代表什么。
- `module.c`：`system_module_slot_t` 补块注释。
- `blink.h`：`blink_t` 补块注释；`led.h`：`led_id_t` 补块注释并给三个枚举成员加说明。
- `AGENTS.md` 第十二节更名为“变量与类型注释”，新增：每个 enum/struct/union 定义前必须说明类型作用。
- 验证：编译通过，**FLASH 14056 B / RAM 2248 B** 不变。

### 2026-12-07 · 修正模块类型语义
- `system_module_level_t` 的说明从“模块初始化阶段”改为“模块类型（层级）”：BOARD/DEVICE/SERVICE/APP 首先是模块所属层，初始化顺序是注册表按该类型排序的结果。
- `level` / `order` 字段注释、`module.c` 排序说明、module README 同步改为“按类型排序，再按 order 排序”。

### 2026-12-07 · 枚举 typedef 统一用 _e
- `system_module_level_t` → `system_module_level_e`，`system_module_state_t` → `system_module_state_e`，`led_id_t` → `led_id_e`。
- 枚举 tag 与 typedef 同名、都以 `_e` 结尾；结构体仍是 tag `_s`、别名 `_t`，函数指针 typedef 仍用 `_t`。
- `AGENTS.md` 第八节更新命名规则；module/led 相关 README 与移植教程同步。
- 验证：编译通过，**FLASH 14056 B / RAM 2248 B** 不变。

## 三、下一步（近 3 天）

| # | 任务 | 通过标准 |
|---|---|---|
| 1 | APM32 板验收（**7 天退货窗口**） | 芯片丝印 `APM32F407VGT7`、记录 HSE 晶振频率、确认 LAN8720A + RJ45、双 CAN 收发器在位 |
| 2 | 模块自检：USB-CAN / 隔离 USB-485 / DAP-Link | USB-485 短接 A-B 自收发成功；pyocd 能连上 DAP-Link |
| 3 | RT-Thread BSP 编译 + 烧录 | `scons` 过，串口 115200 出现 banner + `msh >` |
| 4 | 管理核三条总线自检 | 以太网 ping 通（192.168.10.x）、CAN 与 USB-CAN 互发、485 Modbus 一问一答 |
| 5 | 第二批下单（第 2 周末前） | 功率板 + 限流电源 + 假负载 + 继电器 + 断路器 |

---

## 四、关键决策记录

| 日期 | 决策 | 理由 |
|---|---|---|
| V1.1 | 管理核选 APM32F407 | RT-Thread 有官方 BSP（`bsp/apm32/`，含 CAN/ETH 宏），3 天可跑通；GD32H757 无 PHY 且 BSP 仅 GPIO/UART，需 1.5-2 周移植 |
| V1.1 | 用 PC 上位机替代 ESP32S3+Android | 与所学开源 EMS 的 PC 形态一致；BMS/电表模拟与 EMS 同机运行 |
| V1.1 | CAN 用经典 2.0B | 工商业储能 BMS 主流形态；板载 TJA1042 上限 1 Mbit/s |
| V1.2 | 控制核选 F280049C（非 F2800137） | 4×CMPSS + 3×ADC + PGA/SDFM，资料最全；0137 国内更贵且 CMPSS 余量小 |
| 12-02 | C2000Ware 用官方安装器 | GitHub 源码树缺产品注册信息，CCS 无法识别 |
| 12-02 | `C:\Users\lyf\ti` 与 workspace 用 junction 指向 D 盘 | 统一工具链在 D 盘，CCS 路径不变 |

---

## 五、相关文档

- 现行方案：[`VoltDuo-实施方案-V1.2.docx`](VoltDuo-实施方案-V1.2.docx)
- 采购跟踪：[`procurement.md`](procurement.md)
- 架构图：[`figs/arch.png`](figs/arch.png)
- 文档索引与验收记录：[`README.md`](README.md)
