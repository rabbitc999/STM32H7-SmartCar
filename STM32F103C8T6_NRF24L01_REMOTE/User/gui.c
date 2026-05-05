#include "bsp_system.h"
#include "gui.h"
#include <stdio.h>
#include <math.h>

/* 全局变量定义 */
GuiScreen_T g_CurrentScreen = GUI_SCREEN_MAIN;
GuiData_T g_GuiData = { 0 };
struct tm utcTime;

/* 全局字符串定义 */
const char *carStateStr[] = { "停止", "遥控", "避障", "巡线" };
const char *modeStr[] = { "舵机", "灯光", "速度", "未知" };

/* 全局字符串定义 */
const char *carStateStrEn[] = { "Stop", "Remote", "Avoidance", "Line" };
const char *modeStrEn[] = { "Servo", "Light", "Speed", "Unknow" };

// 3S锂电池电压-SOC特征表（可根据电芯手册/实测校准）
typedef struct tagBatterySOC_Table
{
    float voltage;  // 电池电压（V）
    uint8_t soc;    // 剩余电量（%）
} BatterySOC_Table;

BatterySOC_Table SOC_Table[] =
{
    { 12.30f, 100 },  // 满电
    { 12.00f, 90 },
    { 11.85f, 80 },
    { 11.70f, 70 },
    { 11.50f, 60 },
    { 11.40f, 50 },
    { 11.25f, 30 },
    { 11.10f, 20 },  // 标称11.1V对应20% SOC
    { 10.80f, 10 },
    { 10.50f, 0 }    // 欠压截止
};

#define SOC_TABLE_LEN            (sizeof(SOC_Table) / sizeof(BatterySOC_Table))
#define LIMIT(x, new_data, arr)  x = ((new_data) >= (sizeof(arr) / sizeof(arr[0])) ? (x) : (new_data))
#define MIN(a, b)                ((a) < (b) ? (a) : (b))
#define ABS(a)                   ((a) < 0 ? -(a) : (a))
#define BLACK(x, exp)            (((x) / (exp) % 10 == 0) ? ' ' : ((x) / (exp) % 10 + '0'))

/**
 * @brief 根据电压计算SOC（电池电量百分比）
 * @param voltage 电池电压
 * @return 电池电压百分比
 */
uint8_t Battery_GetPercent(float voltage)
{
    // 边界处理：超过满电/低于欠压
    if (voltage >= SOC_Table[0].voltage) return 100;
    if (voltage <= SOC_Table[SOC_TABLE_LEN - 1].voltage) return 0;

    // 查找电压所在区间，线性插值计算SOC
    for (uint8_t i = 0; i < SOC_TABLE_LEN - 1; i++)
    {
        if (voltage >= SOC_Table[i + 1].voltage && voltage <= SOC_Table[i].voltage)
        {
            // 线性插值公式：SOC = SOC1 + (V-V1)*(SOC0-SOC1)/(V0-V1)
            float delta_v = SOC_Table[i].voltage - SOC_Table[i + 1].voltage;
            float delta_soc = SOC_Table[i].soc - SOC_Table[i + 1].soc;
            float soc = SOC_Table[i + 1].soc + (voltage - SOC_Table[i + 1].voltage) * delta_soc / delta_v;
            return (uint8_t)soc;
        }
    }
    return 0;
}

/**
 * @brief  GUI初始化
 * @param  无
 * @retval 无
 */
void GUI_Init(void)
{
    /* 初始化OLED */
    OLED_Init();
    OLED_Clear();
}

/**
 * @brief  解析NRF24L01接收数据到GUI结构体
 * @param  rxPacket: 接收数据包
 * @retval 无
 */
void GUI_UpdateData(uint8_t *rxPacket)
{
    /* 基础状态信息 */
    g_GuiData.lightBrightness = rxPacket[0];
    
    /* 从sendFlag中提取模式状态 */
    uint8_t sendFlag = rxPacket[1];
    
    /* 逐个提取所有标志位 */
    g_GuiData.setMode = sendFlag & 0x03;                  // 位0-1: 设置模式
    g_GuiData.carState = (sendFlag >> 2) & 0x03;          // 位2-3: 小车状态
    g_GuiData.conditionBeep = (sendFlag >> 3) & 0x01;     // 位4: 条件域蜂鸣标志
    g_GuiData.conditionCancel = (sendFlag >> 4) & 0x01;   // 位5: 条件域报警取消标志
    g_GuiData.imuStatic = (sendFlag >> 5) & 0x01;         // 位6: IMU静止标志
    g_GuiData.servoControl = (sendFlag >> 6) & 0x03;      // 位7-8: 舵机控制标志
    
    /* 传感器数据 */
    g_GuiData.batteryVoltage = rxPacket[3] * 24.0f / 255.0f;  // 电池电压转换
    
    /* 舵机角度数据 */
    g_GuiData.servoA = (float)*(int16_t *)&rxPacket[4] / 32767.0f * 180.0f;
    g_GuiData.servoB = (float)*(int16_t *)&rxPacket[6] / 32767.0f * 180.0f;
    
    /* IMU姿态数据 */
    g_GuiData.yaw = (float)*(int16_t *)&rxPacket[8] / 32767.0f * 180.0f;
    g_GuiData.pitch = (float)*(int16_t *)&rxPacket[10] / 32767.0f * 90.0f;
    g_GuiData.roll = (float)*(int16_t *)&rxPacket[12] / 32767.0f * 180.0f;
    
    /* 速度数据 */
    g_GuiData.speedT = (float)*(int16_t *)&rxPacket[14] / 32767.0f * 300.0f;
    g_GuiData.speedX = (float)*(int16_t *)&rxPacket[16] / 32767.0f * 1.0f;
    
    /* 位置数据 */
    g_GuiData.poseX = *(float*)&rxPacket[18];
    g_GuiData.poseY = *(float*)&rxPacket[22];
    
    /* 时间戳 */
    g_GuiData.timestamp = *(uint32_t *)&rxPacket[26];
    
    /* 超声波距离数据 */
    g_GuiData.frontUltraSonicDistance = rxPacket[30] * 300.0f / 255.0f;
    g_GuiData.backUltraSonicDistance = rxPacket[31] * 300.0f / 255.0f;
    
    /* 时间同步 */
    if (g_GuiData.timestamp > 1768732100) /* 2000-01-01 UTC */
    {
        SoftRTC_SetTimestamp(g_GuiData.timestamp);
    }
}

/**
 * @brief  时间戳转换为UTC时间
 * @param  timestamp: 时间戳
 * @param  tmStruct: 时间结构体
 * @retval 无
 */
void GUI_ConvertTimestamp(time_t timestamp, struct tm *tmStruct)
{
    if (tmStruct != NULL)
    {
        *tmStruct = *gmtime(&timestamp);  // 转换为UTC时间
    }
}


void GUI_ShowBatteryPencent(void)
{
    /* 电池电量 */
    static uint8_t lastBatteryPencent = 100;
    uint8_t batteryPencent = Battery_GetPercent(g_GuiData.batteryVoltage);
    
    if (ABS(batteryPencent - lastBatteryPencent) < 10)
    {
        batteryPencent = MIN(lastBatteryPencent, batteryPencent);
    }
    lastBatteryPencent = batteryPencent;
    
    /* 显示数字 */
    if (batteryPencent > 99) { batteryPencent = 99; }
    OLED_ShowChar(88, 0, BLACK(batteryPencent, 10), OLED_8X16);
    OLED_ShowChar(96, 0, batteryPencent % 10 + '0', OLED_8X16);
    OLED_ShowString(104, 0, "%", OLED_8X16);
    
    /* 显示图标 */
    if (batteryPencent > 90)
    {
        OLED_ShowString(112, 0, "\xFF\xFA", OLED_8X16);
    }
    else if (batteryPencent > 80)
    {
        OLED_ShowString(112, 0, "\xFF\xFB", OLED_8X16);
    }
    else if (batteryPencent > 60)
    {
        OLED_ShowString(112, 0, "\xFF\xFC", OLED_8X16);
    }
    else if (batteryPencent > 50)
    {
        OLED_ShowString(112, 0, "\xFF\xFD", OLED_8X16);
    }
    else if (batteryPencent > 20)
    {
        OLED_ShowString(112, 0, "\xFF\xFE", OLED_8X16);
    }
    else
    {
        OLED_ShowString(112, 0, "\xFF\xFF", OLED_8X16);
    }
}

/**
 * @brief  显示主界面
 * @param  无
 * @retval 无
 */
static void GUI_DisplayMainScreen(void)
{
    /* 清空OLED缓存 */
    OLED_Clear();

    /* 标题 */
    OLED_ShowString(20, 0, "主界面", OLED_8X16);
    GUI_ShowBatteryPencent();
    OLED_ReverseArea(0, 0, 128, 16);
    
    /* 时间显示 */
    SoftRTC_ReadTime();
    OLED_ShowString(0, 16, "    -  -     :  ", OLED_8X16);
    OLED_ShowNum(0, 16, SoftRTC_Time[0], 4, OLED_8X16);
    OLED_ShowNum(40, 16, SoftRTC_Time[1], 2, OLED_8X16);
    OLED_ShowNum(64, 16, SoftRTC_Time[2], 2, OLED_8X16);
    OLED_ShowNum(88, 16, SoftRTC_Time[3], 2, OLED_8X16);
    OLED_ShowNum(112, 16, SoftRTC_Time[4], 2, OLED_8X16);

    /* 小车状态 */
    OLED_ShowString(0, 32, "状态: ", OLED_8X16);
    OLED_ShowString(48, 32, (char*)carStateStr[g_GuiData.carState], OLED_8X16);

    /* 控制模式 */
    OLED_ShowString(0, 48, "设置: ", OLED_8X16);
    OLED_ShowString(48, 48, (char*)modeStr[g_GuiData.setMode], OLED_8X16);
    
    /* 显示控制量 */
    if (g_GuiData.setMode == NRF24L01_SET_MODE_SERVO)
    {
        OLED_ShowString(80, 48, "A=", OLED_6X8);
        OLED_ShowString(80, 56, "B=", OLED_6X8);
        
        OLED_ShowFloatNum(92, 48, g_GuiData.servoA - 90, 3, 1, OLED_6X8);
        OLED_ShowFloatNum(92, 56, g_GuiData.servoB, 3, 1, OLED_6X8);
    }
    else if (g_GuiData.setMode == NRF24L01_SET_MODE_LIGHT)
    {
        OLED_ShowString(80, 48, "F=   %", OLED_6X8);
        OLED_ShowNum(92, 48, g_GuiData.lightBrightness, 3, OLED_6X8);
    }
    else
    {
        OLED_ShowString(80, 48, "X=", OLED_6X8);
        OLED_ShowString(80, 56, "T=", OLED_6X8);
        OLED_ShowFloatNum(92, 48, g_GuiData.speedT, 3, 1, OLED_6X8);
        OLED_ShowFloatNum(92, 56, g_GuiData.speedX, 1, 3, OLED_6X8);
    }
}

/**
 * @brief  显示遥控界面
 * @param  无
 * @retval 无
 */
static void GUI_DisplayRemoteScreen(void)
{
    /* 清空OLED缓存 */
    OLED_Clear();

    /* 标题 */
    OLED_ShowString(12, 0, "位置姿态", OLED_8X16);
    GUI_ShowBatteryPencent();
    OLED_ReverseArea(0, 0, 128, 16);

    /* 小车状态 */
    OLED_ShowString(0, 18, "State:", OLED_6X8);
    OLED_ShowString(36, 18, (char*)carStateStrEn[g_GuiData.carState], OLED_6X8);

    /* 分割线 */
    OLED_DrawLine(0, 28, 128, 28);
    
    /* 时间显示 */
    SoftRTC_ReadTime();
    OLED_ShowString(0, 32, "    -  -     :  :  ", OLED_6X8);
    OLED_ShowNum(0, 32, SoftRTC_Time[0], 4, OLED_6X8);
    OLED_ShowNum(30, 32, SoftRTC_Time[1], 2, OLED_6X8);
    OLED_ShowNum(48, 32, SoftRTC_Time[2], 2, OLED_6X8);
    OLED_ShowNum(66, 32, SoftRTC_Time[3], 2, OLED_6X8);
    OLED_ShowNum(84, 32, SoftRTC_Time[4], 2, OLED_6X8);
    OLED_ShowNum(102, 32, SoftRTC_Time[5], 2, OLED_6X8);

    /* 姿态信息 */
    OLED_ShowString(0, 40, "Pitch=", OLED_6X8);
    OLED_ShowSignedNum(36, 40, g_GuiData.pitch, 2, OLED_6X8);
    OLED_ShowString(60, 40, "Roll=", OLED_6X8);
    OLED_ShowSignedNum(90, 40, g_GuiData.roll, 3, OLED_6X8);
    OLED_ShowString(0, 48, "Yaw=", OLED_6X8);
    OLED_ShowFloatNum(24, 48, g_GuiData.yaw, 3, 1, OLED_6X8);
    OLED_ShowString(64, 48, "(deg)", OLED_6X8);

    /* 位置信息 */
    OLED_ShowString(0, 56, "X=", OLED_6X8);
    OLED_ShowFloatNum(12, 56, g_GuiData.poseX, 2, 2, OLED_6X8);
    OLED_ShowString(60, 56, "Y=", OLED_6X8);
    OLED_ShowFloatNum(72, 56, g_GuiData.poseY, 2, 2, OLED_6X8);
    OLED_ShowString(110, 56, "(m)", OLED_6X8);
}

/**
 * @brief  显示当前界面
 * @param  无
 * @retval 无
 */
void GUI_Display(void)
{
    switch (g_CurrentScreen)
    {
    case GUI_SCREEN_MAIN:
        GUI_DisplayMainScreen();
        break;
    case GUI_SCREEN_REMOTE:
        GUI_DisplayRemoteScreen();
        break;
    default:
        break;
    }
    
    OLED_Update();  // 刷新显示
}
