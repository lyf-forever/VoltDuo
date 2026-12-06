/* =========== ai-ds modify begin =========== */
/**
 * @file    main.c
 * @brief   VoltDuo 管理核应用入口 —— 最小验证：串口心跳 + LED 交替
 *
 * 依赖方向：app → service/log、device/voltduo_board、component/blink → bsp → platform
 */

#include "main.h"
#include "apm32f4xx_device_cfg.h"
#include "system.h"
#include "led.h"
#include "blink.h"
#include "log.h"

#define HEARTBEAT_STR   "lyf\r\n"
#define HEARTBEAT_MS    500U        /* 心跳与 LED 半周期 */
#define LOOP_DELAY      20000U      /* 约 0.5~0.7 ms @168MHz，粗略节拍 */

static void DelayLoop(volatile uint32_t count);
static void App_LedWrite(uint8_t on);

static blink_t s_blink;   /* 心跳闪烁状态机 */

int main(void)
{
    static const char banner[] =   /* 启动横幅，const 数据留在 Flash */
        "\r\n"
        "================================\r\n"
        " VoltDuo mgr minimal template\r\n"
        " HSE = 25 MHz, SYSCLK = 168 MHz\r\n"
        " UART1 = PA9/PA10 @115200\r\n"
        " LED   = PB0(red) / PB1(blue), active-low\r\n"
        "================================\r\n";
    uint32_t last_beat;   /* 上次心跳输出的时间戳 */

    /* 注册并初始化所有模块：bsp_board（BOARD）→ led（DEVICE） */
    if (0 != system_init())
    {
        Error_Handler();
    }

    /* 闪烁策略交给 component/blink，输出绑定到本板 LED */
    blink_init(&s_blink, HEARTBEAT_MS, App_LedWrite);

    LOG_Print("%s", banner);
    last_beat = DAL_GetTick();

    for (;;)
    {
        uint32_t now = DAL_GetTick();   /* 当前毫秒时间戳 */

        blink_tick(&s_blink, now);

        if ((uint32_t)(now - last_beat) >= HEARTBEAT_MS)
        {
            last_beat = now;
            LOG_Print("%s", HEARTBEAT_STR);
        }

        DelayLoop(LOOP_DELAY);
    }
}

static void DelayLoop(volatile uint32_t count)
{
    while (count--)
    {
        __NOP();
    }
}

/**
 * @brief  闪烁输出：on=1 红亮蓝灭，on=0 红灭蓝亮
 */
static void App_LedWrite(uint8_t on)
{
    led_alternate_set(on);
}
/* =========== ai-ds modify end =========== */
