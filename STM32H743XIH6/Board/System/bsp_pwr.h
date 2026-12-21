#ifndef __BSP_PWR_H
#define __BSP_PWR_H

#include "stm32h7xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
  * @brief  记录当前时间戳，作为进入待机状态的计时起点
  * @return 无返回值
  */
void PWR_RecordTime(void);
/**
  * @brief  判断是否已超过设定的等待时间需要进入待机状态
  * @return 返回处理结果
  */
uint8_t PWR_IsAlarm(void);
/**
  * @brief  设置进入待机状态前的等待时间
  * @param  WaitToPowerDownTime 等待时间（单位：秒）
  * @return 无返回值
  */
void PWR_SetPowerDownTime(uint32_t WaitToPowerDownTime);

#ifdef __cplusplus
}
#endif

#endif /* _BSP_DWT_H */