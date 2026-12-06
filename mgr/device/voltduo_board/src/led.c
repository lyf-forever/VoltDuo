/* =========== ai-ds add begin =========== */
/**
 * @file    led.c
 * @brief   VoltDuo 本板 LED 绑定
 *
 * 只负责"哪块板的哪个灯接在哪个引脚"，亮灭逻辑在 device/generic/gen_led
 */

#include "led.h"
#include "gen_led.h"
#include "apm32f4xx_gpio_cfg.h"
#include <stddef.h>

static gen_led_t s_led[LED_COUNT];

/**
 * @brief  按 ID 取 LED 对象
 * @param  id [in] LED 编号
 * @return LED 对象指针；ID 越界返回 0
 */
static gen_led_t *led_periphParam_get(led_id_t id)
{
    if ((unsigned)id >= (unsigned)LED_COUNT)
    {
        return 0;
    }
    return &s_led[id];
}

/**
 * @brief  绑定本板 LED（PB0 红 / PB1 蓝，低电平点亮）并全部熄灭
 * @return 无
 * @note   引脚时钟与模式必须已由 bsp 的 DAL_GPIO_Config() 配置
 */
void led_init(void)
{
    gen_led_bind(&s_led[LED_RED],  LED_RED_GPIO_PORT,  LED_RED_PIN,  1U);
    gen_led_bind(&s_led[LED_BLUE], LED_BLUE_GPIO_PORT, LED_BLUE_PIN, 1U);
    led_offAll();
}

/**
 * @brief  点亮指定 LED
 * @param  id [in] LED 编号
 * @return 无
 * @note   ID 越界时无操作
 */
void led_on(led_id_t id)
{
    gen_led_on(led_periphParam_get(id));
}

/**
 * @brief  熄灭指定 LED
 * @param  id [in] LED 编号
 * @return 无
 * @note   ID 越界时无操作
 */
void led_off(led_id_t id)
{
    gen_led_off(led_periphParam_get(id));
}

/**
 * @brief  翻转指定 LED
 * @param  id [in] LED 编号
 * @return 无
 * @note   ID 越界时无操作
 */
void led_toggle(led_id_t id)
{
    gen_led_toggle(led_periphParam_get(id));
}

/**
 * @brief  全部 LED 熄灭
 * @return 无
 */
void led_offAll(void)
{
    uint32_t i;

    for (i = 0U; i < (uint32_t)LED_COUNT; i++)
    {
        gen_led_off(&s_led[i]);
    }
}

/**
 * @brief  红蓝交替：一个亮、另一个灭
 * @param  red_on [in] 1 = 红亮蓝灭，0 = 红灭蓝亮
 * @return 无
 */
void led_set_alternate(uint8_t red_on)
{
    gen_led_write(&s_led[LED_RED], red_on);
    gen_led_write(&s_led[LED_BLUE], (uint8_t)!red_on);
}

/**
 * @brief  模块初始化回调：绑定本板 LED
 * @return 0 = 成功
 */
static int led_module_init(void)
{
    led_init();
    return 0;
}

const system_module_t g_led_module =
{
    "led",
    SYSTEM_MODULE_LEVEL_DEVICE,
    0U,
    led_module_init,
    NULL
};
/* =========== ai-ds add end =========== */
