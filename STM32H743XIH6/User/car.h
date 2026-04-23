#ifndef __CAR_CTRL_H
#define __CAR_CTRL_H

#include "imu.h"
#include "remote_control.h"
#include "avoidance.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* 小车运动的状态 */
typedef enum tagCarState_T
{
    CAR_STATE_STOP = 0,      /* 停止模式 */
    CAR_STATE_REMOTE = 1,    /* 遥控模式 */
    CAR_STATE_AVOIDANCE = 2, /* 避障模式 */
    CAR_STATE_LINE = 3,      
} CarState_T;

/* 小车运动的数据 */
typedef struct tagCarControl_T
{
    int16_t stopMotorSpeed[REMOTE_MAX_INDEX];
    int16_t stopMotorEncoder[REMOTE_MAX_INDEX];
    RemoteControl_T remote;
    Avoidance_T avoidance;
    int8_t readMotorEncoderFlag;
    volatile CarState_T state; /* 当前状态 */
    uint32_t startTick;        /* 开始时刻 */
} CarControl_T;

extern CarControl_T g_Car;

void Car_Init(void);
void Car_Stop(void);
void Car_Tick(void);
CarState_T Car_GetState(void);
float Car_GetRunTime(void);
void Car_SetState(CarState_T newState);
void Car_SetSpeed(float ctrlSpeedX, float ctrlSpeedT);
void Car_Turn(float deltaYaw);
void Car_SetDirection(float directionYaw);

#ifdef __cplusplus
}
#endif

#endif /* MOTOR_CONTROL_H */
