<!-- =========== ai-ds add begin =========== -->
# bsp/include —— 板级头文件

板级层对外接口，供 `device/`、`service/`、`app/` 使用。

## 文件

| 文件 | 作用 |
|---|---|
| `apm32f4xx_device_cfg.h` | `DAL_DeviceConfig()` / `DAL_SysClkConfig()` 声明，聚合其余 cfg 头 |
| `apm32f4xx_rcm_cfg.h` | 外设时钟配置 |
| `apm32f4xx_gpio_cfg.h` | 板载 LED 引脚宏（PB0/PB1）与 `DAL_GPIO_Config()` 声明 |
| `apm32f4xx_usart_cfg.h` | `huart1` 声明与 USART1 配置 |
| `apm32f4xx_can_cfg.h` | `hcan1` 声明与 CAN1 配置 |
| `apm32f4xx_nvic_cfg.h` | 中断优先级分组与使能 |
| `apm32f4xx_dal_cfg.h` | DAL 全局配置 |
| `apm32f4xx_int.h` | 中断服务函数声明 |

## 规则

- 只暴露"板子提供什么"，不暴露寄存器细节；
- 不 include 上层（device/service/app）的头文件；
- 保持厂商原名与内容，改动须加 `ai-ds` 标记。
<!-- =========== ai-ds add end =========== -->
