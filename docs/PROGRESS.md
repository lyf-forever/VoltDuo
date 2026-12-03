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

---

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
