<!-- =========== ai-ds add begin =========== -->
# bsp —— 板级支持层

收敛**板级资源差异**：时钟、引脚复用、外设实例、中断向量、板级初始化入口。

## 放什么

- 晶振与 PLL 配置、总线分频、Flash 等待周期；
- 芯片外设引脚定义与复用号（USART/CAN 等）；
- USART / CAN / SPI / I2C / ADC 的实例配置与 MSP 初始化；
- 中断优先级、中断服务函数；
- `DAL_DeviceConfig()` —— 全板初始化入口；
- `bsp_board_module` —— 把上述初始化包装成注册表可用的模块描述符。

## 不放什么

- 器件语义（"LED 亮"、"传感器读温度" → `device/`）；
- 板载器件引脚与 GPIO 初始化（→ `device/<board>/`，随板型选择）；
- 协议与业务（→ `service/` / `app/`）；
- 厂商库源码（→ `platform/` 外部 SDK）。

## 依赖规则

依赖 `platform/` 与 `component/`；被 `device/`、`service/`、`app/` 调用，**不得反向依赖**上层。

## 本板关键事实

| 项 | 值 |
|---|---|
| HSE | 25 MHz（PLLB=25 → 168 MHz SYSCLK） |
| 控制台串口 | USART1 PA9/PA10，115200 |
| CAN1 | PB9/PB8；模式/速率待配置 |
| LED | D2=PB0、D3=PB1，低电平点亮 |

## 文件命名

保持厂商原名 `apm32f4xx_*_cfg.c`，便于与 SDK 例程 `diff`；不改成 `bsp_xxx.c`。
<!-- =========== ai-ds add end =========== -->
