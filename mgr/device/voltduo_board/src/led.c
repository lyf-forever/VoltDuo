/* =========== ai-ds add begin =========== */
/**
 * @file    led.c
 * @brief   VoltDuo 本板 LED 绑定
 *
 * 只负责"哪块板的哪个灯接在哪个引脚"，亮灭逻辑在 device/generic/gen_led
 */

#include "led.h"
#include "gen_led.h"
#include <stddef.h>

static gen_led_t s_led[LED_COUNT];   /* 本板 LED 对象表，按 led_id_e 索引 */

/**
 * @brief  按 ID 取 LED 对象
 * @param  id [in] LED 编号
 * @return LED 对象指针；ID 越界返回 0
 */
static gen_led_t *led_periphParam_get(led_id_e id)
{
    if ((unsigned)id >= (unsigned)LED_COUNT)
    {
        return 0;
    }
    return &s_led[id];
}

/**
 * @brief  配置本板 LED 引脚
 * @return 无
 * @note   低电平点亮，因此配置完成后先输出高电平熄灭
 */
static void led_gpio_init(void)
{
    GPIO_InitTypeDef gpio_init = {0};   /* LED 引脚初始化参数 */

    LED_GPIO_CLK_ENABLE();

    gpio_init.Pin   = LED_ALL_PINS;
    gpio_init.Mode  = GPIO_MODE_OUTPUT_PP;
    gpio_init.Pull  = GPIO_NOPULL;
    gpio_init.Speed = GPIO_SPEED_FREQ_LOW;
    DAL_GPIO_Init(LED_ALL_GPIO_PORT, &gpio_init);

    DAL_GPIO_WritePin(LED_ALL_GPIO_PORT, LED_ALL_PINS, GPIO_PIN_SET);
}

/**
 * @brief  配置并绑定本板 LED（PB0 红 / PB1 蓝，低电平点亮），全部熄灭
 * @return 无
 */
void led_init(void)
{
    led_gpio_init();
    gen_led_bind(&s_led[LED_RED],  LED_RED_GPIO_PORT,  LED_RED_PIN,  1U);
    gen_led_bind(&s_led[LED_BLUE], LED_BLUE_GPIO_PORT, LED_BLUE_PIN, 1U);
    led_all_off();
}

/**
 * @brief  点亮指定 LED
 * @param  id [in] LED 编号
 * @return 无
 * @note   ID 越界时无操作
 */
void led_on(led_id_e id)
{
    gen_led_on(led_periphParam_get(id));
}

/**
 * @brief  熄灭指定 LED
 * @param  id [in] LED 编号
 * @return 无
 * @note   ID 越界时无操作
 */
void led_off(led_id_e id)
{
    gen_led_off(led_periphParam_get(id));
}

/**
 * @brief  翻转指定 LED
 * @param  id [in] LED 编号
 * @return 无
 * @note   ID 越界时无操作
 */
void led_toggle(led_id_e id)
{
    gen_led_toggle(led_periphParam_get(id));
}

/**
 * @brief  全部 LED 熄灭
 * @return 无
 */
void led_all_off(void)
{
    uint32_t i;   /* LED 遍历下标 */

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
void led_alternate_set(uint8_t red_on)
{
    gen_led_write(&s_led[LED_RED], red_on);
    gen_led_write(&s_led[LED_BLUE], (uint8_t)!red_on);
}

/**
 * @brief  模块初始化回调：绑定本板 LED
 * @return 0 = 成功
 */
static int8_t led_module_init(void)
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
