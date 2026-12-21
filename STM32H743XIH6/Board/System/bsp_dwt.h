#ifndef _BSP_DWT_H
#define _BSP_DWT_H

#include "stm32h7xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

#define DWT_CPU_FREQ_MHZ    480U                /* STM32H743XIH6 主频：480MHz */
#define DWT_TICK_PER_US     (DWT_CPU_FREQ_MHZ)  /* 每微秒时钟周期数（480个） */
#define DWT_MAX_DELAY_US    0xFFFFFFFEU         /* 最大微秒延时（避免溢出） */
#define DWT_MAX_DELAY_NS    0xFFFFFFFEU         /* 最大纳秒延时（避免溢出） */
#define DWT_MAX_DELAY_MS    8947U               /* 最大毫秒延时（基于32位计数器溢出时间） */

/**
  * @brief  初始化DWT定时器（使能CYCCNT计数器）
  * @return 返回处理结果
  */
uint8_t DWT_Init(void);
/**
  * @brief  DWT获取Tick（DWT_GetTick）
  * @return 返回处理结果
  */
uint32_t DWT_GetTick(void);
/**
  * @brief  微秒级精准延时
  * @param  us 参数说明
  * @return 无返回值
  */
void DWT_DelayUs(uint32_t us);
/**
  * @brief  纳秒级精准延时
  * @param  ns 参数说明
  * @return 无返回值
  */
void DWT_DelayNs(uint32_t ns);
/**
  * @brief  毫秒级精准延时
  * @param  ms 参数说明
  * @return 无返回值
  */
void DWT_DelayMs(uint32_t ms);
/**
  * @brief  计算两个DWT计数值的时间差（处理溢出）
  * @param  startTick 参数说明
  * @param  endTick 参数说明
  * @return 返回处理结果
  */
uint32_t DWT_GetTimeDiffUs(uint32_t startTick, uint32_t endTick);
/**
  * @brief  计算此时刻与当前时刻计数值的时间差（处理溢出）
  * @param  startTick 参数说明
  * @return 返回处理结果
  */
uint32_t DWT_GetDiffUs(uint32_t startTick);

#ifdef __cplusplus
}
#endif

#endif /* _BSP_DWT_H */