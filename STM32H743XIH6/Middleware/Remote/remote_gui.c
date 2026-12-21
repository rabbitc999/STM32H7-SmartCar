#include "bsp_system.h"
#include "remote_gui.h"
#include "wireless_task.h"
#include <stdio.h>
#include <math.h>

/* 全局变量定义 */
struct tm utcTime;

/* 全局字符串定义 */
const char *carStateStr[] = { "停止", "遥控", "避障", "巡线" };
const char *modeStr[] = { "舵机", "灯光", "速度", "未知" };

/* 全局字符串定义 */
const char *carStateStrEn[] = { "Stop", "Remote", "Avoidance", "Line" };
const char *modeStrEn[] = { "Servo", "Light", "Speed", "Unknow" };

extern uint8_t g_WirelessSetMode, g_AvoidanceAutoFlag;

#define MIN(a, b)                ((a) < (b) ? (a) : (b))
#define ABS(a)                   ((a) < 0 ? -(a) : (a))
#define BLACK(x, exp)            (((x) / (exp) % 10 == 0) ? ' ' : ((x) / (exp) % 10 + '0'))

/**
 * @brief  显示BatteryPencent
 * @return 无返回值
 */
void RemoteGUI_ShowBatteryPencent(void)
{
    /* 电池电量 */
    static uint8_t lastBatteryPencent = 100;
    uint8_t batteryPencent = g_GUI_User.batteryPencent;
    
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
        OLED_ShowImage(112, 0, 16, 16, BAT_5);
    }
    else if (batteryPencent > 80)
    {
        OLED_ShowImage(112, 0, 16, 16, BAT_4);
    }
    else if (batteryPencent > 60)
    {
        OLED_ShowImage(112, 0, 16, 16, BAT_3);
    }
    else if (batteryPencent > 50)
    {
        OLED_ShowImage(112, 0, 16, 16, BAT_2);
    }
    else if (batteryPencent > 20)
    {
        OLED_ShowImage(112, 0, 16, 16, BAT_1);
    }
    else
    {
        OLED_ShowImage(112, 0, 16, 16, BAT_0);
    }
}

/**
 * @brief  显示主界面
 * @param  无
 * @retval 无
  * @return 无返回值
 */
void RemoteGUI_DisplayMainScreen(void)
{
    /* 清空OLED缓存 */
    OLED_Clear();

    /* 标题 */
    OLED_ShowString(20, 0, "主界面", OLED_8X16);
    RemoteGUI_ShowBatteryPencent();
    OLED_ReverseArea(0, 0, 128, 16);
    
    /* 时间显示 */
    OLED_ShowString(0, 16, "    -  -     :  ", OLED_8X16);
    OLED_ShowNum(0, 16, g_RTC_Data.year, 4, OLED_8X16);
    OLED_ShowNum(40, 16, g_RTC_Data.month, 2, OLED_8X16);
    OLED_ShowNum(64, 16, g_RTC_Data.day, 2, OLED_8X16);
    OLED_ShowNum(88, 16, g_RTC_Data.hour, 2, OLED_8X16);
    OLED_ShowNum(112, 16, g_RTC_Data.minute, 2, OLED_8X16);

    /* 小车状态 */
    OLED_ShowString(0, 32, "状态: ", OLED_8X16);
    OLED_ShowString(48, 32, (char*)carStateStr[g_Car.state], OLED_8X16);

    /* 控制模式 */
    OLED_ShowString(0, 48, "设置: ", OLED_8X16);
    OLED_ShowString(48, 48, (char*)modeStr[g_WirelessSetMode], OLED_8X16);
    
    /* 显示控制量 */
    if (g_WirelessSetMode == NRF24L01_SET_MODE_SERVO)
    {
        OLED_ShowString(80, 48, "A=", OLED_6X8);
        OLED_ShowString(80, 56, "B=", OLED_6X8);
        
        OLED_ShowFloatNum(92, 48, g_ServoAngle[SERVO_1], 3, 1, OLED_6X8);
        OLED_ShowFloatNum(92, 56, g_ServoAngle[SERVO_2], 3, 1, OLED_6X8);
    }
    else if (g_WirelessSetMode == NRF24L01_SET_MODE_LIGHT)
    {
        OLED_ShowString(80, 48, "F=   %", OLED_6X8);
        OLED_ShowNum(92, 48, g_LightBrightness, 3, OLED_6X8);
    }
    else
    {
        OLED_ShowString(80, 48, "X=", OLED_6X8);
        OLED_ShowString(80, 56, "T=", OLED_6X8);
        OLED_ShowFloatNum(92, 48, g_Car.remote.actualSpeedX, 1, 3, OLED_6X8);
        OLED_ShowFloatNum(92, 56, g_Car.remote.actualSpeedT, 3, 1, OLED_6X8);
    }
}

/**
 * @brief  显示遥控界面
 * @param  无
 * @retval 无
  * @return 无返回值
 */
void RemoteGUI_DisplayRemoteScreen(void)
{
    /* 清空OLED缓存 */
    OLED_Clear();

    /* 标题 */
    OLED_ShowString(12, 0, "位置姿态", OLED_8X16);
    RemoteGUI_ShowBatteryPencent();
    OLED_ReverseArea(0, 0, 128, 16);

    /* 小车状态 */
    OLED_ShowString(0, 18, "State:", OLED_6X8);
    OLED_ShowString(36, 18, (char*)carStateStrEn[g_Car.state], OLED_6X8);

    /* 分割线 */
    OLED_DrawLine(0, 28, 128, 28);
    
    /* 时间显示 */
    OLED_ShowString(0, 32, "    -  -     :  :  ", OLED_6X8);
    OLED_ShowNum(0, 32, g_RTC_Data.year, 4, OLED_6X8);
    OLED_ShowNum(30, 32, g_RTC_Data.month, 2, OLED_6X8);
    OLED_ShowNum(48, 32, g_RTC_Data.day, 2, OLED_6X8);
    OLED_ShowNum(66, 32, g_RTC_Data.hour, 2, OLED_6X8);
    OLED_ShowNum(84, 32, g_RTC_Data.minute, 2, OLED_6X8);
    OLED_ShowNum(102, 32, g_RTC_Data.second, 2, OLED_6X8);

    /* 姿态信息 */
    OLED_ShowString(0, 40, "Pitch=", OLED_6X8);
    OLED_ShowSignedNum(36, 40, g_IMU.Pitch, 2, OLED_6X8);
    OLED_ShowString(60, 40, "Roll=", OLED_6X8);
    OLED_ShowSignedNum(90, 40, g_IMU.Roll, 3, OLED_6X8);
    OLED_ShowString(0, 48, "Yaw=", OLED_6X8);
    OLED_ShowFloatNum(24, 48, g_IMU.Yaw, 3, 1, OLED_6X8);
    OLED_ShowString(64, 48, "(deg)", OLED_6X8);

    /* 位置信息 */
    OLED_ShowString(0, 56, "X=", OLED_6X8);
    OLED_ShowFloatNum(12, 56, g_IMU.LocationX, 2, 2, OLED_6X8);
    OLED_ShowString(60, 56, "Y=", OLED_6X8);
    OLED_ShowFloatNum(72, 56, g_IMU.LocationY, 2, 2, OLED_6X8);
    OLED_ShowString(110, 56, "(m)", OLED_6X8);
}
