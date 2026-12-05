/* =========== ai-ds add begin =========== */
/**
 * @file    blink.c
 * @brief   通用闪烁引擎实现
 */

#include "blink.h"

void blink_init(blink_t *blink, uint32_t half_ms, void (*write)(uint8_t on))
{
    if (blink == 0)
    {
        return;
    }

    blink->half_ms = (half_ms == 0U) ? 1U : half_ms;
    blink->last_ms = 0U;
    blink->state   = 0U;
    blink->write   = write;

    if (blink->write != 0)
    {
        blink->write(0U);
    }
}

void blink_tick(blink_t *blink, uint32_t now_ms)
{
    if ((blink == 0) || (blink->write == 0))
    {
        return;
    }

    /* 无符号减法，时间戳回绕也安全 */
    if ((uint32_t)(now_ms - blink->last_ms) >= blink->half_ms)
    {
        blink->last_ms = now_ms;
        blink->state   = (uint8_t)!blink->state;
        blink->write(blink->state);
    }
}
/* =========== ai-ds add end =========== */
