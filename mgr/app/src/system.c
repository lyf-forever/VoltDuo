/* =========== ai-ds add begin =========== */
/**
 * @file    system.c
 * @brief   系统模块注册与初始化入口实现
 *
 * 这里是整个工程的"组合根"：只在这里决定注入哪些模块，
 * 模块自身不感知彼此，顺序交给 component/module 的 level/order
 */

#include "system.h"
#include "module.h"
#include "bsp_board_module.h"
#include "led.h"

/**
 * @brief  注册全部模块并按序初始化
 * @return 0 = 成功，-1 = 注册或初始化失败（失败的初始化已回滚）
 * @note   必须在 RTOS / 业务启动之前调用
 */
int system_init(void)
{
#if CONFIG_MODULE_BSP_BOARD
    if (0 != system_module_register(&g_bsp_board_module))
    {
        return -1;
    }
#endif

#if CONFIG_MODULE_BOARD_LED
    if (0 != system_module_register(&g_led_module))
    {
        return -1;
    }
#endif

    if (0 != system_module_init_all())
    {
        return -1;
    }

    return 0;
}

/**
 * @brief  逆序反初始化全部模块
 * @return 无
 * @note   主要用于测试或受控停机；正常复位不走这里
 */
void system_deinit(void)
{
    system_module_deinit_all();
}
/* =========== ai-ds add end =========== */
