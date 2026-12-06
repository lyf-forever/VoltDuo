/* =========== ai-ds add begin =========== */
/**
 * @file    gen_led.c
 * @brief   通用单路 LED 驱动实现
 *
 * 只做器件语义：亮/灭/翻转。所有板级差异（端口、引脚、极性）由 gen_led_bind 传入
 */

#include <stddef.h>
#include "gen_led.h"

/**
 * @brief  绑定 LED：记录端口、引脚与极性
 * @param  led        [out] LED 对象指针
 * @param  port       [in]  GPIO 端口，如 GPIOB
 * @param  pin        [in]  GPIO 引脚掩码，如 GPIO_PIN_0
 * @param  active_low [in]  1 = 低电平点亮，0 = 高电平点亮
 * @return 无
 * @note   led 为 NULL 时直接返回；不配置 GPIO 时钟与模式
 */
void gen_led_bind(gen_led_t *led, GPIO_TypeDef *port, uint16_t pin, uint8_t active_low)
{
    if (NULL == led)
    {
        return;
    }
    led->port       = port;
    led->pin        = pin;
    led->active_low = active_low ? 1U : 0U;
}

/**
 * @brief  按逻辑值写 LED，内部按 active_low 换算电平
 * @param  led [in,out] LED 对象，须已绑定
 * @param  on  [in]     1 = 点亮，0 = 熄灭
 * @return 无
 * @note   led/port 为空或 pin 为 0 时直接返回
 */
void gen_led_write(gen_led_t *led, uint8_t on)
{
    GPIO_PinState state;   /* 按极性换算后的实际引脚电平 */

    if ((NULL == led) || (NULL == led->port) || (0U == led->pin))
    {
        return;    // 无效返回
    }

    if (on)   // 点亮
    {
        state = led->active_low ? GPIO_PIN_RESET : GPIO_PIN_SET;
    }
    else      // 熄灭
    {
        state = led->active_low ? GPIO_PIN_SET : GPIO_PIN_RESET;
    }

    DAL_GPIO_WritePin(led->port, led->pin, state);
}

/**
 * @brief  点亮 LED
 * @param  led [in,out] LED 对象，须已绑定
 * @return 无
 * @note   等价于 gen_led_write(led, 1)
 */
void gen_led_on(gen_led_t *led)
{
    gen_led_write(led, 1U);
}

/**
 * @brief  熄灭 LED
 * @param  led [in,out] LED 对象，须已绑定
 * @return 无
 * @note   等价于 gen_led_write(led, 0)
 */
void gen_led_off(gen_led_t *led)
{
    gen_led_write(led, 0U);
}

/**
 * @brief  翻转 LED 当前亮灭状态
 * @param  led [in,out] LED 对象，须已绑定
 * @return 无
 * @note   直接翻转 ODR；led/port 为空或 pin 为 0 时直接返回
 */
void gen_led_toggle(gen_led_t *led)
{
    if ((NULL == led) || (NULL == led->port) || (0U == led->pin))
    {
        return;
    }
    DAL_GPIO_TogglePin(led->port, led->pin);
}
/* =========== ai-ds add end =========== */
