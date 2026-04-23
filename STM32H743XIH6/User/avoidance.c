#include "avoidance.h"
#include "fast_math.h"

extern LidarDataList_T g_LidarDataList;
extern volatile float g_FrontUltraSonicDistance;  // 假设前方超声波距离全局变量

#define LIMIT(x, Min, Max) ((x) > (Max) ? (Max) : ((x) < (Min) ? (Min) : (x)))
#define SGN(x)             ((x) > AVOIDANCE_MIN_EPS ? (1) : ((x) < AVOIDANCE_MIN_EPS ? (-1) : (0)))

/**
 * @brief  判断角度是否在前方避障范围内
 * @param  angle 角度（0-360度）
 * @param  frontAngleRange 前方角度范围（总宽度）
 * @return 1表示在前方范围内，0表示不在
 */
static uint8_t IsAngleInFrontRange(float angle, float frontAngleRange)
{
    float halfRange = frontAngleRange;
    
    // 将角度规范化到[-180, 180]范围，0度为正前方
    float normalizedAngle = angle;
    if (normalizedAngle > 180.0f)
    {
        normalizedAngle -= 360.0f;  // 转换为负角度（左侧角度）
    }
    
    // 检查是否在[-halfRange, halfRange]范围内
    return (normalizedAngle >= -halfRange && normalizedAngle <= halfRange);
}

/**
 * @brief  避障模块初始化
 * @param  avoidance 避障模块结构体指针
 * @param  remote 遥控模块指针
 */
void Avoidance_Init(Avoidance_T *avoidance, RemoteControl_T *remote)
{
    avoidance->baseRemote = remote;
    
    /* 初始化中值滤波器 */
    MedianFilt_Init(&g_Car.avoidance.filtSpeedT, REMOTE_MID_FILT_SIZE);
}

/**
 * @brief  处理后退时的偏航角修正
 * @param  avoidance 避障模块结构体指针
 */
static void HandleReverseYawCorrection(Avoidance_T *avoidance)
{
    // 检测速度方向变化
    if (avoidance->ctrlSpeedX < 0 && !avoidance->isReversed)
    {
        // 从前进切换到后退：偏航角+180度
        RemoteControl_SetTurn(avoidance->baseRemote, 180.0f);
        avoidance->isReversed = 1;
    }
    else if (avoidance->ctrlSpeedX > 0 && avoidance->isReversed)
    {
        // 从后退切换到前进：恢复原始偏航角
        RemoteControl_SetTurn(avoidance->baseRemote, 180.0f);
        avoidance->isReversed = 0;
    }
}

/**
 * @brief  超声波障碍物检测
 * @param  avoidance 避障模块结构体指针
 * @note   在避障中调用此函数，传入超声波测量值
 */
static void UltraSonicCheck(Avoidance_T *avoidance)
{
    // 仅在运行且距离小于阈值时触发避障
    if (fabsf(avoidance->ctrlSpeedX) > AVOIDANCE_MIN_EPS && g_FrontUltraSonicDistance < avoidance->ultraSonicThreshold)
    {
        // 超声波检测到低矮障碍物，强制触发避障程序
        avoidance->isUltraSonicTrigger = 1;
    }
    else
    {
        avoidance->isUltraSonicTrigger = 0;
    }
}

/**
 * @brief  避障模块主循环处理
 * @param  avoidance 避障模块结构体指针
 */
void Avoidance_Tick(Avoidance_T *avoidance)
{
    /* 初始化障碍物检测计数器 */
    uint16_t leftObstacleCount = 0;   // 左侧障碍物数量
    uint16_t rightObstacleCount = 0;  // 右侧障碍物数量
    uint8_t obstacleDetected = 0;     // 是否检测到障碍物
    
    /* 判断数据合法性 */
    if (avoidance->baseRemote == NULL) { return; }
    
    /* 如果小车正在转弯，则忽略处理 */
    if (RemoteControl_IsTurnState(avoidance->baseRemote)) { return; }

    /* 处理后退时的偏航角修正 */
    HandleReverseYawCorrection(avoidance);
    UltraSonicCheck(avoidance);
    
    /* 如果超声波被触发，则添加默认的障碍物，默认向左转 */
    if (avoidance->isUltraSonicTrigger)
    {
        obstacleDetected = 1; 
    }
    
    /* 如果激光雷达数据无效，跳过处理 */
    else if (g_LidarDataList.count == 0 || g_LidarDataList.count > PACKET_LIDAR_MAX_SAMPLES) 
    { 
        avoidance->baseRemote->targetSpeedX = fabsf(avoidance->ctrlSpeedX);
        avoidance->baseRemote->targetSpeedT = avoidance->ctrlSpeedT;
        return; 
    }

    /* 遍历所有激光雷达点 */
    for (uint16_t i = 0; i < g_LidarDataList.count; i++)
    {
        float angle = g_LidarDataList.buffer[i].angle;
        float distance = g_LidarDataList.buffer[i].distance;
        
        // 只处理前方指定角度范围内的点，并过滤无效距离（小于150mm的点认为是噪声）
        if (!IsAngleInFrontRange(angle, avoidance->frontAngleRange) || distance < 150.0f)
        {
            continue;  // 非前方范围的数据直接舍弃
        }
        
        // 检测障碍物：距离小于阈值
        if (distance  < avoidance->obstacleDistanceThreshold)
        {
            obstacleDetected = 1;
            
            // 判断障碍物在左还是右
            // 根据LIDAR坐标系：角度在(0, 180)为右侧，(180, 360)为左侧
            if (angle > 0.0f && angle < 180.0f)
            {
                rightObstacleCount++;  // 右侧障碍物
            }
            else
            {
                leftObstacleCount++;   // 左侧障碍物
            }
        }
    }

    /* 根据检测结果控制小车运动 */
    if (obstacleDetected)
    {
        // 默认情况：左右都有障碍或只有中央障碍，优先向左转
        float turnDirection = 1.0f;
        
        // 如果有障碍，向障碍物少的一侧转
        if (leftObstacleCount > 0 || rightObstacleCount > 0)
        {
            turnDirection = (leftObstacleCount > rightObstacleCount) ? 1.0f : -1.0f;
        }
        
        // 设置转向速度
        const float beta = 0.1f;   /* 变化率 */
        float nextSpeedT = turnDirection * avoidance->ctrlSpeedTGain * avoidance->baseRemote->remoteMaxSpeedT;
        avoidance->baseRemote->targetSpeedT = beta * nextSpeedT + (1 - beta) * avoidance->baseRemote->targetSpeedT;
        
        // 避障时不运动
        avoidance->baseRemote->targetSpeedX = 0;
    }
    else
    {
        // ---- 前方没有障碍物，正常前进/后退 ----
        avoidance->ctrlSpeedX = LIMIT(avoidance->ctrlSpeedX, -avoidance->baseRemote->remoteMaxSpeedX, avoidance->baseRemote->remoteMaxSpeedX);
        avoidance->ctrlSpeedT = LIMIT(avoidance->ctrlSpeedT, -avoidance->baseRemote->remoteMaxSpeedT, avoidance->baseRemote->remoteMaxSpeedT);
        avoidance->baseRemote->targetSpeedX = fabsf(avoidance->ctrlSpeedX) - avoidance->minSpeedX > AVOIDANCE_MIN_EPS ? fabsf(avoidance->ctrlSpeedX) : avoidance->minSpeedX;
        avoidance->baseRemote->targetSpeedT = fabsf(avoidance->ctrlSpeedT) - avoidance->minSpeedT > AVOIDANCE_MIN_EPS ? avoidance->ctrlSpeedT : SGN(avoidance->ctrlSpeedT) * avoidance->minSpeedT;
    }
}
