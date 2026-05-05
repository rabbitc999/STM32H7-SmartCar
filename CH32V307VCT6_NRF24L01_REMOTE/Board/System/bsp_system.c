/*
 * bsp_system.c
 *
 *  Created on: 2026Äê5ÔÂ5ÈÕ
 *      Author: rabbitc
 */

#include "bsp_system.h"

void Board_Init(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    SystemCoreClockUpdate();
    Delay_Init();
    USART_Printf_Init(115200);
    LED_Init();
    Timer_Init();
    OLED_Init();
    Battery_Init();
    Key_Init();
    Beep_Init();
    ICM42688_Init();
    NRF24L01_Init();
}
