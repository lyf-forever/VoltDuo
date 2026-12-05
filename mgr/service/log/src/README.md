<!-- =========== ai-ds add begin =========== -->
# service/log/src —— 日志服务实现

- `log.c`：`LOG_Print()` 展开可变参数并按回调输出，末尾 `fflush(stdout)` 保证及时刷出。
- 默认回调 `vprintf`，最终走 `_write()` 重定向到 USART1。
- 官方原样，未改动；如需改输出后端，用 `LOG_SetCallback()`，不要改本文件。
<!-- =========== ai-ds add end =========== -->
