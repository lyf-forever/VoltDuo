<!-- =========== ai-ds add begin =========== -->
# service/can —— BMS CAN 处理

CAN 2.0B @500 kbit/s 的事件驱动处理：BMS 报文解析、SOC/限流提取、丢帧与超时统计。

## 放什么

- CAN 报文 ID 表与解析（电压/电流/SOC/温度/故障码）；
- 接收回调、超时判定、丢帧计数；
- 对上层暴露 `canbms_get_status()` 这类语义接口。

## 不放什么

- CAN 外设初始化（在 `bsp/` 的 `apm32f4xx_can_cfg.c`）；
- 功率仲裁与状态迁移（在 `app/`）。

## 依赖

`bsp/`（hcan1）、`device/`（如需外置收发器状态）、`component/`。

## 验收

总线负载 < 60%，丢帧可统计。

## 状态

待开发（第 9-10 周与管理核 CAN 联调）。
<!-- =========== ai-ds add end =========== -->
