<!-- =========== ai-ds add begin =========== -->
# device/voltduo_board/include —— 本板绑定头文件

- `led.h`：`led_id_t` 枚举与 `led_*` 接口声明。
- 上层只 include 本头文件，不直接使用 `LED_*` 引脚宏（宏属于 bsp 层内部实现）。
<!-- =========== ai-ds add end =========== -->
