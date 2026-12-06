<!-- =========== ai-ds add begin =========== -->
# device/voltduo_board/src —— 本板绑定实现

- `led.c`：配置 PB0/PB1 推挽输出，把低电平点亮绑定到 `device/generic/gen_led` 的 `gen_led_t`，并提供按 ID 操作的封装。
- `board_modules.c`：`board_modules_register()` 注册本板模块（当前只有 `g_led_module`）。
- 引脚宏来自同目录 `include/led.h`；GPIO 初始化也在 `led.c`，`bsp` 不再重复配置。
<!-- =========== ai-ds add end =========== -->
