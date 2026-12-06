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

按键 PE3-PE6 暂未封装，等实际用到再加 `led` 之外的 `key` 模块。

## 接口

```c
typedef enum led_id_e {
    LED_RED = 0,
    LED_BLUE,
    LED_COUNT
} led_id_t;

void led_init(void);
void led_on(led_id_t id);
void led_off(led_id_t id);
void led_toggle(led_id_t id);
void led_all_off(void);
void led_set_alternate(uint8_t red_on);   /* 红亮蓝灭 / 红灭蓝亮 */
```

## 模块注册

`include/board_modules.h` 暴露统一入口：

```c
int board_modules_register(void);   /* 注册本板全部设备模块 */
```

`system_init()` 调用它完成本板模块注册，初始化顺序仍由 `component/module` 的 level/order 决定。新增板载器件时只改 `src/board_modules.c`。

## 依赖与前提

- 引脚宏、GPIO 时钟与模式配置都在本目录（`led.h` / `led.c`），不再依赖 `bsp` 的 `DAL_GPIO_Config()`；
- `led_init()` 自己开 GPIOB 时钟、配置推挽输出并置高熄灭；
- 本目录通过 `-DBOARD=voltduo_board` 选中（默认值）。
<!-- =========== ai-ds add end =========== -->
