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

/* 本板 LED 接线：VCC_3V3 → LED → 330/270Ω → MCU，低电平点亮
 *   D2 红 = PB0；D3 蓝 = PB1；D4 绿为电源指示灯，直连 GND，不可控 */
#define LED_RED_GPIO_PORT   GPIOB
#define LED_BLUE_GPIO_PORT  GPIOB
#define LED_RED_PIN     GPIO_PIN_0
#define LED_BLUE_PIN    GPIO_PIN_1
#define LED_ALL_PINS    (LED_RED_PIN | LED_BLUE_PIN)
#define LED_ALL_GPIO_PORT   LED_RED_GPIO_PORT
#define LED_GPIO_CLK_ENABLE()   __DAL_RCM_GPIOB_CLK_ENABLE()

/**
 * @brief 本板 LED 编号
 *
 * 与 s_led[] 下标一一对应；LED_COUNT 仅用于边界检查
 */
typedef enum led_id_e
{
    LED_RED = 0,   /* 红灯 D2，PB0 */
    LED_BLUE,      /* 蓝灯 D3，PB1 */
    LED_COUNT      /* LED 数量，仅用于边界检查 */
} led_id_e;

void led_init(void);                       /* 配置并绑定本板 LED，全部熄灭 */
void led_on(led_id_e id);                  /* 点亮指定 LED */
void led_off(led_id_e id);                 /* 熄灭指定 LED */
void led_toggle(led_id_e id);              /* 翻转指定 LED */
void led_all_off(void);                    /* 全部熄灭 */
void led_alternate_set(uint8_t red_on);    /* 红亮蓝灭 / 红灭蓝亮 */

extern const system_module_t g_led_module; /* 模块描述符，供 system_init 注册 */

#ifdef __cplusplus
}
#endif

#endif /* LED_H */
/* =========== ai-ds add end =========== */
