/*
 * LED.c
 *
 *  Created on: 2026年5月1日
 *      Author: rabbitc
 */

#include "bsp_led.h"

/**
 * @brief LED初始化。
 * @return 无返回值
 */
void LED_Init(void)
{
    /* 板载两颗 LED 接在 PA2/PA3，推挽输出可直接驱动，无需外部上拉 */
    BSP_GPIO_Init(GPIOA, GPIO_Pin_2, OUT_PP);
    BSP_GPIO_Init(GPIOA, GPIO_Pin_3, OUT_PP);
}

/**
 * @brief LED1Toggle。
 * @return 无返回值
 */
void LED1_Toggle(void)
{
    /* 异或输出数据寄存器实现翻转，避免读-改-写引入的电平抖动 */
    GPIOA->OUTDR ^= GPIO_Pin_2;
}

/**
 * @brief LED2Toggle。
 * @return 无返回值
 */
void LED2_Toggle(void)
{
    /* 同上：异或对应位翻转 LED2 状态 */
    GPIOA->OUTDR ^= GPIO_Pin_3;
}
