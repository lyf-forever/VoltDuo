/**
 * @file        apm32f4xx_gpio_cfg.c
 *
 * @brief       This file provides configuration support for GPIO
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
#include "apm32f4xx_gpio_cfg.h"

/* Private includes *******************************************************/

/* Private macro **********************************************************/

/* Private typedef ********************************************************/

/* Private variables ******************************************************/

/* Private function prototypes ********************************************/

/* External variables *****************************************************/

/* External functions *****************************************************/

/* =========== ai-ds modify begin =========== */
/**
 * @brief   本板 GPIO 初始化
 *
 * @note    配置本板 LED 引脚（PB0 红 / PB1 蓝），上电默认熄灭
 */
void DAL_GPIO_Config(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0U};

    __DAL_RCM_GPIOB_CLK_ENABLE();

    GPIO_InitStruct.Pin   = LED_ALL_PINS;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    /* 红蓝 LED 同在 GPIOB，端口用红色灯的宏即可 */
    DAL_GPIO_Init(LED_RED_GPIO_PORT, &GPIO_InitStruct);

    DAL_GPIO_WritePin(LED_RED_GPIO_PORT, LED_ALL_PINS, GPIO_PIN_SET);   // 高电平 = 熄灭
}
/* =========== ai-ds modify end =========== */
