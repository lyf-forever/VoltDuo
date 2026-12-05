/* =========== ai-ds add begin =========== */
/**
 * @file    board_led.c
 * @brief   VoltDuo 本板 LED 绑定
 *
 * 只负责"哪块板的哪个灯接在哪个引脚"，亮灭逻辑在 device/generic/gen_led
 */

#include "board_led.h"
#include "gen_led.h"
#include "apm32f4xx_gpio_cfg.h"

static gen_led_t s_led[BOARD_LED_COUNT];

static gen_led_t *board_led_get(board_led_id_t id)
{
    if ((unsigned)id >= (unsigned)BOARD_LED_COUNT)
    {
        return 0;
    }
    return &s_led[id];
}

void board_led_init(void)
{
    /* 引脚时钟与推挽输出模式已由 bsp 的 DAL_GPIO_Config() 配置 */
    gen_led_bind(&s_led[BOARD_LED_RED],  BOARD_LED_GPIO_PORT, BOARD_LED_RED_PIN,  1U);
    gen_led_bind(&s_led[BOARD_LED_BLUE], BOARD_LED_GPIO_PORT, BOARD_LED_BLUE_PIN, 1U);
    board_led_all_off();
}

void board_gen_led_on(board_led_id_t id)
{
    gen_led_on(board_led_get(id));
}

void board_gen_led_off(board_led_id_t id)
{
    gen_led_off(board_led_get(id));
}

void board_gen_led_toggle(board_led_id_t id)
{
    gen_led_toggle(board_led_get(id));
}

void board_led_all_off(void)
{
    uint32_t i;

    for (i = 0U; i < (uint32_t)BOARD_LED_COUNT; i++)
    {
        gen_led_off(&s_led[i]);
    }
}

void board_gen_led_set_alternate(uint8_t red_on)
{
    gen_led_write(&s_led[BOARD_LED_RED], red_on);
    gen_led_write(&s_led[BOARD_LED_BLUE], (uint8_t)!red_on);
}
/* =========== ai-ds add end =========== */
