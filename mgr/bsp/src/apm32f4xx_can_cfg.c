/**
 * @file        apm32f4xx_can_cfg.c
 *
 * @brief       This file provides configuration support for CAN
 *
 * @version     V1.0.0
 *
 * @date        2023-07-31
 *
 * @attention
 *
 *  Copyright (C) 2023 Geehy Semiconductor
 *
 *  You may not use this file except in compliance with the
 *  GEEHY COPYRIGHT NOTICE (GEEHY SOFTWARE PACKAGE LICENSE).
 *
 *  The program is only for reference, which is distributed in the hope
 *  that it will be useful and instructional for customers to develop
 *  their software. Unless required by applicable law or agreed to in
 *  writing, the program is distributed on an "AS IS" BASIS, WITHOUT
 *  ANY WARRANTY OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the GEEHY SOFTWARE PACKAGE LICENSE for the governing permissions
 *  and limitations under the License.
 */

/* Includes ***************************************************************/
#include "apm32f4xx_can_cfg.h"

/* Private includes *******************************************************/

/* Private macro **********************************************************/

/* Private typedef ********************************************************/

/* Private variables ******************************************************/
CAN_HandleTypeDef hcan1;

/* Private function prototypes ********************************************/

/* External variables *****************************************************/

/* External functions *****************************************************/

/**
 * @brief  Initializes the CAN MSP
 *
 * @param  hcan pointer to a CAN_HandleTypeDef structure that contains
 *         the configuration information for the specified CAN
 *
 * @retval None
 */
void DAL_CAN_MspInit(CAN_HandleTypeDef *hcan)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* Enable peripheral clock */
    __DAL_RCM_CAN1_CLK_ENABLE();

    /* Enable peripheral GPIO clock */
    /* =========== ai-ds modify begin =========== */
    /* 官方 Mini 板 CAN1 用 PA11/PA12；本板为 PB9(TX)/PB8(RX)，故改 GPIOB */
    __DAL_RCM_GPIOB_CLK_ENABLE();

    /* CAN1 TX and RX pin configuration */
    GPIO_InitStruct.Pin         = GPIO_PIN_9 | GPIO_PIN_8;
    GPIO_InitStruct.Mode        = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull        = GPIO_PULLUP;
    GPIO_InitStruct.Speed       = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate   = GPIO_AF9_CAN1;
    DAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    /* =========== ai-ds modify end =========== */
}

/**
 * @brief  DeInitializes the CAN MSP
 *
 * @param  hcan pointer to a CAN_HandleTypeDef structure that contains
 *         the configuration information for the specified CAN
 *
 * @retval None
 */
void DAL_CAN_MspDeInit(CAN_HandleTypeDef *hcan)
{
    __DAL_RCM_CAN1_FORCE_RESET();
    __DAL_RCM_CAN1_RELEASE_RESET();

    /* CAN GPIO configuration */
    /* =========== ai-ds modify begin =========== */
    DAL_GPIO_DeInit(GPIOB, GPIO_PIN_9 | GPIO_PIN_8);   // 本板 CAN1 = PB9/PB8
    /* =========== ai-ds modify end =========== */
}

/**
 * @brief   CAN1 configuration
 *
 * @param   None
 *
 * @retval  None
 */
/* =========== ai-ds modify begin =========== */
/**
 * @brief   CAN1 板级配置（待实现）
 *
 * @note    引脚已在 DAL_CAN_MspInit 中配置为 PB9/PB8；
 *          工作模式、时序与滤波器待按本板填写。
 */
void DAL_CAN1_Config(void)
{
    /* TODO(用户): 配置 hcan1（模式 / 速率 / 滤波器） */
}
/* =========== ai-ds modify end =========== */
