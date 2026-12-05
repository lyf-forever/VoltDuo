<!-- =========== ai-ds add begin =========== -->
# device/voltduo_board —— 本板 BSP（VoltDuo 管理核）

按 **VoltDuo 实际板卡**编写的板载器件适配，提供 LED 等器件语义接口。

## 器件与引脚（本板）

| 器件 | 引脚 | 极性 |
|---|---|---|
| D2 红灯 | PB0 | 低电平点亮 |
| D3 蓝灯 | PB1 | 低电平点亮 |
| D4 绿灯 | — | 电源指示灯，直连 GND，不受控 |

按键 PE3-PE6 暂未封装，等实际用到再在本目录加 `voltduo_key_*`。

## 接口

```c
typedef enum { VOLTDUO_LED_RED = 0, VOLTDUO_LED_BLUE, VOLTDUO_LED_COUNT } voltduo_led_t;

void voltduo_led_on(voltduo_led_t led);
void voltduo_led_off(voltduo_led_t led);
void voltduo_led_toggle(voltduo_led_t led);
void voltduo_led_all_off(void);
```

## 依赖与前提

- 引脚定义在 `bsp/include/apm32f4xx_gpio_cfg.h`（`BOARD_LED_*` 宏），GPIO 初始化在 `bsp` 的 `DAL_GPIO_Config()`；
- 调用前必须先执行 `DAL_DeviceConfig()`；
- 本层不直接操作寄存器，只做器件语义。
<!-- =========== ai-ds add end =========== -->
