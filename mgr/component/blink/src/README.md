<!-- =========== ai-ds add begin =========== -->
# component/blink/src —— 闪烁引擎实现

- `blink.c`：到达半周期就翻转状态并调用 `write`；`half_ms == 0` 时按 1 ms 处理。
- 不访问硬件、不读时钟，输入非法指针直接返回。
<!-- =========== ai-ds add end =========== -->
