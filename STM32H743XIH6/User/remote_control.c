#include "remote_control.h"
#include "store.h"
#include "fast_math.h"

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

#define OUTPUT_OFFSET(v) do {\
    if (v > 0) { v += pencent; } \
    if (v < 0) { v -= pencent; } \
    if (v < -remote->pidSpeedX.OutputLimit) { v = -remote->pidSpeedX.OutputLimit; } \
    if (v > remote->pidSpeedX.OutputLimit) { v = remote->pidSpeedX.OutputLimit; } } while(0)

/**
 * @brief  角度规范化到[-180, 180]范围
 * @param  angle 输入角度（度）
 * @return 规范化后的角度
 */
static inline float NormalizeAngle(float angle)
{
    angle = fmodf(angle, 360.0f);
    return angle > 180.0f ? angle - 360.0f : (angle < -180.0f ? angle + 360.0f : angle);
}

/**
 * @brief  设置电机PWM输出
 * @param  motorIndex 电机索引
 * @param  pwmValue PWM值
 * @retval 无
 */
void RemoteControl_MotorSetPWM(RemoteControl_T *remote, RemoteIndex_T motorIndex, float pwmValue)
{
    if (motorIndex >= REMOTE_MAX_INDEX) { return; }
    if (remote->motorMapper[motorIndex] == REMOTE_MAPPER_NONE) { return; }

    int8_t sign = (remote->motorMapper[motorIndex] % 2 == 1) ? -1 : 1;
    int8_t mapper = (remote->motorMapper[motorIndex] - 1) / 2;

    Motor_SetPWM(mapper, sign * pwmValue);
}

/**
 * @brief  获取编码器计数值
 * @param  encoderIndex 编码器索引
 * @retval 编码器计数值
 */
int32_t RemoteControl_EncoderGetCount(RemoteControl_T *remote, RemoteIndex_T encoderIndex)
{
    if (encoderIndex >= REMOTE_MAX_INDEX) { return 0; }
    if (remote->motorMapper[encoderIndex] == REMOTE_MAPPER_NONE) { return 0; }

    int8_t sign = (remote->encoderMapper[encoderIndex] % 2 == 1) ? -1 : 1;
    int8_t mapper = (remote->encoderMapper[encoderIndex] - 1) / 2;

    return sign * Encoder_GetCounter(mapper);
}

/**
 * @brief  设置舵机角度
 * @param  servoIndex 舵机索引
 * @param  angle 角度值(度)
 * @retval 无
 */
void RemoteControl_ServoSetAngle(RemoteControl_T *remote, ServoSelect_T servoIndex, float angle)
{
    float actualAngle = angle;
    Servo_SetAngle(servoIndex, actualAngle);
}

/**
 * @brief  设置底盘类型
 * @param  remote 遥控控制结构体指针
 * @param  chassisType 底盘类型
 * @retval 无
 */
void RemoteControl_SetChassisType(RemoteControl_T *remote, ChassisType_T chassisType)
{
    remote->chassisType = chassisType;
}

/**
 * @brief  获取底盘类型
 * @param  remote 遥控控制结构体指针
 * @retval 底盘类型
 */
ChassisType_T RemoteControl_GetChassisType(RemoteControl_T *remote)
{
    return remote->chassisType;
}

/**
 * @brief 设置遥控模式速度
 * @param remote 遥控控制结构体指针
 */
void RemoteControl_SetSpeed(RemoteControl_T *remote, float speedX, float speedT)
{
    remote->targetSpeedX = speedX;
    remote->targetSpeedT = speedT;
}

/**
 * @brief 设置遥控模式速度
 * @param remote 遥控控制结构体指针
 */
void RemoteControl_SetDirection(RemoteControl_T *remote, float directionYaw)
{
    remote->pidYaw.Target = directionYaw;
    remote->pidYaw.Target = NormalizeAngle(remote->pidYaw.Target);
    remote->currentState = REMOTE_STATE_DIRECTION;
}

/**
 * @brief 设置遥控模式速度
 * @param remote 遥控控制结构体指针
 */
void RemoteControl_SetTurn(RemoteControl_T *remote, float deltaYaw)
{
    remote->pidYaw.Target += deltaYaw;
    remote->pidYaw.Target = NormalizeAngle(remote->pidYaw.Target);
    remote->currentState = REMOTE_STATE_DIRECTION;
}

/**
 * @brief 设置遥控模式速度
 * @param remote 遥控控制结构体指针
 */
uint8_t RemoteControl_IsTurnState(RemoteControl_T *remote)
{
    return remote->currentState == REMOTE_STATE_DIRECTION;
}

/**
 * @brief 加载当前PID学习状态
 * @param remote 遥控控制结构体指针
 */
void RemoteControl_Stop(RemoteControl_T *remote)
{
    remote->targetSpeedX = 0;
    remote->targetSpeedT = 0;
}

/**
 * @brief  打滑度检测函数
 * @param  x 第一个输入值
 * @param  y 第二个输入值
 * @retval 无
 */
static float SlipFunction(float x, float y)
{
#define MIN(a, b)    ((a) < (b) ? (a) : (b))
    if (fabsf(x) < REMOTE_MIN_EPS || fabsf(y) < REMOTE_MIN_EPS) { return 0; }
    float delta2 = (x - y) * (x - y);
    float term1 = delta2 * x * x;
    float term2 = delta2 * y * y;
    float min_term = MIN(term1, term2);
    if (isnan(min_term)) { min_term = 1; }
    return MIN(min_term, 1);
#undef MIN
}

/**
 * @brief  打滑度计算函数
 * @param  remote 遥控控制结构体指针
 * @param  sT 时间系数
 * @param  vA[x] 实际速度
 * @param  vO[x] 输出速度
 * @retval 无
 */
static void SlipCalc(RemoteControl_T *remote, float sT, float vA1, float vA2, float vA3, float vA4, float vO1, float vO2, float vO3, float vO4)
{
#define MAX(a, b)    ((a) > (b) ? (a) : (b))
    /* 静态遍历，存储上一次的数值 */
    static float last_vA1 = 0, last_vA2 = 0, last_vA3 = 0, last_vA4 = 0, last_vO1 = 0, last_vO2 = 0, last_vO3 = 0, last_vO4 = 0;
    
    /* 中间变量计算 */
    float alpha1 = SlipFunction(vA1 / vO1 * 100, last_vA1 / last_vO1 * 100);
    float alpha2 = SlipFunction(vA2 / vO1 * 100, last_vA2 / last_vO2 * 100);
    float alpha3 = SlipFunction(vA3 / vO1 * 100, last_vA3 / last_vO3 * 100);
    float alpha4 = SlipFunction(vA4 / vO1 * 100, last_vA4 / last_vO4 * 100);
    float alpha12 = MAX(alpha1, alpha2);
    float alpha34 = MAX(alpha3, alpha4);
    float beta13 = SlipFunction(vA1, vA3);
    float beta24 = SlipFunction(vA2, vA4);
    
    /* 计算打滑度 */
    remote->slipAlpha = MAX(alpha12, alpha34);
    remote->slipBeta = MAX(beta13, beta24);
    remote->slipGamma = remote->slipK1 * remote->slipAlpha + remote->slipK2 * remote->slipBeta + remote->slipTheta;
    if (remote->slipGamma >= 1) { remote->slipGamma = 1.0f; }
    
    /* 更新上一次的变量 */
    last_vA1 = vA1; last_vA2 = vA2; last_vA3 = vA3; last_vA4 = vA4;
    last_vO1 = vO1; last_vO2 = vO2; last_vO3 = vO3; last_vO4 = vO4;
#undef MAX
}

/**
 * @brief  遥控控制更新函数
 * @param  remote 遥控控制结构体指针
 * @retval 无
 */
void RemoteControl_Update(RemoteControl_T *remote)
{
    /* 基本数据计算 */
    float deltaTime = Timer_GetDiffUs(remote->lastUpdateTick) / 1e6f;
    float scaleFactor = (float)remote->encoderPerRev / (M_PI * remote->wheelDiameter / 100.0f);
    float sT = scaleFactor * deltaTime;
    remote->lastUpdateTick = Timer_GetTicks();

    /* 限制更新频率 */
    if (deltaTime > 1.0f || deltaTime < 0.01f)
    {
        return;
    }
    
    /* 获取编码器实际值并计算各轮线速度 */
    remote->pidMotor[REMOTE_INDEX_M1].Actual = RemoteControl_EncoderGetCount(remote, REMOTE_INDEX_M1);
    remote->pidMotor[REMOTE_INDEX_M2].Actual = RemoteControl_EncoderGetCount(remote, REMOTE_INDEX_M2);
    remote->pidMotor[REMOTE_INDEX_M3].Actual = RemoteControl_EncoderGetCount(remote, REMOTE_INDEX_M3);
    remote->pidMotor[REMOTE_INDEX_M4].Actual = RemoteControl_EncoderGetCount(remote, REMOTE_INDEX_M4);
    
    float vA1 = remote->pidMotor[REMOTE_INDEX_M1].Actual / sT;
    float vA2 = remote->pidMotor[REMOTE_INDEX_M2].Actual / sT;
    float vA3 = remote->pidMotor[REMOTE_INDEX_M3].Actual / sT;
    float vA4 = remote->pidMotor[REMOTE_INDEX_M4].Actual / sT;

    /* 正运动学解算：轮速 -> 底盘速度 */
    float W = remote->wheelBase / 200.0f;       /* 左右半轮距(m) */
    float actualX = 0, actualT = 0;

    if (remote->chassisType == CHASSIS_TYPE_DIFFERENTIAL_2)
    {
        /* 差速底盘正运动学 */
        actualX = (vA1 + vA2) / 2.0f;
        actualT = RAD2DEG((vA2 - vA1) / (2.0f * W));
    }
    if (remote->chassisType == CHASSIS_TYPE_DIFFERENTIAL_4)
    {
        /* 差速底盘正运动学 */
        actualX = (vA1 + vA2 + vA3 + vA4) / 4.0f;
        actualT = RAD2DEG((-vA1 + vA2 - vA3 + vA4) / (4.0f * W));
    }

    /* 正运动学计算结果 */
    remote->actualSpeedX = actualX;
    remote->actualSpeedT = actualT;
    
    /* 若使用角度外环PID，则使用角度环PID进行修正 */
    if (fabsf(remote->pidYaw.Kp) > REMOTE_MIN_EPS) 
    {
        /* 速度的累加操作 */
        remote->pidYaw.Actual = remote->carYaw;
        remote->pidYaw.Target += remote->targetSpeedT * deltaTime;
        remote->pidYaw.Target = NormalizeAngle(remote->pidYaw.Target);
        
        /* 运行外环PID计算 */
        float beta = 0.75f, lastOutputT = remote->pidYaw.Output;
        PID_Control(&remote->pidYaw, deltaTime);
        remote->outerSpeedT = beta * remote->pidYaw.Output + (1 - beta) * lastOutputT;
        
        /* 判断Yaw位置环是否完成控制 */
        if (fabsf(remote->pidYaw.Error) <= REMOTE_END_YAW_ERROR) { remote->currentState = REMOTE_STATE_SPEED; }
        remote->pidSpeedX.Actual = actualX;
        remote->pidSpeedX.Target = remote->currentState == REMOTE_STATE_SPEED ? remote->targetSpeedX : 0;
    }
    else
    {
        remote->pidSpeedX.Actual = actualX;
        remote->pidSpeedX.Target = remote->targetSpeedX;
        remote->outerSpeedT = remote->targetSpeedT;
    }
    
    /* 外环X速度PID控制 */
    remote->outerSpeedX = PID_Control(&remote->pidSpeedX, deltaTime);

    /* 差速底盘逆运动学 - 使用外环输出速度 */
    float vT1 = 0, vT2 = 0, vT3 = 0, vT4 = 0;
    vT1 = vT3 = remote->outerSpeedX - DEG2RAD(remote->outerSpeedT) * W;
    vT2 = vT4 = remote->outerSpeedX + DEG2RAD(remote->outerSpeedT) * W;
    
    /* 输入死区和输出偏移 */
    float pencent = remote->inputDeadZone / 10000.0f * remote->pidSpeedX.OutputLimit;
    if (fabsf(vT1) <= pencent && fabsf(vT2) <= pencent && fabsf(vT3) <= pencent && fabsf(vT4) <= pencent 
        && fabsf(remote->targetSpeedX) <= REMOTE_MIN_EPS && fabsf(remote->targetSpeedT) <= REMOTE_MIN_EPS
        && remote->currentState == REMOTE_STATE_SPEED)
    {
        PID_Clear(&remote->pidSpeedX);
        PID_Clear(&remote->pidSpeedT);
        vT1 = vT2 = vT3 = vT4 = 0;
    }
    else
    {
        OUTPUT_OFFSET(vT1); 
        OUTPUT_OFFSET(vT2);
        OUTPUT_OFFSET(vT3);
        OUTPUT_OFFSET(vT4);
    }
    
    /* PID电机环 */
    remote->pidMotor[REMOTE_INDEX_M1].Target = vT1 * sT;
    remote->pidMotor[REMOTE_INDEX_M2].Target = vT2 * sT;
    remote->pidMotor[REMOTE_INDEX_M3].Target = vT3 * sT;
    remote->pidMotor[REMOTE_INDEX_M4].Target = vT4 * sT;
    PID_SetParam(&remote->pidMotor[REMOTE_INDEX_M1], &remote->pidMotorParam);
    PID_SetParam(&remote->pidMotor[REMOTE_INDEX_M2], &remote->pidMotorParam);
    PID_SetParam(&remote->pidMotor[REMOTE_INDEX_M3], &remote->pidMotorParam);
    PID_SetParam(&remote->pidMotor[REMOTE_INDEX_M4], &remote->pidMotorParam);
    float vO1 = PID_Control(&remote->pidMotor[REMOTE_INDEX_M1], deltaTime);
    float vO2 = PID_Control(&remote->pidMotor[REMOTE_INDEX_M2], deltaTime);
    float vO3 = PID_Control(&remote->pidMotor[REMOTE_INDEX_M3], deltaTime);
    float vO4 = PID_Control(&remote->pidMotor[REMOTE_INDEX_M4], deltaTime);
    
    /* 打滑检测计算 */
    SlipCalc(remote, sT, vA1, vA2, vA3, vA4, vO1, vO2, vO3, vO4);
    
    /* 使用PID控制器进行输出 */
    RemoteControl_MotorSetPWM(remote, REMOTE_INDEX_M1, vO1);
    RemoteControl_MotorSetPWM(remote, REMOTE_INDEX_M2, vO2);
    RemoteControl_MotorSetPWM(remote, REMOTE_INDEX_M3, vO3);
    RemoteControl_MotorSetPWM(remote, REMOTE_INDEX_M4, vO4);
}

/**
 * @brief  更新位置和偏航角信息
 * @param  remote 遥控控制结构体指针
 * @retval 无
 */
void RemoteControl_UpdateLocation(RemoteControl_T *remote)
{
    if (remote->useIntervalControl)
    {
        remote->carPitch = g_IMU.Pitch;
        remote->carRoll = g_IMU.Roll;
        remote->carYaw = g_IMU.Yaw - g_IMU.StartAngleZ;
        remote->carLocationX = g_IMU.LocationX;
        remote->carLocationY = g_IMU.LocationY;
    }
}

/**
 * @brief  初始化遥控控制结构体
 * @param  remote 遥控控制结构体指针
 * @retval 无
 */
void RemoteControl_Init(RemoteControl_T *remote)
{
    /* 初始化时间戳 */
    remote->lastUpdateTick = Timer_GetTicks();

    /* 初始化目标速度 */
    remote->actualSpeedX = remote->targetSpeedX = 0.0f;
    remote->actualSpeedT = remote->targetSpeedT = 0.0f;

    /* 清除PID控制器 */
    PID_Clear(&remote->pidSpeedX);
    PID_Clear(&remote->pidSpeedT);
    PID_Clear(&remote->pidYaw);
    PID_Clear(&remote->pidMotor[REMOTE_INDEX_M1]);
    PID_Clear(&remote->pidMotor[REMOTE_INDEX_M2]);
    PID_Clear(&remote->pidMotor[REMOTE_INDEX_M3]);
    PID_Clear(&remote->pidMotor[REMOTE_INDEX_M4]);
    
    /* 设置为速度模式 */
    remote->pidYaw.ZeroLimit = 180;
    remote->currentState = REMOTE_STATE_SPEED;
    Encoder_Clear();
    
    /* 设置初始偏航角 */
    g_IMU.StartAngleZ = g_IMU.Yaw;
}
