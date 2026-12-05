/* =========== ai-ds add begin =========== */
/**
 * @file    drv_led.h
 * @brief   VoltDuo 管理核板载器件接口（LED）
 */

#ifndef DRV_LED_H
#define DRV_LED_H

#ifdef __cplusplus
extern "C" {
#endif

typedef enum voltduo_led_e
{
    VOLTDUO_LED_RED = 0,    /* D2，PB0，低电平点亮 */
    VOLTDUO_LED_BLUE,       /* D3，PB1，低电平点亮 */
    VOLTDUO_LED_COUNT
} voltduo_led_t;

void voltduo_led_on(voltduo_led_t led);
void voltduo_led_off(voltduo_led_t led);
void voltduo_led_toggle(voltduo_led_t led);
void voltduo_led_all_off(void);

#ifdef __cplusplus
}
#endif

#endif /* DRV_LED_H */
/* =========== ai-ds add end =========== */
