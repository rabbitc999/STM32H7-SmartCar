/*
 * bsp_system.h
 *
 *  Created on: 2026Äê5ÔÂ5ÈÕ
 *      Author: rabbitc
 */

#ifndef BOARD_SYSTEM_BSP_SYSTEM_H_
#define BOARD_SYSTEM_BSP_SYSTEM_H_

#include "bsp_battery.h"
#include "bsp_beep.h"
#include "bsp_icm42688.h"
#include "bsp_key.h"
#include "bsp_led.h"
#include "bsp_nrf24l01.h"
#include "bsp_oled.h"
#include "bsp_timer.h"
#include "bsp_debug.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

void Board_Init(void);

void NMI_Handler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
void HardFault_Handler(void) __attribute__((section(".highcode"))) __attribute__((interrupt("WCH-Interrupt-fast")));

void USART1_IRQHandler(void) __attribute__((interrupt()));
void USART2_IRQHandler(void) __attribute__((interrupt()));
void USART3_IRQHandler(void) __attribute__((interrupt()));
void UART4_IRQHandler(void) __attribute__((interrupt()));
void UART5_IRQHandler(void) __attribute__((interrupt()));
void UART6_IRQHandler(void) __attribute__((interrupt()));
void UART7_IRQHandler(void) __attribute__((interrupt()));
void UART8_IRQHandler(void) __attribute__((interrupt()));
void DVP_IRQHandler(void) __attribute__((interrupt()));
void TIM1_BRK_IRQHandler(void) __attribute__((interrupt()));
void TIM1_UP_IRQHandler(void) __attribute__((interrupt()));
void TIM1_TRG_COM_IRQHandler(void) __attribute__((interrupt()));
void TIM1_CC_IRQHandler(void) __attribute__((interrupt()));
void TIM2_IRQHandler(void) __attribute__((interrupt()));
void TIM3_IRQHandler(void) __attribute__((interrupt()));
void TIM4_IRQHandler(void) __attribute__((interrupt()));
void TIM5_IRQHandler(void) __attribute__((interrupt()));
void TIM6_IRQHandler(void) __attribute__((interrupt()));
void TIM7_IRQHandler(void) __attribute__((interrupt()));
void TIM8_BRK_IRQHandler(void) __attribute__((interrupt()));
void TIM8_UP_IRQHandler(void) __attribute__((interrupt()));
void TIM8_TRG_COM_IRQHandler(void) __attribute__((interrupt()));
void TIM8_CC_IRQHandler(void) __attribute__((interrupt()));
void TIM9_BRK_IRQHandler(void) __attribute__((interrupt()));
void TIM9_UP_IRQHandler(void) __attribute__((interrupt()));
void TIM9_TRG_COM_IRQHandler(void) __attribute__((interrupt()));
void TIM9_CC_IRQHandler(void) __attribute__((interrupt()));
void TIM10_BRK_IRQHandler(void) __attribute__((interrupt()));
void TIM10_UP_IRQHandler(void) __attribute__((interrupt()));
void TIM10_TRG_COM_IRQHandler(void) __attribute__((interrupt()));
void TIM10_CC_IRQHandler(void) __attribute__((interrupt()));

void EXTI0_IRQHandler(void) __attribute__((interrupt()));
void EXTI1_IRQHandler(void) __attribute__((interrupt()));
void EXTI2_IRQHandler(void) __attribute__((interrupt()));
void EXTI3_IRQHandler(void) __attribute__((interrupt()));
void EXTI4_IRQHandler(void) __attribute__((interrupt()));
void EXTI9_5_IRQHandler(void) __attribute__((interrupt()));
void EXTI15_10_IRQHandler(void) __attribute__((interrupt()));

#endif /* BOARD_SYSTEM_BSP_SYSTEM_H_ */
