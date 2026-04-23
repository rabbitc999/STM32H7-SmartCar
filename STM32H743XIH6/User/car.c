#include "car.h"
#include "bsp_system.h"
#include "fast_math.h"
#include "imu.h"
#include "gui.h"
#include "store.h"

#define CAR_LIMIT(x, min, max) (((x) > (max)) ? (max) : (((x) < (min)) ? (min) : (x)))

/* 小车运动控制相关参数 */
CarControl_T g_Car = { 0 };

extern uint8_t g_LidarStart;

/**
 * @brief 初始化小车运动控制相关的硬件和状态。
 */
void Car_Init(void)
{
    /* 设置停止状态 */
    g_Car.state = CAR_STATE_STOP;

    /* 初始化小车参数 */
    g_Car.readMotorEncoderFlag = 0;
    g_Car.remote.useIntervalControl = 1;
}

/**
 * @brief 停止小车运动
 */
void Car_Stop(void)
{
    /* 停止状态直接切换 */
    g_Car.state = CAR_STATE_STOP;

    float deltaTime = Timer_GetDiffUs(g_Car.remote.lastUpdateTick) / 1e6f;
    g_Car.remote.lastUpdateTick = Timer_GetTicks();

    /* 限制更新频率 */
    if (deltaTime > 1.0f || deltaTime < REMOTE_DELTA_TICK / 2000.0f)
    {
        return;
    }

    /* 先设置为无速度状态 */
    for (uint8_t i = 0; i < REMOTE_MAX_INDEX; i++)
    {
        Motor_SetPWM(i, 0);
    }

    /* 清除PID控制器 */
    for (uint8_t i = 0; i < REMOTE_MAX_INDEX; i++)
    {
        if (g_Car.readMotorEncoderFlag) { g_Car.stopMotorEncoder[i] = RemoteControl_EncoderGetCount(&g_Car.remote, i); }
        RemoteControl_MotorSetPWM(&g_Car.remote, i, g_Car.stopMotorSpeed[i]);
    }
}

/**
 * @brief 设置小车的运行状态
 * @param newState 新的运行状态
 * @note 状态切换请求会被标记，实际切换将在主循环中处理
 */
void Car_SetState(CarState_T newState)
{
    g_Car.remote.targetSpeedX = 0;
    g_Car.remote.targetSpeedT = 0;
    
    /* 模式相同，则忽略切换模式 */
    if (newState == g_Car.state) { return; }
    
    /* 取消内联模式 */
    g_Car.remote.useIntervalControl = 1;
    g_LidarStart = 1;
    
    /* 停止模式切换需要初始化遥控信息 */
    if (g_Car.state == CAR_STATE_STOP)
    {
        IMU_ResetOrientation();
        RemoteControl_Init(&g_Car.remote);
        g_Car.startTick = HAL_GetTick();
    }
    
    /* 以下为请求响应的动作 */
    if (newState == CAR_STATE_REMOTE)
    {
        g_Car.state = CAR_STATE_REMOTE;
        g_Car.remote.remoteMaxSpeedX = g_ParamData.remote_locationMaxSpeedX;
        g_Car.remote.remoteMaxSpeedT = g_ParamData.remote_locationMaxSpeedT;
    }
    else if (newState == CAR_STATE_AVOIDANCE)
    {
        g_Car.avoidance.baseRemote = &g_Car.remote;
        g_Car.state = CAR_STATE_AVOIDANCE;
        g_Car.remote.remoteMaxSpeedX = g_ParamData.remote_locationMaxSpeedX;
        g_Car.remote.remoteMaxSpeedT = g_ParamData.remote_locationMaxSpeedT;
    }
    else
    {
        /* 清除速度设置 */
        for (uint8_t i = 0; i < REMOTE_MAX_INDEX; i++)
        {
            g_Car.stopMotorSpeed[i] = 0;
        }
        
        /* 熄灭灯光 */
        WS2812_SetAll(0x000000);
        WS2812_Update();
        
        /* 设置为停止模式 */
        g_Car.state = CAR_STATE_STOP;
        g_Car.startTick = HAL_GetTick();
        
        /* 重置姿态 */
        IMU_ResetOrientation();
    }
}

/**
 * @brief 设置小车速度
 * @param ctrlSpeedX X方向速度
 * @param ctrlSpeedT 转向方向速度
 * @note 该函数用于设置避障模式中的目标引力方向
 */
void Car_SetSpeed(float ctrlSpeedX, float ctrlSpeedT)
{
    /* 设置避障模块的目标方向 */
    if (g_Car.state == CAR_STATE_REMOTE)
    {
        RemoteControl_SetSpeed(&g_Car.remote, ctrlSpeedX, ctrlSpeedT);
    }
    else
    {
        g_Car.avoidance.ctrlSpeedX = ctrlSpeedX;
        g_Car.avoidance.ctrlSpeedT = ctrlSpeedT;
    }
}

/**
 * @brief 设置小车速度
 * @note 该函数用于设置避障模式中的目标引力方向
 */
void Car_Turn(float deltaYaw)
{
    /* 设置避障模块的目标方向 */
    RemoteControl_SetTurn(&g_Car.remote, deltaYaw);
}

/**
 * @brief 设置小车速度
 * @note 该函数用于设置避障模式中的目标引力方向
 */
void Car_SetDirection(float directionYaw)
{
    /* 设置避障模块的目标方向 */
    RemoteControl_SetDirection(&g_Car.remote, directionYaw);
}

/**
 * @brief 停止避障模式
 * @note 将避障模式切换回遥控模式
 */
void Car_StopAvoidance(void)
{
    /* 小车状态切换回遥控模式 */
    g_Car.state = CAR_STATE_REMOTE;
}

/**
 * @brief 获取小车当前状态
 * @return 当前状态
 */
CarState_T Car_GetState(void)
{
    return g_Car.state;
}

/**
 * @brief 获取小车运行时间
 * @return 运行时间
 */
float Car_GetRunTime(void)
{
    return (float)Timer_GetDiffMs(g_Car.startTick) / 1000.0f;
}

enum { LIGHT_STATE_OFF, LIGHT_STATE_ON };
enum { LIGHT_TYPE_OFF, LIGHT_TYPE_TURN, LIGHT_TYPE_BACK, LIGHT_TYPE_TURN_BACK = LIGHT_TYPE_TURN | LIGHT_TYPE_BACK };

/**
 * @brief 灯光状态机
 */
void Car_LightStateMachine(void)
{
    static uint8_t state = LIGHT_STATE_OFF, timer = 0;
    const uint8_t updateTime = 20;    // 20ms * 20 = 400ms
    uint8_t type = LIGHT_TYPE_OFF;
    
    timer++;
    
    /* 转向灯判断 */
    if (fabsf(g_Car.remote.targetSpeedT) > 25)
    {
        type |= LIGHT_TYPE_TURN;
    }
    if (g_Car.remote.targetSpeedX <= -0.09)
    {
        type |= LIGHT_TYPE_BACK;
    }
    
    /* 转向灯状态机 */
    switch(state)
    {
    case LIGHT_STATE_OFF:
    {
        WS2812_SetAll(0x000000);
        WS2812_Update();
        if (timer >= updateTime && type != LIGHT_TYPE_OFF)
        {
            timer = 0;
            state = LIGHT_STATE_ON;
        }
        break;
    }
    case LIGHT_STATE_ON:
    {
        uint8_t lightId = g_Car.remote.targetSpeedT > 0 ? LIGHT_BACK_LEFT_ID : LIGHT_BACK_RIGHT_ID;
        if (type == LIGHT_TYPE_TURN)
        {
            WS2812_Set(1 - lightId, 0x000000);
            WS2812_Set(lightId, 0xFFFF00);
            WS2812_Update();
        }
        if (type == LIGHT_TYPE_BACK)
        {
            WS2812_SetAll(0xFF0000);
            WS2812_Update();
        }
        if (type == LIGHT_TYPE_TURN_BACK)
        {
            WS2812_Set(1 - lightId, 0xFF0000);
            WS2812_Set(lightId, 0xFFFF00);
            WS2812_Update();
        }
        if (timer >= updateTime)
        {
            timer = 0;
            state = LIGHT_STATE_OFF;
        }
        break;
    }
    }
}

/**
 * @brief 小车运动控制函数
 */
void Car_Tick(void)
{
    static uint8_t ledCount = 0;
    float measurement[6] = { 0 };

    /* 闪灯提示 */
    if (ledCount++ >= 100)
    {
        LED2_Turn();
        ledCount = 0;
    }
    
    /* 更新位置和偏航角信息 */
    RemoteControl_UpdateLocation(&g_Car.remote);

    /* 根据不同模式进行更新 */
    switch (g_Car.state)
    {
        case CAR_STATE_REMOTE:
            RemoteControl_Update(&g_Car.remote);
            break;
            
        case CAR_STATE_AVOIDANCE:
            Avoidance_Tick(&g_Car.avoidance);
            RemoteControl_Update(&g_Car.remote);
            break;
            
        default:
            /* 未知状态/停止状态，切换到停止模式 */
            g_Car.state = CAR_STATE_STOP;
            Car_Stop();
            return;
    }
    
    /* 转向灯状态机 */
    Car_LightStateMachine();
}
