/*
 * bsp_system.h
 *
 *  Created on: 2026年5月5日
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

/**
 * @brief 板级初始化。
 * @return 无返回值
 */
void Board_Init(void);

/**
 * @brief NMI处理函数。
 * @return 无返回值
 */
void NMI_Handler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
/**
 * @brief HardFault处理函数。
 * @return 无返回值
 */
void HardFault_Handler(void) __attribute__((section(".highcode"))) __attribute__((interrupt("WCH-Interrupt-fast")));

/**
 * @brief USART1IRQHandler。
 * @return 无返回值
 */
void USART1_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief USART2IRQHandler。
 * @return 无返回值
 */
void USART2_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief USART3IRQHandler。
 * @return 无返回值
 */
void USART3_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief UART4IRQHandler。
 * @return 无返回值
 */
void UART4_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief UART5IRQHandler。
 * @return 无返回值
 */
void UART5_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief UART6IRQHandler。
 * @return 无返回值
 */
void UART6_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief UART7IRQHandler。
 * @return 无返回值
 */
void UART7_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief UART8IRQHandler。
 * @return 无返回值
 */
void UART8_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief DVPIRQHandler。
 * @return 无返回值
 */
void DVP_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief TIM1BRKIRQHandler。
 * @return 无返回值
 */
void TIM1_BRK_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief TIM1UPIRQHandler。
 * @return 无返回值
 */
void TIM1_UP_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief TIM1TRGCOMIRQHandler。
 * @return 无返回值
 */
void TIM1_TRG_COM_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief TIM1CCIRQHandler。
 * @return 无返回值
 */
void TIM1_CC_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief TIM2IRQHandler。
 * @return 无返回值
 */
void TIM2_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief TIM3IRQHandler。
 * @return 无返回值
 */
void TIM3_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief TIM4IRQHandler。
 * @return 无返回值
 */
void TIM4_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief TIM5IRQHandler。
 * @return 无返回值
 */
void TIM5_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief TIM6IRQHandler。
 * @return 无返回值
 */
void TIM6_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief TIM7IRQHandler。
 * @return 无返回值
 */
void TIM7_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief TIM8BRKIRQHandler。
 * @return 无返回值
 */
void TIM8_BRK_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief TIM8UPIRQHandler。
 * @return 无返回值
 */
void TIM8_UP_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief TIM8TRGCOMIRQHandler。
 * @return 无返回值
 */
void TIM8_TRG_COM_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief TIM8CCIRQHandler。
 * @return 无返回值
 */
void TIM8_CC_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief TIM9BRKIRQHandler。
 * @return 无返回值
 */
void TIM9_BRK_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief TIM9UPIRQHandler。
 * @return 无返回值
 */
void TIM9_UP_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief TIM9TRGCOMIRQHandler。
 * @return 无返回值
 */
void TIM9_TRG_COM_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief TIM9CCIRQHandler。
 * @return 无返回值
 */
void TIM9_CC_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief TIM10BRKIRQHandler。
 * @return 无返回值
 */
void TIM10_BRK_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief TIM10UPIRQHandler。
 * @return 无返回值
 */
void TIM10_UP_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief TIM10TRGCOMIRQHandler。
 * @return 无返回值
 */
void TIM10_TRG_COM_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief TIM10CCIRQHandler。
 * @return 无返回值
 */
void TIM10_CC_IRQHandler(void) __attribute__((interrupt()));

/**
 * @brief EXTI0IRQHandler。
 * @return 无返回值
 */
void EXTI0_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief EXTI1IRQHandler。
 * @return 无返回值
 */
void EXTI1_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief EXTI2IRQHandler。
 * @return 无返回值
 */
void EXTI2_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief EXTI3IRQHandler。
 * @return 无返回值
 */
void EXTI3_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief EXTI4IRQHandler。
 * @return 无返回值
 */
void EXTI4_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief EXTI95IRQHandler。
 * @return 无返回值
 */
void EXTI9_5_IRQHandler(void) __attribute__((interrupt()));
/**
 * @brief EXTI1510IRQHandler。
 * @return 无返回值
 */
void EXTI15_10_IRQHandler(void) __attribute__((interrupt()));

#endif /* BOARD_SYSTEM_BSP_SYSTEM_H_ */
