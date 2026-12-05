/* =========== ai-ds modify begin =========== */
/**
 * @file    main.c
 * @brief   VoltDuo 管理核应用入口 —— 最小验证：串口心跳 + LED 交替
 *
 * 依赖方向：app → service/log、device/voltduo_board → bsp → platform
 */

#include "main.h"
#include "apm32f4xx_device_cfg.h"
#include "drv_led.h"
#include "log.h"

#define HEARTBEAT_STR   "lyf\r\n"
#define LOOP_DELAY      9000000U    /* 约 0.5 s @168MHz，仅作粗略延时 */

static void DelayLoop(volatile uint32_t count);
static void LED_ToggleAlternate(void);

int main(void)
{
    static const char banner[] =
        "\r\n"
        "================================\r\n"
        " VoltDuo mgr minimal template\r\n"
        " HSE = 25 MHz, SYSCLK = 168 MHz\r\n"
        " UART1 = PA9/PA10 @115200\r\n"
        " LED   = PB0(red) / PB1(blue), active-low\r\n"
        "================================\r\n";

    /* 板级：时钟 + GPIO + USART1 + CAN1(待实现) + NVIC */
    DAL_DeviceConfig();

    /* 器件层：LED 默认熄灭（引脚已由 bsp 初始化） */
    voltduo_led_all_off();

    LOG_Print("%s", banner);

    for (;;)
    {
        LOG_Print("%s", HEARTBEAT_STR);

        /* 红蓝交替：一亮一灭 */
        LED_ToggleAlternate();

        DelayLoop(LOOP_DELAY);
    }
}

static void DelayLoop(volatile uint32_t count)
{
    while (count--)
    {
        __NOP();
    }
}

/**
 * @brief  红蓝交替：一个亮、另一个灭
 */
static void LED_ToggleAlternate(void)
{
    static uint8_t phase = 0U;

    phase = !phase;
    if (phase)
    {
        voltduo_led_on(VOLTDUO_LED_RED);
        voltduo_led_off(VOLTDUO_LED_BLUE);
    }
    else
    {
        voltduo_led_off(VOLTDUO_LED_RED);
        voltduo_led_on(VOLTDUO_LED_BLUE);
    }
}
/* =========== ai-ds modify end =========== */
