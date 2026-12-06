/* =========== ai-ds add begin =========== */
/**
 * @file    blink.h
 * @brief   通用闪烁引擎（纯逻辑，不依赖硬件）
 *
 * 周期性地把状态在 0/1 之间翻转，通过 write 回调交给调用者
 * 不 include 任何芯片头文件，可在 PC 上单测
 */

#ifndef COMPONENT_BLINK_H
#define COMPONENT_BLINK_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/**
 * @brief 闪烁状态机对象
 *
 * 保存半周期、上次翻转时间、当前输出状态和写回调
 */
typedef struct blink_s
{
    uint32_t half_ms;               /* 半周期：亮/灭各持续多久 */
    uint32_t last_ms;               /* 上次翻转的时间戳 */
    uint8_t  state;                 /* 当前输出状态 */
    void   (*write)(uint8_t on);    /* 输出回调，不能为 0 */
} blink_t;

void blink_init(blink_t *blink, uint32_t half_ms, void (*write)(uint8_t on));
void blink_tick(blink_t *blink, uint32_t now_ms);

#ifdef __cplusplus
}
#endif

#endif /* COMPONENT_BLINK_H */
/* =========== ai-ds add end =========== */
