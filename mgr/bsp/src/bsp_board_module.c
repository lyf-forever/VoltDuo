/* =========== ai-ds add begin =========== */
/**
 * @file    bsp_board_module.c
 * @brief   BSP 板级模块描述符实现
 */

#include <stddef.h>

#include "module.h"
#include "apm32f4xx_device_cfg.h"
#include "bsp_board_module.h"

/**
 * @brief  板级初始化：时钟、GPIO、USART1、CAN1、NVIC
 * @return 0 = 成功
 * @note   失败时 DAL 内部已调用 Error_Handler
 */
static int8_t bsp_board_module_init(void)
{
    DAL_DeviceConfig();
    return 0;
}

const system_module_t g_bsp_board_module =
{
    "bsp_board",
    SYSTEM_MODULE_LEVEL_BOARD,
    0U,
    bsp_board_module_init,
    NULL
};
/* =========== ai-ds add end =========== */
