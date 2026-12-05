<!-- =========== ai-ds add begin =========== -->
# app/include —— 应用层头文件

对外暴露应用层的类型、宏与函数声明，**不放实现**。

## 规则

- 每个头文件带 include 守卫，C++ 兼容用 `extern "C"`；
- 只 include 下层**接口头**（service/device 的 include），不 include 其内部实现或 `bsp/` 的寄存器定义；
- 命名与 `src/` 下同名 `.c` 对应。

## 当前内容

- `main.h`：官方例程原样，仅 include `apm32f4xx_dal.h`。
<!-- =========== ai-ds add end =========== -->
