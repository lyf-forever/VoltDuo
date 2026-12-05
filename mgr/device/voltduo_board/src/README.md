<!-- =========== ai-ds add begin =========== -->
# device/voltduo_board/src —— 本板 BSP 实现

- `drv_led.c`：LED 亮/灭/翻转/全灭，用一张枚举→引脚表做映射，非法入参有守卫。
- 引脚宏来自 `bsp/include/apm32f4xx_gpio_cfg.h`；GPIO 初始化在 `bsp` 的 `DAL_GPIO_Config()`，本文件不重复配置。
<!-- =========== ai-ds add end =========== -->
