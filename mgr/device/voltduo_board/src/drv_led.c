/* =========== ai-ds add begin =========== */
/**
 * @file    drv_led.c
 * @brief   VoltDuo 板载 LED 实现
 *
 * 引脚宏来自 bsp 层；本文件只做器件语义（亮/灭/翻转），不碰时钟与寄存器配置。
 */

#include "drv_led.h"
#include "apm32f4xx_dal.h"
#include "apm32f4xx_gpio_cfg.h"

static const uint16_t s_ledPin[VOLTDUO_LED_COUNT] =
{
    BOARD_LED_RED_PIN,
    BOARD_LED_BLUE_PIN,
};

static uint16_t voltduo_led_pin(voltduo_led_t led)
{
    if ((unsigned)led >= (unsigned)VOLTDUO_LED_COUNT)
    {
        return 0U;
    }
    return s_ledPin[led];
}

void voltduo_led_on(voltduo_led_t led)
{
    DAL_GPIO_WritePin(BOARD_LED_GPIO_PORT, voltduo_led_pin(led), GPIO_PIN_RESET);   // 低电平点亮
}

void voltduo_led_off(voltduo_led_t led)
{
    DAL_GPIO_WritePin(BOARD_LED_GPIO_PORT, voltduo_led_pin(led), GPIO_PIN_SET);
}

void voltduo_led_toggle(voltduo_led_t led)
{
    DAL_GPIO_TogglePin(BOARD_LED_GPIO_PORT, voltduo_led_pin(led));
}

void voltduo_led_all_off(void)
{
    DAL_GPIO_WritePin(BOARD_LED_GPIO_PORT, BOARD_LED_ALL_PINS, GPIO_PIN_SET);
}
/* =========== ai-ds add end =========== */
