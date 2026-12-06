/**
 * @file        apm32f4xx_gpio_cfg.h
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

/* Define to prevent recursive inclusion */
#ifndef APM32F4XX_GPIO_CFG_H
#define APM32F4XX_GPIO_CFG_H

#ifdef __cplusplus
  extern "C" {
#endif

/* Includes ***************************************************************/
#include "apm32f4xx_dal.h"

/* Exported macro *********************************************************/
/* =========== ai-ds add begin =========== */
/* 本板 LED 接线：VCC_3V3 → LED → 330/270Ω → MCU，低电平点亮
 *   D2 红 = PB0；D3 蓝 = PB1；D4 绿为电源指示灯，直连 GND，不可控 */
#define LED_RED_GPIO_PORT   GPIOB
#define LED_BLUE_GPIO_PORT  GPIOB
#define LED_RED_PIN     GPIO_PIN_0
#define LED_BLUE_PIN    GPIO_PIN_1
#define LED_ALL_PINS    (LED_RED_PIN | LED_BLUE_PIN)
/* =========== ai-ds add end =========== */

/* Exported typedef *******************************************************/

/* Exported function prototypes *******************************************/
void DAL_GPIO_Config(void);

#ifdef __cplusplus
}
#endif

#endif /* APM32F4XX_GPIO_CFG_H */
