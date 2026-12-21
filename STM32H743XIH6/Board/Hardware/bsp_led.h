#ifndef __BSP_LED_H
#define __BSP_LED_H

#include "bsp_system.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
  * @brief  初始化LED相关的GPIO引脚
  * @return 无返回值
  */
void LED_Init(void);
/**
  * @brief  点亮LED1
  * @return 无返回值
  */
void LED1_ON(void);
/**
  * @brief  熄灭LED1
  * @return 无返回值
  */
void LED1_OFF(void);
/**
  * @brief  翻转LED1状态
  * @return 无返回值
  */
void LED1_Turn(void);
/**
  * @brief  点亮LED2
  * @return 无返回值
  */
void LED2_ON(void);
/**
  * @brief  熄灭LED2
  * @return 无返回值
  */
void LED2_OFF(void);
/**
  * @brief  翻转LED2状态
  * @return 无返回值
  */
void LED2_Turn(void);

#ifdef __cplusplus
}
#endif

#endif
