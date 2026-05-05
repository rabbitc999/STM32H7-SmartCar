/*
 * LED.c
 *
 *  Created on: 2026Äê5ÔÂ1ÈÕ
 *      Author: rabbitc
 */

#include "bsp_led.h"

void LED_Init(void)
{
    BSP_GPIO_Init(GPIOA, GPIO_Pin_2, OUT_PP);
    BSP_GPIO_Init(GPIOA, GPIO_Pin_3, OUT_PP);
}

void LED1_Toggle(void)
{
    GPIOA->OUTDR ^= GPIO_Pin_2;
}

void LED2_Toggle(void)
{
    GPIOA->OUTDR ^= GPIO_Pin_3;
}
