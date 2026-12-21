/*
 * LED.h
 *
 *  Created on: 2026年5月1日
 *      Author: rabbitc
 */

#ifndef HARDWARE_BSP_LED_H_
#define HARDWARE_BSP_LED_H_

#include "bsp_periph.h"

#include "../../Library/inc/ch32v30x.h"

#define LED1_PORT GPIOA
#define LED1_PIN GPIO_Pin_2
#define LED2_PORT GPIOA
#define LED2_PIN GPIO_Pin_3

/**
 * @brief LED初始化。
 * @return 无返回值
 */
void LED_Init(void);

#define LED1_ON() BSP_GPIO_WritePin(LED1_PORT, LED1_PIN, 0)
#define LED1_OFF() BSP_GPIO_WritePin(LED1_PORT, LED1_PIN, 1)
#define LED1_TOGGLE() BSP_GPIO_TogglePin(LED1_PORT, LED1_PIN)

#define LED2_ON() BSP_GPIO_WritePin(LED2_PORT, LED2_PIN, 0)
#define LED2_OFF() BSP_GPIO_WritePin(LED2_PORT, LED2_PIN, 1)
#define LED2_TOGGLE() BSP_GPIO_TogglePin(LED2_PORT, LED2_PIN)

#endif /* HARDWARE_BSP_LED_H_ */
