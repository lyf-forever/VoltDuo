<!-- =========== ai-ds add begin =========== -->
# platform —— 平台层（外部 SDK）

本层不放代码，指**芯片厂商提供的平台环境**：

| 内容 | 实际路径 |
|---|---|
| DAL 外设驱动（极海版 HAL） | `<APM32F4_SDK>/Libraries/APM32F4xx_DAL_Driver` |
| CMSIS 内核头 | `<APM32F4_SDK>/Libraries/CMSIS` |
| 启动文件 `startup_apm32f407xx.S` | `<APM32F4_SDK>/Libraries/Device/Geehy/APM32F4xx/Source/gcc` |
| `system_apm32f4xx.c`（SystemInit / SystemCoreClock） | 同上 |

`<APM32F4_SDK>` 由 `CMakePresets.json` 的 `APM32F4_SDK` 指定（当前为本机绝对路径）。

## 规则

1. **尽量不改**：修改只允许出现在 `bsp/` 的封装里，不直接改 SDK；
2. **上层不得直接依赖**：app/service/device 不允许包含 `apm32f4xx_dal_*.h`；
3. 不复制进仓库：SDK 体积大且会升级，用路径引用 + 构建时校验（`CMakeLists.txt` 里找不到就 `FATAL_ERROR`）。

## 什么时候改成入库

- 需要"clone 即编译"交付给他人；
- 转 RT-Thread BSP（其惯例是把厂商库放进 `libraries/` 随仓库锁定版本）。
<!-- =========== ai-ds add end =========== -->
