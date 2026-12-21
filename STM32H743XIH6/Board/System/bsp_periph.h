#ifndef __BSP_PERIPH_H
#define __BSP_PERIPH_H

#include "stm32h7xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
  * @brief  GPIOMODE类型定义
  */
typedef enum __GPIO_MODE_T
{
    IN_U = 0,         /* 上拉输入 */
    IN_D = 1,         /* 下拉输入 */
    IN_F = 2,         /* 浮空输入 */
    OUT_PP = 3,       /* 推挽输出 */
    OUT_OD_U = 4,     /* 开漏输出，上拉 */
    OUT_OD_D = 5,     /* 开漏输出，下拉 */
    OUT_OD_F = 6,     /* 开漏输出，浮空 */
    OUT_AF_PP = 7,    /* 复用推挽输出 */
    OUT_AF_OD_U = 8,  /* 复用开漏输出，上拉 */
    OUT_AF_OD_D = 9,  /* 复用开漏输出，下拉 */
    OUT_AF_OD_F = 10, /* 复用开漏输出，浮空 */
    ANALOG = 11,      /* 模拟输入 */
    IT_F = 12,        /* 下降沿中断 */
    IT_R = 13,        /* 上升沿中断 */
    IT_F_R = 14,      /* 下降沿/上升沿中断 */
} GPIO_MODE_T;

/**
  * @brief  使能指定 GPIO 端口的时钟
  * @param  port GPIO 端口（如 GPIOA）
  * @return 无返回值
  */
void BSP_GPIO_ClkEnable(GPIO_TypeDef *port);
/**
  * @brief  使能指定定时器的外设时钟
  * @param  timInstance 定时器实例指针（如TIM1、TIM8等）
  * @return 无返回值
  */
void BSP_TIM_ClkEnable(TIM_TypeDef *timInstance);
/**
  * @brief  使能指定I2C外设的时钟
  * @param  i2cInstance I2C实例指针（如I2C1、I2C2等）
  * @return 无返回值
  */
void BSP_I2C_ClkEnable(I2C_TypeDef *i2cInstance);
/**
  * @brief  使能指定SPI外设的时钟
  * @param  spiInstance SPI实例指针（如SPI1、SPI2等）
  * @return 无返回值
  */
void BSP_SPI_ClkEnable(SPI_TypeDef *spiInstance);
/**
  * @brief  使能指定串口外设的时钟
  * @param  usartInstance 串口实例指针（如USART1、UART4等）
  * @return 无返回值
  */
void BSP_USART_ClkEnable(USART_TypeDef *usartInstance);
/**
  * @brief  使能指定DMA控制器的时钟
  * @param  dmaInstance DMA实例指针（如DMA1、DMA2）
  * @return 无返回值
  */
void BSP_DMA_ClkEnable(DMA_TypeDef *dmaInstance);

/**
  * @brief  GPIO引脚初始化函数
  * @param  port GPIO端口（如GPIOA）
  * @param  pin GPIO引脚（如GPIO_PIN_0）
  * @param  mode GPIO模式（如GPIO_MODE_OUTPUT_PP）
  * @return 无返回值
  */
void BSP_GPIO_Init(GPIO_TypeDef *port, uint16_t pin, GPIO_MODE_T mode);
/**
  * @brief  GPIO引脚初始化函数
  * @param  port GPIO端口（如GPIOA）
  * @param  pin GPIO引脚（如GPIO_PIN_0）
  * @param  mode GPIO模式（如GPIO_MODE_OUTPUT_PP）
  * @return 无返回值
  */
void BSP_GPIO_FastModeInit(GPIO_TypeDef *port, uint16_t pin, GPIO_MODE_T mode);
/**
  * @brief  GPIO引脚初始化函数
  * @param  port GPIO端口（如GPIOA）
  * @param  pin GPIO引脚（如GPIO_PIN_0）
  * @param  mode GPIO模式（如GPIO_MODE_OUTPUT_PP）
  * @param  alternate GPIO复用功能（如GPIO_AF0_RTC_50Hz）
  * @return 无返回值
  */
void BSP_GPIO_InitEx(GPIO_TypeDef *port, uint16_t pin, GPIO_MODE_T mode, uint32_t alternate);
/**
  * @brief  配置TIM和NVIC，用于简单的定时中断，开启定时中断。另外注意中断服务程序需要由用户应用程序实现。
  * @param  TIMx 定时器
  * @param  ulTime 定时周期（us），0表示关闭
  * @param  _PreemptionPriority 抢占优先级
  * @param  _SubPriority 子优先级
  * @return 无返回值
  */
void BSP_TIM_Base_Init(TIM_TypeDef* TIMx, uint32_t ulTime, uint8_t _PreemptionPriority, uint8_t _SubPriority);

/**
  * @brief  NVIC中断初始化，并开启中断
  * @param  irq 中断线
  * @param  preemption 抢占优先级
  * @param  sub 子优先级
  * @return 无返回值
  */
void BSP_NVIC_Init(IRQn_Type irq, uint8_t preemption, uint8_t sub);

/**
 * @brief  GPIO引脚写入函数
 * @param  PORT: GPIO端口（如GPIOA）
 * @param  pin: GPIO引脚（如GPIO_PIN_0）
 * @param  state: GPIO引脚状态（GPIO_PIN_SET或GPIO_PIN_RESET）
 * @note 不检测参数有效性，调用前请确保参数正确
 */
#define BSP_GPIO_WritePin(PORT, PIN, state) (PORT->BSRR = ((state) ? PIN : (PIN << 16)))

/**
 * @brief  GPIO引脚写入函数
 * @param  PORT: GPIO端口（如GPIOA）
 * @param  pin: GPIO引脚（如GPIO_PIN_0）
 * @param  state: GPIO引脚状态（GPIO_PIN_SET或GPIO_PIN_RESET）
 * @note 不检测参数有效性，调用前请确保参数正确
 */
#define BSP_GPIO_ReadPin(PORT, PIN) ((PORT->IDR & PIN) ? 1 : 0)

/**
 * @brief  GPIO引脚获取函数
 * @param  PORT: GPIO端口（如GPIOA）
 * @param  MASK: GPIO引脚掩码（如GPIO_PIN_0 | GPIO_PIN_1）
 * @retval GPIO引脚16位状态（1-高电平，0-低电平）
 * @note 不检测参数有效性，调用前请确保参数正确
 */
#define BSP_GPIO_ReadPinEx(PORT, MASK) (PORT->IDR & MASK)

/**
 * @brief  GPIO引脚翻转函数
 * @param  PORT: GPIO端口（如GPIOA）
 * @param  pin: GPIO引脚（如GPIO_PIN_0）
 * @retval GPIO引脚新状态（1-高电平，0-低电平）
 * @note 不检测参数有效性，调用前请确保参数正确
 */
#define BSP_GPIO_TogglePin(PORT, PIN)   \
    do { \
        __set_PRIMASK(1); \
        uint16_t ODR = PORT->ODR; \
        PORT->BSRR = ((ODR & PIN) << 16) | (~ODR & PIN);\
        __set_PRIMASK(0); \
    } while(0)

/**
 * @brief  GPIO引脚写入函数
 * @param  PORT: GPIO端口（如GPIOA）
 * @param  MASK: GPIO引脚掩码（如GPIO_PIN_0 | GPIO_PIN_1）
 * @param  STATE: GPIO 16位引脚状态（1-高电平，0-低电平）
 * @note 不检测参数有效性，调用前请确保参数正确
 */
#define BSP_GPIO_WritePinEx(PORT, MASK, STATE)   \
    do { \
        __set_PRIMASK(1); \
        uint16_t ODR = PORT->ODR; \
        PORT->BSRR = (((~ODR & MASK) & STATE) << 16) | (((ODR & MASK) & ~STATE)); \
        __set_PRIMASK(0); \
    } while(0)

/*
*********************************************************************************************************
*	函 数 名: BSP_TIM_PWM_SetDutyCycle
*	功能说明: 设置已初始化PWM通道的占空比，使用寄存器直接操作
*			  注意：此函数假设定时器已由BSP_TIM_PWM_Init正确初始化
*	形    参: TIMx : TIM1 - TIM17
*             _ucChannel：使用的定时器通道，范围1 - 4
*			  _ulDutyCycle : PWM信号占空比，单位: 万分之一。如5000，表示50.00%的占空比
*	返 回 值: 无
*********************************************************************************************************
*/
#define BSP_TIM_PWM_SetDutyCycle(TIMx, channel, duty) \
    do { \
        uint32_t _Duty = duty > 10000 ? 10000 : duty; \
        TIMx->CCR##channel = (_Duty * TIMx->ARR) / 10000; \
        TIMx->EGR = TIM_EGR_UG; \
    } while (0)

#ifdef __cplusplus
}
#endif

#endif /* __BSP_GPIO_H */