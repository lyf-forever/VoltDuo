<!-- =========== ai-ds add begin =========== -->
# cmake —— 交叉编译工具链定义

## 文件

- `arm-none-eabi.cmake`：CMake 工具链文件，在 `project()` 之前生效。

## 定义了什么

- 目标系统 `Generic` / 架构 `arm`；
- 编译器 `arm-none-eabi-gcc/g++`、汇编用 gcc；
- C 标准 C11；
- `CMAKE_TRY_COMPILE_TARGET_TYPE = STATIC_LIBRARY`（交叉编译不链接可执行文件做测试）；
- `FIND_ROOT_PATH_MODE_*`：只在工具链根目录找库与头文件。

## 使用方式

由 `CMakePresets.json` 的 `toolchainFile` 引用，不需要命令行传
`-DCMAKE_TOOLCHAIN_FILE`；换编译器（如换成 armclang）只改本文件。
<!-- =========== ai-ds add end =========== -->
