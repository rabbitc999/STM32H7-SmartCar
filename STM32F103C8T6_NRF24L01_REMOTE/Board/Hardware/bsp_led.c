#include "stm32f1xx_hal.h"

/**
  * @brief  LED 初始化函数
  * @note   初始化 PA1 和 PA2 为推挽输出模式
  */
void LED_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    
    /* 1. 使能 GPIOA 时钟 */
    __HAL_RCC_GPIOA_CLK_ENABLE();
    
    /* 2. 配置 PA1 和 PA2 为推挽输出 */
    GPIO_InitStruct.Pin = GPIO_PIN_1 | GPIO_PIN_2;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;      // 推挽输出模式
    GPIO_InitStruct.Pull = GPIO_NOPULL;              // 无上拉下拉
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;    // 高速
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    
    /* 3. 初始化 LED 为高电平（熄灭） */
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1 | GPIO_PIN_2, GPIO_PIN_SET);
}

/**
 * @brief LED1开启
 */
void LED1_ON(void)
{
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_RESET);
}

/**
 * @brief LED1关闭
 */
void LED1_OFF(void)
{
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_SET);
}

/**
 * @brief LED1翻转
 */
void LED1_Turn(void)
{
	HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_1);
}

/**
 * @brief LED2开启
 */
void LED2_ON(void)
{
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_RESET);
}

/**
 * @brief LED2关闭
 */
void LED2_OFF(void)
{
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_SET);
}

/**
 * @brief LED2翻转
 */
void LED2_Turn(void)
{
	HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_2);
}
