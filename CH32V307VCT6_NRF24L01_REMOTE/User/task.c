/*
 * task.c
 *
 *  Created on: 2026年5月5日
 *      Author: rabbitc
 */

#include "bsp_system.h"
#include "task.h"
#include "gui.h"

uint8_t g_Task1_ActionFlag = 0;    // 任务1运行标志（GUI显示）
uint8_t g_Task2_ActionFlag = 0;    // 任务2运行标志（数据采集和处理）
uint32_t g_DeltaTick = 0;          // 定时器中断计数器，用于计算IMU执行间隔
int8_t g_HorizontalControl = 0;    // 水平控制值
int8_t g_VerticalControl = 0;      // 垂直控制值
float g_RemoteBatteryVoltage = 0;  // 遥控器电池电压

#define IMU_DEAD 10  // IMU的角度死区

/**
 * @brief DataProcess。
 * @param Value 输入参数。
 * @return 函数执行结果。
 */
int8_t DataProcess(float Value);
/**
 * @brief Task1Action。
 * @return 无返回值
 */
void Task1_Action(void);
/**
 * @brief Task2Action。
 * @return 无返回值
 */
void Task2_Action(void);

/**
 * @brief 按键事件标志（位域）
 * @details 定义按键可能产生的各种事件，使用位域方式以便组合检测
 */
typedef enum __KeyEvent_T
{
    KEY_EVENT_NONE = 0x00,         /* 无事件 */
    KEY_EVENT_CLICK = 0x01,        /* 单击事件 */
    KEY_EVENT_DOUBLE_CLICK = 0x02, /* 双击事件 */
    KEY_EVENT_LONG_PRESS = 0x04,   /* 长按事件 */
    KEY_EVENT_REPEAT = 0x08,       /* 连击事件 */
} KeyEvent_T;

/**
 * @brief 任务1的执行函数，负责GUI显示
 */
void Task1_Action(void)
{
    static uint8_t Counter = 0;

    // 控制LED1闪烁频率
    if (Counter++ > 10)
    {
        Counter = 0;
        LED1_TOGGLE();
    }

    // 1. GUI显示
    GUI_Display();

    // 2. 读取NRF24L01的数据信息
    if (NRF24L01_Receive())
    {
        GUI_UpdateData(NRF24L01_RxPacket);
    }

    // 3. 电压小于10%时，蜂鸣器报警
    if (g_RemoteBatteryVoltage < 3.3f)  // 这里的3.3V是根据实际电池规格和分压电路设计来定的，确保在电池电压过低时能够及时报警
    {
        Beep_Play(100, 400, 1);  // 蜂鸣器响3次，每次响100ms，间隔100ms
    }

    // 4. 构造发送数据
    int8_t S1_DELTA = 0;
    int8_t S2_DELTA = 0;
    int8_t L1_DELTA = 0;  // 远光灯
    int8_t L2_DELTA = 0;  // 近光灯
    int8_t SX_DELTA = 0;  // 速度X
    int8_t ST_DELTA = 0;  // 转动角度
    int8_t REMOTE_MODE = 0;
    int8_t KEY_EV_MODE = KEY_EVENT_NONE;
    int8_t KEY_EV_ENTER = KEY_EVENT_NONE;
    int8_t KEY_EV_UP = KEY_EVENT_NONE;
    int8_t KEY_EV_DOWN = KEY_EVENT_NONE;
    int8_t CAR_AUTO = 0;

    // 按键事件检测
    if (Key_Check(KEY_REM_ENTER, KEY_SINGLE)) { KEY_EV_ENTER |= KEY_EVENT_CLICK; }
    if (Key_Check(KEY_REM_ENTER, KEY_DOUBLE)) { KEY_EV_ENTER |= KEY_EVENT_DOUBLE_CLICK; }
    if (Key_Check(KEY_REM_ENTER, KEY_LONG)) { KEY_EV_ENTER |= KEY_EVENT_LONG_PRESS; }
    if (Key_Check(KEY_REM_ENTER, KEY_REPEAT)) { KEY_EV_ENTER |= KEY_REPEAT; }

    if (Key_Check(KEY_REM_UP, KEY_SINGLE)) { KEY_EV_UP |= KEY_EVENT_CLICK; }
    if (Key_Check(KEY_REM_UP, KEY_DOUBLE)) { KEY_EV_UP |= KEY_EVENT_DOUBLE_CLICK; }
    if (Key_Check(KEY_REM_UP, KEY_LONG)) { KEY_EV_UP |= KEY_EVENT_LONG_PRESS; }
    if (Key_Check(KEY_REM_UP, KEY_REPEAT)) { KEY_EV_UP |= KEY_REPEAT; }

    if (Key_Check(KEY_REM_DOWN, KEY_SINGLE)) { KEY_EV_DOWN |= KEY_EVENT_CLICK; }
    if (Key_Check(KEY_REM_DOWN, KEY_DOUBLE)) { KEY_EV_DOWN |= KEY_EVENT_DOUBLE_CLICK; }
    if (Key_Check(KEY_REM_DOWN, KEY_LONG)) { KEY_EV_DOWN |= KEY_EVENT_LONG_PRESS; }
    if (Key_Check(KEY_REM_DOWN, KEY_REPEAT)) { KEY_EV_DOWN |= KEY_REPEAT; }

    if (Key_Check(KEY_REM_MODE, KEY_SINGLE)) { KEY_EV_MODE |= KEY_EVENT_CLICK; }
    if (Key_Check(KEY_REM_MODE, KEY_DOUBLE)) { KEY_EV_MODE |= KEY_EVENT_DOUBLE_CLICK; }
    if (Key_Check(KEY_REM_MODE, KEY_LONG)) { KEY_EV_MODE |= KEY_EVENT_LONG_PRESS; }
    if (Key_Check(KEY_REM_MODE, KEY_REPEAT)) { KEY_EV_MODE |= KEY_REPEAT; }

    // 控制量设置
    if (g_GuiData.setMode == NRF24L01_SET_MODE_SERVO)
    {
        if (g_GuiData.useImuSet)
        {
            S1_DELTA = g_VerticalControl;    // 垂直控制
            S2_DELTA = g_HorizontalControl;  // 水平控制
        }

        if (Key_Check(KEY_VAL1_UP, KEY_SINGLE)) { S1_DELTA += 100; }
        if (Key_Check(KEY_VAL1_DOWN, KEY_SINGLE)) { S1_DELTA -= 100; }
        if (Key_Check(KEY_VAL2_UP, KEY_SINGLE)) { S2_DELTA += 100; }
        if (Key_Check(KEY_VAL2_DOWN, KEY_SINGLE)) { S2_DELTA -= 100; }

        if (Key_Check(KEY_VAL1_UP, KEY_REPEAT)) { S1_DELTA += 100; }
        if (Key_Check(KEY_VAL1_DOWN, KEY_REPEAT)) { S1_DELTA -= 100; }
        if (Key_Check(KEY_VAL2_UP, KEY_REPEAT)) { S2_DELTA += 100; }
        if (Key_Check(KEY_VAL2_DOWN, KEY_REPEAT)) { S2_DELTA -= 100; }
    }
    if (g_GuiData.setMode == NRF24L01_SET_MODE_LIGHT)
    {
        if (g_GuiData.useImuSet)
        {
            L1_DELTA = g_VerticalControl;    // 垂直控制
            L2_DELTA = g_HorizontalControl;  // 水平控制
        }

        if (Key_Check(KEY_VAL1_UP, KEY_SINGLE)) { L1_DELTA += 100; }
        if (Key_Check(KEY_VAL1_DOWN, KEY_SINGLE)) { L1_DELTA -= 100; }
        if (Key_Check(KEY_VAL2_UP, KEY_SINGLE)) { L2_DELTA += 100; }
        if (Key_Check(KEY_VAL2_DOWN, KEY_SINGLE)) { L2_DELTA -= 100; }

        if (Key_Check(KEY_VAL1_UP, KEY_REPEAT)) { L1_DELTA += 100; }
        if (Key_Check(KEY_VAL1_DOWN, KEY_REPEAT)) { L1_DELTA -= 100; }
        if (Key_Check(KEY_VAL2_UP, KEY_REPEAT)) { L2_DELTA += 100; }
        if (Key_Check(KEY_VAL2_DOWN, KEY_REPEAT)) { L2_DELTA -= 100; }
    }
    if (g_GuiData.setMode == NRF24L01_SET_MODE_SPEED)
    {
        if (g_GuiData.useImuSet)
        {
            ST_DELTA = g_HorizontalControl;  // 水平控制
            SX_DELTA = g_VerticalControl;    // 垂直控制
        }

        if (Key_Check(KEY_VAL1_UP, KEY_SINGLE)) { ST_DELTA += 100; }
        if (Key_Check(KEY_VAL1_DOWN, KEY_SINGLE)) { ST_DELTA -= 100; }
        if (Key_Check(KEY_VAL2_UP, KEY_SINGLE)) { SX_DELTA += 100; }
        if (Key_Check(KEY_VAL2_DOWN, KEY_SINGLE)) { SX_DELTA -= 100; }

        if (Key_Check(KEY_VAL1_UP, KEY_REPEAT)) { ST_DELTA += 100; }
        if (Key_Check(KEY_VAL1_DOWN, KEY_REPEAT)) { ST_DELTA -= 100; }
        if (Key_Check(KEY_VAL2_UP, KEY_REPEAT)) { SX_DELTA += 100; }
        if (Key_Check(KEY_VAL2_DOWN, KEY_REPEAT)) { SX_DELTA -= 100; }
    }

    if (Key_Check(KEY_CAR_MODE, KEY_SINGLE)) { REMOTE_MODE = 1; }
    if (Key_Check(KEY_CAR_AUTO_FORWARD, KEY_SINGLE)) { CAR_AUTO = 1; }

    // 构造数据包
    // 固定 0xAA 包头 + 0x55 包尾，接收端据此校验帧完整性，丢弃串扰或半帧
    NRF24L01_TxPacket[0] = 0xAA;  // 包头
    NRF24L01_TxPacket[1] = S1_DELTA;
    NRF24L01_TxPacket[2] = S2_DELTA;
    NRF24L01_TxPacket[3] = L1_DELTA;
    NRF24L01_TxPacket[4] = L2_DELTA;
    NRF24L01_TxPacket[5] = SX_DELTA;
    NRF24L01_TxPacket[6] = ST_DELTA;
    NRF24L01_TxPacket[7] = REMOTE_MODE;
    NRF24L01_TxPacket[8] = KEY_EV_MODE;
    NRF24L01_TxPacket[9] = KEY_EV_ENTER;
    NRF24L01_TxPacket[10] = KEY_EV_UP;
    NRF24L01_TxPacket[11] = KEY_EV_DOWN;
    NRF24L01_TxPacket[12] = CAR_AUTO;
    NRF24L01_TxPacket[13] = 0x55;  // 包尾

    NRF24L01_Send();
}

/**
 * @brief 任务2的执行函数，负责数据采集和处理
 */
void Task2_Action(void)
{
    static uint8_t Counter = 0;
    static float Pitch, Roll, Beta = 0.1;

    // 控制LED2闪烁频率
    if (Counter++ > 100)
    {
        Counter = 0;
        LED2_TOGGLE();
    }

    // 1. IMU获取数据
    ICM42688_GetData();

    // 互补滤波法计算姿态角度float finalControlValue = 0.0f; // 最终输出的控制量
    const float Z_THRESHOLD = 0.3f;  // Z轴阈值，可根据实际手感微调（0.3g 约等于设备倾斜70度以上）

    float PitchAcc = atan2(g_ImuDevice.accelX, g_ImuDevice.accelZ) / M_PI * 180;
    float RollAcc = atan2(g_ImuDevice.accelY, g_ImuDevice.accelZ) / M_PI * 180;

    // 1. 判断 Z 轴是否接近 0 或为负数（即设备处于接近垂直或倒置的状态）
    if (g_ImuDevice.accelZ < Z_THRESHOLD)
    {
        // 获取 X 和 Y 的绝对值
        float absAccelX = fabs(g_ImuDevice.accelX);
        float absAccelY = fabs(g_ImuDevice.accelY);

        // 2. 比较绝对值，哪个大就以哪个轴为主要方向
        if (absAccelX > absAccelY)
        {
            // X轴为主导，以 X 轴计算控制量
            // 这里直接输出角度，或者你也可以直接用 g_ImuDevice.accelX 原始值
            PitchAcc = 90;
            RollAcc = 0;
        }
        else
        {
            // Y轴为主导，以 Y 轴计算控制量
            PitchAcc = 0;
            RollAcc = 90;
        }
    }
    else
    {
        float PitchGyro = Pitch + g_ImuDevice.gyroX * g_ImuDevice.gyroInv * g_DeltaTick / 1000;
        float RollGyro = Roll + g_ImuDevice.gyroY * g_ImuDevice.gyroInv * g_DeltaTick / 1000;

        Pitch = Beta * PitchAcc + (1 - Beta) * PitchGyro;
        Roll = Beta * RollAcc + (1 - Beta) * RollGyro;
    }

    g_DeltaTick = 0;

    // 2. 数据处理（死区处理）
    g_HorizontalControl = DataProcess(Roll);
    g_VerticalControl = DataProcess(Pitch);

    // 3. 获取遥控器电池电压
    float bat = Battery_GetVal();
    if (bat > 1.0f) { g_RemoteBatteryVoltage = bat; }
}

/* 陀螺仪数据处理函数 */
/**
 * @brief DataProcess。
 * @param Value 输入参数。
 * @return 函数执行结果。
 */
int8_t DataProcess(float Value)
{
    /* 设定一个死区区间，确保IMU水平时值为0 */
    /* 调整后，范围：-(90-AD_DEAD) ~ 90-AD_DEAD */
    if (Value > IMU_DEAD)
    {
        Value -= IMU_DEAD;
    }
    else if (Value < -IMU_DEAD)
    {
        Value += IMU_DEAD;
    }
    else
    {
        Value = 0;
    }

    /*对值进行缩放，得到最终摇杆数据*/
    /*缩放后，范围：-100 ~ 100*/
    Value = Value * 101.0f / (90.0f - IMU_DEAD);

    return Value;
}

/**
 * @brief 任务循环。
 * @return 无返回值
 */
void Task_Loop(void)
{
    if (g_Task1_ActionFlag)
    {
        Task1_Action();
        g_Task1_ActionFlag = 0;
    }
    if (g_Task2_ActionFlag)
    {
        Task2_Action();
        g_Task2_ActionFlag = 0;
    }
}

// 定时器中断服务函数
/**
 * @brief 任务 Tick。
 * @return 无返回值
 */
void Task_Tick(void)
{
    static uint16_t Task1_Counter = 0, Task2_Counter = 0, RTC_Counter = 0;

    // 根据计数器设置任务标志位，控制任务执行频率
    if (++Task1_Counter >= 200)
    {
        g_Task1_ActionFlag = 1;
        Task1_Counter = 0;
    }
    if (++Task2_Counter >= 10)
    {
        g_Task2_ActionFlag = 1;
        Task2_Counter = 0;
    }
    if (++RTC_Counter >= 1000)
    {
        g_GuiData.timestamp++;
        RTC_Counter = 0;
    }

    // 时间增加一定的数值
    g_DeltaTick++;

    // 按键更新扫描
    Key_Tick();

    // 蜂鸣器更新扫描
    Beep_Tick();
}
