/* =========== ai-ds add begin =========== */
/**
 * @file    led.h
 * @brief   VoltDuo 本板 LED 绑定（D2 红 = PB0，D3 蓝 = PB1）
 */

#ifndef LED_H
#define LED_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "module.h"

typedef enum led_id_e
{
    LED_RED = 0,
    LED_BLUE,
    LED_COUNT
} led_id_t;

void led_init(void);                       /* 绑定本板 LED 并全部熄灭 */
void led_on(led_id_t id);                  /* 点亮指定 LED */
void led_off(led_id_t id);                 /* 熄灭指定 LED */
void led_toggle(led_id_t id);              /* 翻转指定 LED */
void led_offAll(void);                    /* 全部熄灭 */
void led_set_alternate(uint8_t red_on);    /* 红亮蓝灭 / 红灭蓝亮 */

extern const system_module_t g_led_module; /* 模块描述符，供 system_init 注册 */

#ifdef __cplusplus
}
#endif

#endif /* LED_H */
/* =========== ai-ds add end =========== */
