#ifndef __BSP_ENCODER_H
#define __BSP_ENCODER_H

#include "bsp_system.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
  * @brief  EncoderSelect类型定义
  */
typedef enum __EncoderSelect_T
{
    ENCODER_A,
    ENCODER_B,
    ENCODER_C,
    ENCODER_D,
    ENCODER_COUNT
} EncoderSelect_T;

/**
  * @brief  编码器初始化（配置TIM2/3/4/5为编码器模式并启动计数）
  * @return 无返回值
  */
void Encoder_Init(void);
/**
  * @brief  清零所有编码器的计数值
  * @return 无返回值
  */
void Encoder_Clear(void);
/**
  * @brief  获取指定编码器增量值（读取并清零计数值）
  * @param  index 编码器索引
  * @return 返回处理结果
  */
int16_t Encoder_GetCounter(EncoderSelect_T index);

#ifdef __cplusplus
}
#endif

#endif