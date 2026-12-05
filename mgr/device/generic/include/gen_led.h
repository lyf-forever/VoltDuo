/* =========== ai-ds add begin =========== */
/**
 * @file    gen_led.h
 * @brief   通用单路 LED 驱动（参数化端口 / 引脚 / 极性）
 *
 * 不绑定具体板子：调用者通过 gen_led_bind() 传入端口、引脚和极性。
 * 引脚的时钟与模式必须由 bsp 层预先配置为推挽输出。
 */

#ifndef GEN_LED_H
#define GEN_LED_H

#ifdef __cplusplus
extern "C" {
#endif

#include "apm32f4xx_dal.h"

/**
 * @brief LED 对象：保存"接在哪、什么极性"。
 *
 * @note 由 gen_led_bind() 填充；本结构体不持有 GPIO 时钟或模式配置。
 */
typedef struct gen_led_s
{
    GPIO_TypeDef *port;         /* GPIO 端口，如 GPIOB */
    uint16_t      pin;          /* GPIO 引脚掩码，如 GPIO_PIN_0 */
    uint8_t       active_low;   /* 极性：1 = 低电平点亮，0 = 高电平点亮 */
} gen_led_t;

/**
 * @brief  绑定 LED：记录端口、引脚与极性。
 * @param  led        [out] LED 对象指针，不能为 NULL。
 * @param  port       [in]  GPIO 端口（如 GPIOB），不能为 NULL。
 * @param  pin        [in]  GPIO 引脚掩码（如 GPIO_PIN_0），不能为 0。
 * @param  active_low [in]  极性：1 = 低电平点亮，0 = 高电平点亮。
 * @return 无
 * @note   只记录参数，不配置 GPIO 时钟/模式；引脚必须已由 bsp 配为推挽输出。
 */
void gen_led_bind(gen_led_t *led, GPIO_TypeDef *port, uint16_t pin, uint8_t active_low);  /* LED 绑定 */

/**
 * @brief  按逻辑值写 LED，内部按 active_low 换算电平。
 * @param  led [in,out] LED 对象，须已绑定。
 * @param  on  [in]     1 = 点亮，0 = 熄灭。
 * @return 无
 * @note   led 为空、port 为空或 pin 为 0 时直接返回。
 */
void gen_led_write(gen_led_t *led, uint8_t on);    /* 写 LED */

/**
 * @brief  点亮 LED。
 * @param  led [in,out] LED 对象，须已绑定。
 * @return 无
 * @note   等价于 gen_led_write(led, 1)。
 */
void gen_led_on(gen_led_t *led);    /* LED 亮 */

/**
 * @brief  熄灭 LED。
 * @param  led [in,out] LED 对象，须已绑定。
 * @return 无
 * @note   等价于 gen_led_write(led, 0)。
 */
void gen_led_off(gen_led_t *led);   /* LED 灭 */

/**
 * @brief  翻转 LED 当前亮灭状态。
 * @param  led [in,out] LED 对象，须已绑定。
 * @return 无
 * @note   直接翻转 ODR，不读取逻辑状态；led/port/pin 非法时直接返回。
 */
void gen_led_toggle(gen_led_t *led);   /* LED 切换亮灭 */

#ifdef __cplusplus
}
#endif

#endif /* GEN_LED_H */
/* =========== ai-ds add end =========== */
