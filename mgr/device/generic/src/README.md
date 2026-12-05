<!-- =========== ai-ds add begin =========== -->
# device/generic/src —— 通用器件实现

- `gen_led.c`：按 `gen_led_t` 里的端口/引脚/极性做写操作；参数非法时直接返回。
- 不配置 GPIO 时钟与模式（由 `bsp/` 负责），不包含任何板级宏。
<!-- =========== ai-ds add end =========== -->
