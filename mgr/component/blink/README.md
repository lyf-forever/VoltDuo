<!-- =========== ai-ds add begin =========== -->
# component/blink —— 闪烁引擎

纯逻辑的定时状态机：每隔 `half_ms` 翻转一次输出，通过回调交给调用者。
不包含任何芯片头文件，可在 PC 上单独编译和测试。

## 接口

```c
typedef struct blink_s {
    uint32_t half_ms;
    uint32_t last_ms;
    uint8_t  state;
    void   (*write)(uint8_t on);
} blink_t;

void blink_init(blink_t *blink, uint32_t half_ms, void (*write)(uint8_t on));
void blink_tick(blink_t *blink, uint32_t now_ms);
```

## 用法

```c
static blink_t s_blink;

static void App_LedWrite(uint8_t on)
{
    board_gen_led_set_alternate(on);
}

blink_init(&s_blink, 500U, App_LedWrite);

/* 主循环 / 定时任务里 */
blink_tick(&s_blink, DAL_GetTick());
```

## 规则

- 只依赖 `<stdint.h>`；不 include `apm32f4xx_*.h`；
- 时间由调用者传入，组件不读时钟，便于单测；
- 时间戳用无符号减法，回绕安全。
<!-- =========== ai-ds add end =========== -->
