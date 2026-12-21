/*
 * bsp_system.c
 *
 *  Created on: 2026年5月5日
 *      Author: rabbitc
 */

#include "bsp_system.h"

/**
 * @brief 板级初始化。
 * @return 无返回值
 */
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
