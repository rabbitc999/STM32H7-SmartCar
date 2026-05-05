/*
 * Timer.c
 *
 *  Created on: 2026年5月1日
 *      Author: rabbitc
 */

#include "bsp_periph.h"
#include <bsp_timer.h>

/**
 * @brief 初始化定时器
 */
void Timer_Init(void)
{
    TIM_TimeBaseInitTypeDef TimHandle = { 0 };\

    /* 使能TIM时钟 */
    BSP_TIM_ClkEnable(TIM6);

    /* 定时器中断更新周期 = TIMxCLK / usPrescaler + 1）/usPeriod + 1） */
    TimHandle.TIM_ClockDivision = TIM_CKD_DIV1;
    TimHandle.TIM_Prescaler = 96 - 1;
    TimHandle.TIM_Period = 1000 - 1;
    TimHandle.TIM_ClockDivision = 0;
    TimHandle.TIM_CounterMode = TIM_CounterMode_Up;
    TimHandle.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit(TIM6, &TimHandle);

    TIM_ITConfig(TIM6, TIM_IT_Update, ENABLE); // 配置定时器与中断线联系创建

    /* 配置TIM定时更新中断 (Update) */
    BSP_NVIC_Init(TIM6_IRQn, 6, 0);

    TIM_Cmd(TIM6, ENABLE);
}
