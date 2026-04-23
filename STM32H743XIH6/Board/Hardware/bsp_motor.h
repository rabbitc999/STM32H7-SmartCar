#ifndef __BSP_MOTOR_H
#define __BSP_MOTOR_H

#include "bsp_system.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum tagMotorSelect_T
{
    MOTOR_A,
    MOTOR_B,
    MOTOR_C,
    MOTOR_D,
    MOTOR_COUNT
} MotorSelect_T;

extern uint8_t g_MotorEnableFlag;

void Motor_Init(void);
void Motor_SetPWM(MotorSelect_T index, int16_t pwm);
void Motor_Stop(void);

#ifdef __cplusplus
}
#endif

#endif