<!-- =========== ai-ds add begin =========== -->
# device/voltduo_board/include —— 本板 BSP 头文件

- `drv_led.h`：`voltduo_led_t` 枚举与 LED 接口声明。
- 上层只 include 本头文件，不直接使用 `BOARD_LED_*` 引脚宏（宏属于 bsp 层内部实现）。
<!-- =========== ai-ds add end =========== -->
