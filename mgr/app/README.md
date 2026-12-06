<!-- =========== ai-ds add begin =========== -->
# app —— 应用层

收敛**业务变化**：命令处理、业务流程、控制策略、状态机、模式切换。

## 放什么

- 产品逻辑与任务编排；
- 状态机、策略计算、业务判断；
- `app_init()` / `app_start()` 这类入口（自写 app 时）。

## 不放什么

- 寄存器、HAL/DAL 调用、GPIO 引脚号；
- 具体器件时序（应该封装在 `device/`）；
- 通信协议细节（应该封装在 `service/`）。

## 依赖规则

允许依赖 `service/`、`device/`、`component/`；**禁止**直接依赖 `bsp/` 的寄存器细节与 `platform/`。

## 当前内容

- `include/system.h` + `src/system.c`：**组合根**，用 `CONFIG_MODULE_*` 决定注入哪些模块，`system_init()` 一次完成注册与按序初始化；
- `src/main.c`、`include/main.h`：最小验证（banner + 心跳 + LED 交替），不再逐个初始化外设。

> `system.c` 是组合根，允许引用各层模块描述符（包括 `bsp`）；这是唯一例外，其他 app 文件仍遵守上面的依赖规则。

## 规划（原 mgr/app）

- 管理状态机：待机 / 预充 / 运行 / 故障 的迁移；
- 功率限值仲裁（10 ms）：把 EMS 设定与安全约束折叠后的功率区间做二次校验，再下发 DSP。
<!-- =========== ai-ds add end =========== -->
