<!-- =========== ai-ds add begin =========== -->
# device/voltduo_board/src —— 本板绑定实现

- `board_led.c`：把 PB0/PB1、低电平点亮绑定到 `device/generic/gen_led` 的 `gen_led_t`，并提供按 ID 操作的封装。
- 引脚宏来自 `bsp/include/apm32f4xx_gpio_cfg.h`；GPIO 初始化在 `bsp` 的 `DAL_GPIO_Config()`，本文件不重复配置。
<!-- =========== ai-ds add end =========== -->
