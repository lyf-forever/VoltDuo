<!-- =========== ai-ds add begin =========== -->
# service/log —— 日志服务

官方 LOG 组件的原样副本，提供分级日志宏：`LOGD / LOGI / LOGW / LOGE`。

## 用法

```c
static const char *tag = "main";
LOGI(tag, "CAN1 polling test is PASSED\r\n");
```

## 输出路径

`LOG_Print()` → 回调（默认 `vprintf`）→ newlib `_write()` → `USART1`（`bsp/src/apm32f4xx_usart_cfg.c` 的重定向）。

## 可替换输出

`LOG_SetCallback()` 可换掉默认 `vprintf`，例如改成直接调 `DAL_UART_Transmit` 或写环形缓冲——适合后续接入 RT-Thread 的 `rt_kprintf`。

## 依赖

- 依赖 `bsp/` 已初始化 USART1；
- 不依赖 `device/`、`app/`；
- 被 `app/` 与其它 service 调用。

## 规划（原 mgr/logger）

当前是官方 LOG 基线（同步打印）。后续日志任务需要：

- SPSC 无锁环形缓冲，打印不阻塞调用者；
- 掉电保存与时间戳；
- 要求启动后堆用量恒定（不动态分配）。
<!-- =========== ai-ds add end =========== -->
