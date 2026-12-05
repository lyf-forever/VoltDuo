<!-- =========== ai-ds add begin =========== -->
# service —— 服务层

收敛**通用能力**：与具体产品无关、可被多个应用复用的功能。

## 放什么

- 日志、参数管理、协议栈（Modbus/CAN 解析）、存储、诊断、升级、告警；
- 以"服务"为单位建子目录，一个服务一个目录（`<service>/include` + `src`）。

## 不放什么

- 具体器件时序（→ `device/`）；
- 板级引脚与时钟（→ `bsp/`）；
- 产品业务判断（→ `app/`）。

## 依赖规则

允许依赖 `device/`、`bsp/`、`component/`；被 `app/` 调用；**不得反向依赖 app**。

## 当前内容

- `log/`：官方 LOG 组件（`LOGI/LOGE` 宏 + 可替换回调），已有代码；
- `can/`、`comm/`、`modbus/`、`ota/`：目录与 README 已建，代码待开发。

## 后续规划

`param/`（参数双备份）、`storage/`（EEPROM/Flash 抽象）、`diag/`（诊断与告警）。
<!-- =========== ai-ds add end =========== -->
