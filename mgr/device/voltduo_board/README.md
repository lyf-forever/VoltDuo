<!-- =========== ai-ds add begin =========== -->
# device/voltduo_board —— 本板器件绑定

只描述"VoltDuo 这块板子上，器件接在哪个引脚、什么极性"；亮灭逻辑在
`device/generic/gen_led`，闪烁策略在 `component/blink`。

## 器件与引脚

| 器件 | 引脚 | 极性 |
|---|---|---|
| D2 红灯 | PB0 | 低电平点亮 |
| D3 蓝灯 | PB1 | 低电平点亮 |
| D4 绿灯 | — | 电源指示灯，直连 GND，不受控 |

按键 PE3-PE6 暂未封装，等实际用到再加 `board_key`。

## 接口

```c
typedef enum board_led_id_e {
    BOARD_LED_RED = 0,
    BOARD_LED_BLUE,
    BOARD_LED_COUNT
} board_led_id_t;

void board_led_init(void);
void board_gen_led_on(board_led_id_t id);
void board_gen_led_off(board_led_id_t id);
void board_gen_led_toggle(board_led_id_t id);
void board_led_all_off(void);
void board_gen_led_set_alternate(uint8_t red_on);   /* 红亮蓝灭 / 红灭蓝亮 */
```

## 依赖与前提

- 引脚宏来自 `bsp/include/apm32f4xx_gpio_cfg.h`；GPIO 时钟与模式由 `bsp` 的 `DAL_GPIO_Config()` 配置；
- 调用 `board_led_*` 前必须先执行 `DAL_DeviceConfig()` 和 `board_led_init()`；
- 本目录不直接操作寄存器。
<!-- =========== ai-ds add end =========== -->
