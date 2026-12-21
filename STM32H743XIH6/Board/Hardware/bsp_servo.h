#ifndef __BSP_SERVO_H
#define __BSP_SERVO_H

#include "bsp_system.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
  * @brief  ServoSelect类型定义
  */
typedef enum __ServoSelect_T
{
    SERVO_1,
    SERVO_2,
    SERVO_COUNT
} ServoSelect_T;

/**
  * @brief  舵机初始化（配置TIM1 PWM输出，并将两路舵机归位到90度）
  * @return 无返回值
  */
void Servo_Init(void);
/**
  * @brief  设置舵机角度
  * @param  index 舵机编号（SERVO_1或SERVO_2）
  * @param  angle 目标角度，范围为0-180度，超出则自动限幅
  * @return 无返回值
  */
void Servo_SetAngle(ServoSelect_T index, float angle);

extern float g_ServoAngle[SERVO_COUNT];

#ifdef __cplusplus
}
#endif

#endif
