/* =========== ai-ds add begin =========== */
/**
 * @file    board_led.h
 * @brief   VoltDuo 本板 LED 绑定（D2 红 = PB0，D3 蓝 = PB1）
 */

#ifndef BOARD_LED_H
#define BOARD_LED_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

typedef enum board_led_id_e
{
    BOARD_LED_RED = 0,
    BOARD_LED_BLUE,
    BOARD_LED_COUNT
} board_led_id_t;

void board_led_init(void);
void board_gen_led_on(board_led_id_t id);
void board_gen_led_off(board_led_id_t id);
void board_gen_led_toggle(board_led_id_t id);
void board_led_all_off(void);
void board_gen_led_set_alternate(uint8_t red_on);   /* 红亮蓝灭 / 红灭蓝亮 */

#ifdef __cplusplus
}
#endif

#endif /* BOARD_LED_H */
/* =========== ai-ds add end =========== */
