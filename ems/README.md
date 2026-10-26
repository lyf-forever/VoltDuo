# VoltDuo · ems —— PC 上位机与仿真（Python）

> 一台 PC 同时饰演两个角色：**被控侧**（BMS 模拟器、电表模拟，经 USB-CAN / USB-RS485 接入物理总线）与**管理侧**（EMS-lite 上位机，以太网 Modbus TCP）。设计蓝本取自开源工商业储能 EMS 参考实现与行业 EMS 技术方案。

## 三大模块

|     模块     |     形态     |     职责     |     状态     |
| `ems_lite/` | Modbus TCP 主站（Python） | 轮询管理核寄存器；实时曲线与日志导出；**安全约束折叠引擎演示**（SOC 上下限、BMS 禁充禁放、PCS 限功率、温度等约束求交为唯一功率区间并可视化）；**策略仲裁演示**（峰谷套利、需量管理按优先级加权输出目标功率） | 待开发 |
| `bms_sim/` | CAN 节点模拟器（USB-CAN） | 安时积分 + OCV 校正的 SOC 模型、故障码体系；可注入过充 / 过放 / 单体压差 / 过温四类故障；以 CAN 2.0B @500kbit/s 报文接入管理核 | 待开发 |
| `meter_sim/` | Modbus-RTU 从站（USB-RS485） | 遥测遥信数据源，验证轮询调度 | 待开发 |

## 目录规划

```
ems/
├── ems_lite/       # Modbus TCP 主站 + 约束折叠 + 策略仲裁演示
├── bms_sim/        # BMS 模拟器（SOC 模型 + 故障注入）
├── meter_sim/      # 电表模拟（Modbus-RTU 从站）
├── config/         # 总线参数、寄存器映射、约束配置
└── README.md
```

## 快速开始

```bash
python -m venv .venv
.venv\Scripts\activate
pip install -r requirements.txt   # 预计依赖：pymodbus、python-can
```

## 里程碑与验收

| 周次 | 任务 | 验收标准 |
|---|---|---|
| 第 9-10 周 | BMS 模拟器（SOC 模型 + 故障注入）与管理核 CAN 联调 | SOC 模拟误差 <3%（与真值模型对比）；拔线/丢帧场景配合降级测试 |
| 第 15-16 周 | EMS-lite 接入、72h 老化数据展示、策略演示 | Modbus 轮询周期 <100ms；断线重连；策略输出经管理核仲裁生效 |

## 范围边界（重要）

- 全部为**展示级仿真**：实时控制链路不依赖、不经过本目录任何模块；
- 不承诺 AGC/AVC 等调度级指标（学习台架不做调度对接；IEC 104 / DL/T 645 仅文档级认知扩展）；
- 策略模块合计控制在两千行以内，防止范围失控挤占主线。

## 关联

- 帧协议与寄存器映射：[../common/README.md](../common/README.md)
- 故障注入工具与验收脚本：[../tools/README.md](../tools/README.md)
- 验收记录：[../docs/README.md](../docs/README.md)
