<!-- =========== ai-ds add begin =========== -->
# device/generic —— 通用器件驱动

不绑定具体板子的器件驱动：端口、引脚、极性由调用者通过 `*_bind()` 传入。

## 放什么

- 参数化的器件驱动：LED、按键、蜂鸣器等；
- 只做器件语义（亮/灭/翻转、按下/松开），不关心它接在哪个引脚；
- 同一 MCU 平台、多块板可复用。

## 不放什么

- 具体板的引脚绑定（→ `device/voltduo_board/`）；
- 引脚时钟与模式配置（→ `bsp/`）；
- 闪烁/呼吸等行为策略（→ `component/`）。

## 依赖

`bsp/`、`platform/`（DAL 类型）；被 `device/voltduo_board/`、`app/` 使用。

## 当前内容

- `include/gen_led.h`、`src/gen_led.c`：单路 LED 驱动（`gen_led_t` + `gen_led_bind/on/off/toggle/write`）。
<!-- =========== ai-ds add end =========== -->
