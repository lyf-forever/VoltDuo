/* =========== ai-ds add begin =========== */
/**
 * @file    board_modules.c
 * @brief   VoltDuo 本板模块注册
 *
 * 新增板载器件时只改这里：注册对应模块描述符，初始化顺序交给 module 的
 * level/order，不在这里写死调用顺序
 */

#include "board_modules.h"
#include "module.h"
#include "led.h"

/**
 * @brief  注册本板全部设备模块
 * @return 0 = 成功，-1 = 注册失败
 */
int8_t board_modules_register(void)
{
    if (0 != system_module_register(&g_led_module))
    {
        return -1;
    }

    return 0;
}
/* =========== ai-ds add end =========== */
