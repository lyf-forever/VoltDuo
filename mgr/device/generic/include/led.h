/* =========== ai-ds add begin =========== */
/**
 * @file    led.h
 * @brief   通用单路 LED 驱动（参数化端口 / 引脚 / 极性）
 *
 * 不绑定具体板子：调用者通过 led_bind() 传入端口、引脚和极性。
 * 引脚的时钟与模式必须由 bsp 层预先配置为推挽输出。
 */

#ifndef DEV_LED_H
#define DEV_LED_H

#ifdef __cplusplus
extern "C" {
#endif

#include "apm32f4xx_dal.h"

typedef struct led_s
{
    GPIO_TypeDef *port;
    uint16_t      pin;
    uint8_t       active_low;   /* 1 = 低电平点亮 */
} led_t;

void led_bind(led_t *led, GPIO_TypeDef *port, uint16_t pin, uint8_t active_low);
void led_write(led_t *led, uint8_t on);
void led_on(led_t *led);
void led_off(led_t *led);
void led_toggle(led_t *led);

#ifdef __cplusplus
}
#endif

#endif /* DEV_LED_H */
/* =========== ai-ds add end =========== */
