#include "bsp_led.h"
#include "bsp_periph.h"

#define LED1_GPIO_PORT    GPIOE
#define LED1_GPIO_PIN     GPIO_PIN_4

#define LED2_GPIO_PORT    GPIOI
#define LED2_GPIO_PIN     GPIO_PIN_9

/**
 * @brief 初始化LED相关的GPIO引脚
 */
void LED_Init(void)
{
    BSP_GPIO_Init(LED1_GPIO_PORT, LED1_GPIO_PIN, OUT_PP);
    BSP_GPIO_Init(LED2_GPIO_PORT, LED2_GPIO_PIN, OUT_PP);

    LED1_OFF();
    LED2_OFF();
}

void LED1_ON(void)
{
    BSP_GPIO_WritePin(LED1_GPIO_PORT, LED1_GPIO_PIN, 0);
}

void LED1_OFF(void)
{
    BSP_GPIO_WritePin(LED1_GPIO_PORT, LED1_GPIO_PIN, 1);
}

void LED1_Turn(void)
{
    BSP_GPIO_TogglePin(LED1_GPIO_PORT, LED1_GPIO_PIN);
}

void LED2_ON(void)
{
    BSP_GPIO_WritePin(LED2_GPIO_PORT, LED2_GPIO_PIN, 0);
}

void LED2_OFF(void)
{
    BSP_GPIO_WritePin(LED2_GPIO_PORT, LED2_GPIO_PIN, 1);
}

void LED2_Turn(void)
{
    BSP_GPIO_TogglePin(LED2_GPIO_PORT, LED2_GPIO_PIN);
}
