#ifndef __AVOIDANCE_H
#define __AVOIDANCE_H

#include "remote_control.h"

#ifdef __cplusplus
extern "C" {
#endif

/* 最小精度 */
#define AVOIDANCE_MIN_EPS      1e-3
#define REMOTE_MID_FILT_SIZE   10

/* 避障模块控制结构体 */
typedef struct tagAvoidance_T
{
    RemoteControl_T *baseRemote;       /* 基础遥控指针 */
    float ctrlSpeedX;                /* 前进/后退速度（正值前进，负值后退） */
    float ctrlSpeedT;                   /* 转向速度 */
    float minSpeedX;             /* 最小前进速度 */
    float minSpeedT;                /* 最小转动角度 */
    float frontAngleRange;             /* 前方避障角度范围（总宽度，默认100度） */
    float obstacleDistanceThreshold;   /* 避障距离阈值（默认220mm） */
    float ultraSonicThreshold;         /* 超声波避障阈值（低矮障碍物） */
    float ctrlSpeedTGain;               /* 转向速度增益 */
    uint8_t isReversed;                /* 是否处于后退状态标志 */
    uint8_t isUltraSonicTrigger;       /* 是否触发超声波避障 */
    MedianFilt_T filtSpeedT;           /* 转向速度中值滤波器 */
} Avoidance_T;

void Avoidance_Init(Avoidance_T *avoidance, RemoteControl_T *remote);
void Avoidance_Tick(Avoidance_T *avoidance);
void Avoidance_UltraSonicCheck(Avoidance_T *avoidance, float frontDistance);

#ifdef __cplusplus
}
#endif

#include "car.h"

#endif /* __AVOIDANCE_H */