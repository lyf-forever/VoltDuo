<!-- =========== ai-ds add begin =========== -->
# bsp/src —— 板级实现

板级配置的具体实现，与 `include/` 下同名头文件配对。

## 文件

| 文件 | 作用 |
|---|---|
| `apm32f4xx_device_cfg.c` | `DAL_DeviceConfig()`：DAL_Init → 时钟 → 外设时钟 → GPIO → USART1 → CAN1 → NVIC |
| `apm32f4xx_rcm_cfg.c` | 外设时钟使能（官方为空，按需填） |
| `apm32f4xx_gpio_cfg.c` | 本板 LED 引脚初始化（PB0/PB1，上电熄灭） |
| `apm32f4xx_usart_cfg.c` | USART1 初始化 + MSP（PA9/PA10，AF7）+ printf 重定向 |
| `apm32f4xx_can_cfg.c` | CAN1 初始化（本板 PB9/PB8；模式/速率待实现） |
| `apm32f4xx_nvic_cfg.c` | 中断优先级 |
| `apm32f4xx_int.c` | 中断向量（NMI/HardFault/…/CAN1_RX0） |

## 本板配置清单

| 文件 | 配置 |
|---|---|
| `apm32f4xx_device_cfg.c` | `PLLB = 25U`（25 MHz HSE） |
| `apm32f4xx_gpio_cfg.c` | LED 引脚初始化（PB0/PB1，上电熄灭） |
| `apm32f4xx_can_cfg.c` | 引脚 PB9/PB8；模式/时序/滤波器待实现（TODO） |
| `apm32f4xx_device_cfg.h` | 只聚合本板 cfg 头 |

AI 改动包在 `/* =========== ai-ds modify begin/end =========== */` 内。

## 新增外设时

1. 加 `apm32f4xx_xxx_cfg.{c,h}`（厂商风格命名）；
2. 在 `apm32f4xx_device_cfg.c` 的 `DAL_DeviceConfig()` 里按依赖顺序挂接；
3. 中断处理加到 `apm32f4xx_int.c`，声明加到 `apm32f4xx_int.h`。
<!-- =========== ai-ds add end =========== -->
