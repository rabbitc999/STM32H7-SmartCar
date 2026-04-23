#ifndef __REMOTE_H
#define __REMOTE_H

#include "bsp_system.h"
#include "algorithm.h"

/* 遥控模式设置 */
#define REMOTE_DELTA_TICK     20     /* 遥控控制间隔时间 (ms) */
#define REMOTE_MIN_EPS        1e-3f  /* 最小计算精度 */
#define REMOTE_END_YAW_ERROR  5.0f   /* 偏航角控制结束角度 */

#ifdef __cplusplus
extern "C" {
#endif

/* 电机编号定义 */
typedef enum tagRemoteIndex_T
{
    REMOTE_INDEX_M1 = 0, /* 电机1 */
    REMOTE_INDEX_M2,     /* 电机2 */
    REMOTE_INDEX_M3,     /* 电机3 */
    REMOTE_INDEX_M4,     /* 电机4 */
    REMOTE_MAX_INDEX
} RemoteIndex_T;

/* 电机编号定义 */
typedef enum tagRemoteMapper_T
{
    REMOTE_MAPPER_NONE = 0, /* 保留位，不驱动任何电机 */
    REMOTE_MAPPER_MA_POS,   /* 电机/编码器1(正向) */
    REMOTE_MAPPER_MA_NEG,   /* 电机/编码器1(反向) */
    REMOTE_MAPPER_MB_POS,   /* 电机/编码器2(正向) */
    REMOTE_MAPPER_MB_NEG,   /* 电机/编码器2(反向) */
    REMOTE_MAPPER_MC_POS,   /* 电机/编码器3(正向) */
    REMOTE_MAPPER_MC_NEG,   /* 电机/编码器3(反向) */
    REMOTE_MAPPER_MD_POS,   /* 电机/编码器4(正向) */
    REMOTE_MAPPER_MD_NEG,   /* 电机/编码器4(反向) */
    REMOTE_MAX_MAPPER_INDEX
} RemoteMapper_T;

/* 底盘类型枚举 */
typedef enum tagChassisType_T
{
    CHASSIS_TYPE_DIFFERENTIAL_2, /* 两轮差速底盘 */
    CHASSIS_TYPE_DIFFERENTIAL_4, /* 四轮差速底盘 */
    CHASSIS_TYPE_COUNT
} ChassisType_T;

/* 底盘类型枚举 */
typedef enum tagRemoteState_T
{
    REMOTE_STATE_SPEED,       /* 速度控制状态 (可以控制小车的角速度和线速度) */
    REMOTE_STATE_DIRECTION,   /* 偏航角状态 (只能自动控制小车方向，直到小车偏航角方向正确才能控制速度) */
} RemoteState_T;

/* 小车控制器的结构体 */
typedef struct tagRemoteControl_T
{
    /* PID控制器 */
    PID_T pidSpeedX;                  /* X方向速度控制器 */
    PID_T pidSpeedY;                  /* Y方向速度控制器 (保留) */
    PID_T pidSpeedT;                  /* T方向速度控制器 (保留) */
    PID_T pidMotor[REMOTE_MAX_INDEX]; /* 电机速度环 */
    PID_T pidYaw;                     /* 旋转方向的角度环PID */
    PidParam_T pidMotorParam;         /* 电机速度环参数 */
    uint8_t useIntervalControl;       /* 使用内部位置信息进行航向控制标志 */
    float carPitch;                   /* 小车控制使用的偏航角 */
    float carRoll;                    /* 小车控制使用的偏航角 */
    float carYaw;                     /* 小车控制使用的偏航角 */
    float carLocationX;               /* 小车控制使用的偏航角 */
    float carLocationY;               /* 小车控制使用的偏航角 */

    /* 运动控制器 */
    float targetSpeedX;     /* 前进速度(m/s) */
    float targetSpeedT;     /* 旋转速度(deg/s) */

    /* 反馈速度 */
    float actualSpeedX; /* 实际前进速度(m/s) */
    float actualSpeedY; /* 实际前进速度(m/s) */
    float actualSpeedT; /* 实际旋转速度(deg/s) */
    
    /* 外环输出速度 */
    float outerSpeedX;  /* 外环计算后的X速度(m/s) */
    float outerSpeedY;  /* 外环计算后的X速度(m/s) */
    float outerSpeedT;  /* 外环计算后的T转速(deg/s) */

    /* 位置环最大速度 */
    float remoteMaxSpeedX; /* 实际前进速度(m/s) */
    float remoteMaxSpeedT; /* 实际旋转速度(deg/s) */

    /* 里程计位置 */
    float slipAlpha;              /* 计算出的系数1 */
    float slipBeta;               /* 计算出的系数2 */
    float slipGamma;              /* 计算出的系数3 */
    float slipTheta;              /* 固定系数4 */
    float slipK1, slipK2;         /* 输入的系数K1,K2 */

    /* 小车数据 */
    float wheelBase;         /* 左右轮距(cm) */
    float wheelDiameter;     /* 轮胎直径(cm) */
    float inputDeadZone;     /* 输入死区 */
    uint32_t encoderPerRev;  /* 单圈编码器转数 */

    /* 标志位 */
    uint64_t lastUpdateTick;    /* 上次更新时间 */
    ChassisType_T chassisType;  /* 底盘类型 */
    RemoteState_T currentState; /* 控制模式 */
    
    /* 电机/编码器索引 */
    RemoteMapper_T motorMapper[REMOTE_MAX_INDEX];
    RemoteMapper_T encoderMapper[REMOTE_MAX_INDEX];
} RemoteControl_T;

void RemoteControl_Init(RemoteControl_T *remote);
void RemoteControl_Update(RemoteControl_T *remote);
void RemoteControl_SetChassisType(RemoteControl_T *remote, ChassisType_T chassisType);
void RemoteControl_Stop(RemoteControl_T *remote);
void RemoteControl_SetDirection(RemoteControl_T *remote, float directionYaw);
void RemoteControl_SetTurn(RemoteControl_T *remote, float deltaYaw);
void RemoteControl_UpdateLocation(RemoteControl_T *remote);
ChassisType_T RemoteControl_GetChassisType(RemoteControl_T *remote);

void RemoteControl_MotorSetPWM(RemoteControl_T *remote, RemoteIndex_T motorIndex, float pwmValue);
void RemoteControl_ServoSetAngle(RemoteControl_T *remote, ServoSelect_T servoIndex, float angle);
int32_t RemoteControl_EncoderGetCount(RemoteControl_T *remote, RemoteIndex_T encoderIndex);
void RemoteControl_SetSpeed(RemoteControl_T *remote, float speedX, float speedT);

uint8_t RemoteControl_IsTurnState(RemoteControl_T *remote);

#ifdef __cplusplus
}
#endif

#endif /* __REMOTE_H */