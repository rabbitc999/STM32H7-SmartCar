/*
 * Periph.c
 *
 *  Created on: 2026年5月1日
 *      Author: rabbitc
 */

#include "bsp_periph.h"

/**
 * @brief  使能指定 GPIO 端口的时钟
 * @param  port: GPIO 端口（如 GPIOA）
 * @retval 无
 * @note   仅内部调用，自动匹配端口对应的时钟使能函数
 */
void BSP_GPIO_ClkEnable(GPIO_TypeDef *port)
{
    /* 参数有效性校验 */
    if (port == NULL)
    {
        return;
    }

    if (port == GPIOA)
    {
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    }
    else if (port == GPIOB)
    {
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    }
    else if (port == GPIOC)
    {
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
    }
    else if (port == GPIOD)
    {
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD, ENABLE);
    }
    else if (port == GPIOE)
    {
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE, ENABLE);
    }
}

/**
 * @brief  使能指定定时器的外设时钟
 * @param  timInstance: 定时器实例指针（如TIM1、TIM8等）
 * @retval 无
 * @note   1. 自动匹配定时器对应的RCC时钟使能函数；
 *         2. 支持STM32H7系列常用定时器（TIM1~TIM17，STM32H7没有TIM9，TIM10，TIM11定时器）；
 *         3. 重复调用无副作用（RCC时钟使能可多次执行）
 */
void BSP_TIM_ClkEnable(TIM_TypeDef *timInstance)
{
    /* 参数有效性校验 */
    if (timInstance == NULL)
    {
        return;
    }

    if (timInstance == TIM1)
    {
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);
    }
    else if (timInstance == TIM2)
    {
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
    }
    else if (timInstance == TIM3)
    {
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
    }
    else if (timInstance == TIM4)
    {
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);
    }
    else if (timInstance == TIM5)
    {
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM5, ENABLE);
    }
    else if (timInstance == TIM6)
    {
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM6, ENABLE);
    }
    else if (timInstance == TIM7)
    {
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM7, ENABLE);
    }
    else if (timInstance == TIM8)
    {
        RCC_APB1PeriphClockCmd(RCC_APB2Periph_TIM8, ENABLE);
    }
}

/**
 * @brief  使能指定I2C外设的时钟
 * @param  i2cInstance: I2C实例指针（如I2C1、I2C2等）
 * @retval 无
 * @note   1. 自动匹配I2C对应的RCC时钟使能函数；
 *         2. 支持STM32H7系列常用I2C（I2C1~I2C4）；
 *         3. 重复调用无副作用（RCC时钟使能可多次执行）
 */
void BSP_I2C_ClkEnable(I2C_TypeDef *i2cInstance)
{
    /* 参数有效性校验 */
    if (i2cInstance == NULL)
    {
        return;
    }

    if (i2cInstance == I2C1)
    {
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C1, ENABLE);
    }
    else if (i2cInstance == I2C2)
    {
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C2, ENABLE);
    }
}

/**
 * @brief  使能指定SPI外设的时钟
 * @param  spiInstance: SPI实例指针（如SPI1、SPI2等）
 * @retval 无
 * @note   1. 自动匹配SPI对应的RCC时钟使能函数；
 *         2. 支持STM32H7系列常用SPI（SPI1~SPI6）；
 *         3. 重复调用无副作用（RCC时钟使能可多次执行）
 */
void BSP_SPI_ClkEnable(SPI_TypeDef *spiInstance)
{
    /* 参数有效性校验 */
    if (spiInstance == NULL)
    {
        return;
    }

    if (spiInstance == SPI1)
    {
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1, ENABLE);
    }
    else if (spiInstance == SPI2)
    {
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_SPI2, ENABLE);
    }
    else if (spiInstance == SPI3)
    {
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_SPI3, ENABLE);
    }
}

/**
 * @brief  使能指定串口外设的时钟
 * @param  usartInstance: 串口实例指针（如USART1、UART4等）
 * @retval 无
 * @note   1. 自动匹配串口对应的RCC时钟使能函数，兼容USART/UART前缀实例；
 *         2. 支持STM32H7系列常用串口（USART1~USART3、UART4~UART8）；
 *         3. 重复调用无副作用（RCC时钟使能可多次执行）；
 *         4. 仅支持硬件串口，不包含虚拟串口（如USB转串口）
 */
void BSP_USART_ClkEnable(USART_TypeDef *usartInstance)
{
    /* 参数有效性校验 */
    if (usartInstance == NULL)
    {
        return;
    }

    if (usartInstance == USART1)
    {
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
    }
    else if (usartInstance == USART2)
    {
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);
    }
    else if (usartInstance == USART3)
    {
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);
    }
    else if (usartInstance == UART4)
    {
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART4, ENABLE);
    }
    else if (usartInstance == UART5)
    {
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART5, ENABLE);
    }
    else if (usartInstance == UART6)
    {
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART6, ENABLE);
    }
    else if (usartInstance == UART7)
    {
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART7, ENABLE);
    }
    else if (usartInstance == UART8)
    {
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART8, ENABLE);
    }
}

/**
 * @brief  使能指定DMA控制器的时钟
 * @param  dmaInstance: DMA实例指针（如DMA1、DMA2）
 * @retval 无
 * @note   1. 支持STM32H7常用DMA控制器（DMA1、DMA2）；
 *         2. 重复调用无副作用
 */
void BSP_DMA_ClkEnable(DMA_TypeDef *dmaInstance)
{
    if (dmaInstance == NULL)
    {
        return;
    }

    if (dmaInstance == DMA1)
    {
        RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);
    }
    else if (dmaInstance == DMA2)
    {
        RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA2, ENABLE);
    }
}

/**
 * @brief  GPIO引脚初始化函数
 * @param  port: GPIO端口（如GPIOA）
 * @param  pin: GPIO引脚（如GPIO_PIN_0）
 * @param  mode: GPIO模式（如GPIO_MODE_OUTPUT_PP）
 * @param  pull: GPIO上下拉配置（如GPIO_PULLUP）
 */
void BSP_GPIO_Init(GPIO_TypeDef *port, uint16_t pin, GPIO_MODE_T mode)
{
    GPIO_InitTypeDef GPIO_InitStruct = { 0 };

    /* 参数有效性校验 */
    if (port == NULL)
    {
        return;
    }

    BSP_GPIO_ClkEnable(port);  // 确保GPIO时钟已使能

    GPIO_InitStruct.GPIO_Pin = pin;
    switch (mode)
    {
    case IN_U:
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;
        GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        break;
    case IN_D:
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPD;
        GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        break;
    case IN_F:
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
        GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        break;
    case OUT_PP:
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
        GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        break;
    case OUT_OD_U:
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_OD;
        GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        break;
    case OUT_OD_D:
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_OD;
        GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        break;
    case OUT_OD_F:
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_OD;
        GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        break;
    case OUT_AF_PP:
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
        GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        break;
    case OUT_AF_OD_D:
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_OD;
        GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        break;
    case OUT_AF_OD_U:
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_OD;
        GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        break;
    case OUT_AF_OD_F:
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_OD;
        GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        break;
    case ANALOG:
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AIN;
        GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        break;
    default:
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
        GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        break;
    }

    GPIO_Init(port, &GPIO_InitStruct);
}

/**
 * @brief  GPIO引脚初始化函数
 * @param  port: GPIO端口（如GPIOA）
 * @param  pin: GPIO引脚（如GPIO_PIN_0）
 * @param  mode: GPIO模式（如GPIO_MODE_OUTPUT_PP）
 * @param  pull: GPIO上下拉配置（如GPIO_PULLUP）
 * @param  speed: GPIO速度（如GPIO_Speed_50MHz）
 * @param  alternate: GPIO复用功能（如GPIO_AF0_RTC_50Hz）
 */
void BSP_GPIO_InitEx(GPIO_TypeDef *port, uint16_t pin, GPIO_MODE_T mode, uint32_t alternate)
{
    GPIO_InitTypeDef GPIO_InitStruct = { 0 };

    /* 参数有效性校验 */
    if (port == NULL)
    {
        return;
    }

    BSP_GPIO_ClkEnable(port);  // 确保GPIO时钟已使能

    GPIO_InitStruct.GPIO_Pin = pin;
    switch (mode)
    {
    case IN_U:
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
        GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        break;
    case IN_D:
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPD;
        GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        break;
    case IN_F:
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
        GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        break;
    case OUT_PP:
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
        GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        break;
    case OUT_OD_U:
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_OD;
        GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        break;
    case OUT_OD_D:
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_OD;
        GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        break;
    case OUT_OD_F:
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_OD;
        GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        break;
    case OUT_AF_PP:
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
        GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        break;
    case OUT_AF_OD_D:
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_OD;
        GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        break;
    case OUT_AF_OD_U:
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_OD;
        GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        break;
    case OUT_AF_OD_F:
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_OD;
        GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        break;
    case ANALOG:
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AIN;
        GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        break;
    default:
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
        GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        break;
    }

    GPIO_Init(port, &GPIO_InitStruct);
}

/**
 * @brief  NVIC中断初始化，并开启中断
 * @param  irq 中断线
 * @param  preemption GPIO引脚（如GPIO_PIN_0）
 * @param  sub GPIO模式（如GPIO_MODE_OUTPUT_PP）
 */
void BSP_NVIC_Init(IRQn_Type irq, uint8_t preemption, uint8_t sub)
{
    NVIC_InitTypeDef NVIC_InitStruct = { 0 };
    NVIC_InitStruct.NVIC_IRQChannel = irq;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = preemption;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = sub;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);
    NVIC_EnableIRQ(irq);
}

/**
 * @brief 配置TIM和NVIC，用于简单的定时中断，开启定时中断。另外注意中断服务程序需要由用户应用程序实现。
 * @param TIMx : 定时器
 * @param _ulTime : 定时周期（us）。 0 表示关闭。
 * @param _PreemptionPriority : 抢占优先级
 * @param _SubPriority : 子优先级
 * @note TIM定时中断服务程序范例，必须清中断标志
    // 定时器中断服务函数
    /**
     * @brief TIM3IRQHandler。
     * @return 无返回值
     */
    void TIM3_IRQHandler(void)
    {
        // 判断 TINM3 中的中断更新事件是否被触发
        if( TIM_GetITStatus(TIMx, TIM_IT_Update) == SET )
        {
            //放置用户代码
            TIM_ClearITPendingBit(TIMx, TIM_IT_Update); // 清除掉 TIMx 的更新中断标志
        }
    }
 */
void BSP_TIM_Base_Init(TIM_TypeDef *TIMx, uint32_t ulTime, uint8_t _PreemptionPriority, uint8_t _SubPriority)
{
    TIM_TimeBaseInitTypeDef TimHandle = { 0 };
    uint32_t uiTIMxCLK;

    /* 使能TIM时钟 */
    BSP_TIM_ClkEnable(TIMx);

    /*-----------------------------------------------------------------------
        bsp_system.c 文件中 void SystemClock_Config(void) 函数对时钟的配置如下:
        System Clock source       = PLL (HSE)
        SYSCLK(Hz)                = 480000000 (CPU Clock)
        HCLK(Hz)                  = 240000000 (AXI and AHBs Clock)
        AHB Prescaler             = 2
        D1 APB3 Prescaler         = 2 (APB3 Clock  120MHz)
        D2 APB1 Prescaler         = 2 (APB1 Clock  120MHz)
        D2 APB2 Prescaler         = 2 (APB2 Clock  120MHz)
        D3 APB4 Prescaler         = 2 (APB4 Clock  120MHz)
        因为APB1 prescaler != 1, 所以 APB1上的TIMxCLK = APB1 x 2 = 240MHz;
        因为APB2 prescaler != 1, 所以 APB2上的TIMxCLK = APB2 x 2 = 240MHz;
        APB1 定时器有 TIM2, TIM3 ,TIM4, TIM5, TIM6, TIM7, TIM12, TIM13, TIM14
        APB2 定时器有 TIM1, TIM8 , TIM15, TIM16，TIM17
    ----------------------------------------------------------------------- */
    if ((TIMx == TIM1) || (TIMx == TIM8))
    {
        /* APB2 定时器时钟 = 240M */
        uiTIMxCLK = 96 / 2 - 1;
    }
    else
    {
        /* APB1 定时器 = 240M */
        uiTIMxCLK = 96 - 1;
    }

    /*
       定时器中断更新周期 = TIMxCLK / usPrescaler + 1）/usPeriod + 1）
    */
    TimHandle.TIM_ClockDivision = TIM_CKD_DIV1;
    TimHandle.TIM_Prescaler = uiTIMxCLK - 1;
    TimHandle.TIM_Period = ulTime - 1;
    TimHandle.TIM_ClockDivision = 0;
    TimHandle.TIM_CounterMode = TIM_CounterMode_Up;
    TimHandle.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit(TIMx, &TimHandle);

    TIM_ITConfig(TIMx, TIM_IT_Update, ENABLE); // 配置定时器与中断线联系创建

    /* 配置TIM定时更新中断 (Update) */
    {
        uint8_t irq = 0; /* 中断号, 定义在 stm32h7xx.h */

        if (TIMx == TIM1)
            irq = TIM1_UP_IRQn;
        else if (TIMx == TIM2)
            irq = TIM2_IRQn;
        else if (TIMx == TIM3)
            irq = TIM3_IRQn;
        else if (TIMx == TIM4)
            irq = TIM4_IRQn;
        else if (TIMx == TIM5)
            irq = TIM5_IRQn;
        else if (TIMx == TIM6)
            irq = TIM6_IRQn;
        else if (TIMx == TIM7)
            irq = TIM7_IRQn;

        BSP_NVIC_Init((IRQn_Type)irq, _PreemptionPriority, _SubPriority);
    }

    TIM_Cmd(TIMx, ENABLE);
}
