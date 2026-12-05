<!-- =========== ai-ds add begin =========== -->
# device/voltduo_board/include —— 本板绑定头文件

- `board_led.h`：`board_led_id_t` 枚举与 `board_led_*` / `board_gen_led_*` 接口声明。
- 上层只 include 本头文件，不直接使用 `BOARD_LED_*` 引脚宏（宏属于 bsp 层内部实现）。
<!-- =========== ai-ds add end =========== -->
