#ifndef __BSP_TIMER_H
#define __BSP_TIMER_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
  * @brief  初始化定时器（TIM6/TIM7/TIM16/TIM17基础定时功能）
  * @return 无返回值
  */
void Timer_Init(void);
/**
  * @brief  毫秒级精准延时
  * @param  Delay 参数说明
  * @return 无返回值
  */
void DWT_DelayMs(uint32_t Delay);

/**
  * @brief  计算两个时刻计数值的时间差（处理溢出）
  * @param  startTick 参数说明
  * @param  endTick 参数说明
  * @return 返回处理结果
  */
uint32_t Timer_GetDiffTick(uint32_t startTick, uint32_t endTick);
/**
  * @brief  计算此时刻与当前时刻计数值的时间差（处理溢出）
  * @param  startTick 参数说明
  * @return 返回处理结果
  */
uint32_t Timer_GetDiffMs(uint32_t startTick);
/**
  * @brief  计算此时刻与当前时刻计数值的时间差（处理溢出）
  * @param  startTick 参数说明
  * @return 返回处理结果
  */
uint64_t Timer_GetDiffUs(uint64_t startTick);
/**
  * @brief  获取计数器2的当前计时值（微秒）
  * @return 返回处理结果
  */
uint64_t Timer_GetUsTicks(void);
/**
  * @brief  清空计数器2的当前计时值（微秒）
  * @return 无返回值
  */
void Timer_ClearUsTicks(void);

/**
  * @brief  获取计数器1的当前计时值（微秒）
  * @return 返回处理结果
  */
uint64_t Timer_GetTicks(void);
/**
  * @brief  Timer获取TimestampMs（Timer_GetTimestampMs）
  * @return 返回处理结果
  */
uint64_t Timer_GetTimestampMs(void);
/**
  * @brief  Timer设置TimestampMs（Timer_SetTimestampMs）
  * @param  timestamp 参数说明
  * @return 无返回值
  */
void Timer_SetTimestampMs(uint64_t timestamp);

extern uint32_t g_SystemTick;

#ifdef __cplusplus
}
#endif
#endif
