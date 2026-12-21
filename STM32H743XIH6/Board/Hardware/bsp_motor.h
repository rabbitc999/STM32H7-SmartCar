#ifndef __BSP_MOTOR_H
#define __BSP_MOTOR_H

#include "bsp_system.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
  * @brief  MotorSelect类型定义
  */
typedef enum __MotorSelect_T
{
    MOTOR_A,
    MOTOR_B,
    MOTOR_C,
    MOTOR_D,
    MOTOR_COUNT
} MotorSelect_T;

// 电机控制模式枚举
/**
  * @brief  MotorMode类型定义
  */
typedef enum __MotorMode_T {
    MOTOR_MODE_UNIPOLAR_NO_EN,   // 不带使能的单极性控制 (DIR + PWM)
    MOTOR_MODE_UNIPOLAR_WITH_EN, // 带使能的单极性控制 (DIR + EN + PWM)
    MOTOR_MODE_DUAL_INPUT,       // 双输入控制/TB6612模式 (IN1/DIR + IN2/EN + PWM)
    MOTOR_MODE_BIPOLAR           // 双极性控制 (EN使能 + PWM, DIR无效)
} MotorMode_T;

extern uint8_t g_MotorEnableFlag;

/**
  * @brief  初始化直流电机相关的GPIO和定时器
  * @return 无返回值
  */
void Motor_Init(void);
/**
  * @brief  设置电机的PWM值
  * @param  index 电机索引
  * @param  pwm PWM值，范围为-1000到1000
  * @return 无返回值
  */
void Motor_SetPWM(MotorSelect_T index, int16_t pwm);
/**
  * @brief  停止所有直流电机
  * @return 无返回值
  */
void Motor_Stop(void);

/**
  * @brief  设置电机的控制模式
  * @param  mode 电机控制模式
  * @return 无返回值
  */
void Motor_SetMode(MotorMode_T mode);
/**
  * @brief  使能指定电机
  * @param  index 电机索引
  * @return 无返回值
  */
void Motor_Enable(MotorSelect_T index);
/**
  * @brief  失能指定电机
  * @param  index 电机索引
  * @return 无返回值
  */
void Motor_Disable(MotorSelect_T index);

#ifdef __cplusplus
}
#endif

#endif