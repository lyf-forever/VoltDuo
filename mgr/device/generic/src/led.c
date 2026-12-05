/* =========== ai-ds add begin =========== */
/**
 * @file    led.c
 * @brief   通用单路 LED 驱动实现
 *
 * 只做器件语义：亮/灭/翻转。所有板级差异（端口、引脚、极性）由 led_bind 传入。
 */

#include "led.h"

void led_bind(led_t *led, GPIO_TypeDef *port, uint16_t pin, uint8_t active_low)
{
    if (led == 0)
    {
        return;
    }
    led->port       = port;
    led->pin        = pin;
    led->active_low = active_low ? 1U : 0U;
}

void led_write(led_t *led, uint8_t on)
{
    GPIO_PinState state;

    if ((led == 0) || (led->port == 0) || (led->pin == 0U))
    {
        return;
    }

    if (on)
    {
        state = led->active_low ? GPIO_PIN_RESET : GPIO_PIN_SET;
    }
    else
    {
        state = led->active_low ? GPIO_PIN_SET : GPIO_PIN_RESET;
    }
    DAL_GPIO_WritePin(led->port, led->pin, state);
}

void led_on(led_t *led)
{
    led_write(led, 1U);
}

void led_off(led_t *led)
{
    led_write(led, 0U);
}

void led_toggle(led_t *led)
{
    if ((led == 0) || (led->port == 0) || (led->pin == 0U))
    {
        return;
    }
    DAL_GPIO_TogglePin(led->port, led->pin);
}
/* =========== ai-ds add end =========== */
