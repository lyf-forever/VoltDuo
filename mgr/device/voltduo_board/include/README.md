<!-- =========== ai-ds add begin =========== -->
# device/voltduo_board/include —— 本板绑定头文件

- `led.h`：LED 引脚/端口/时钟宏、`led_id_t` 枚举与 `led_*` 接口声明。
- `board_modules.h`：板级模块注册入口；构建系统靠它识别一个目录是不是板级目录。
- 上层只用 `led_*` 接口与 `board_modules_register()`，不直接使用 `LED_*` 引脚宏。
<!-- =========== ai-ds add end =========== -->
