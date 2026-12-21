#include "bsp_system.h"
#include "gui.h"
#include "tool.h"

static uint8_t s_CurrentPage = 0;  // 当前页面索引

static GUI_Page_T s_GUI_Page[GUI_PAGE_COUNT] = {
        {GUI_InitMainPage, GUI_DisplayMainPage, 0},
        {GUI_InitRemotePage, GUI_DisplayRemotePage, 0 }
};

/* 全局变量定义 */
GuiData_T g_GuiData = { 0 };
struct tm utcTime;

/* 全局字符串定义 */
const char *carStateStr[] = { "停止", "遥控", "避障", "巡线" };
const char *modeStr[] = { "舵机", "灯光", "速度", "未知" };

/* 全局字符串定义 */
const char *carStateStrEn[] = { "STP", "REM", "AVD", "LIN" };
const char *modeStrEn[] = { "SER", "LIT", "SPD", "UNW" };

extern int8_t g_HorizontalControl;    // 水平控制值
extern int8_t g_VerticalControl;      // 垂直控制值
extern float g_RemoteBatteryVoltage;  // 遥控器电池电压

/**
 * @brief  GUI初始化
 * @param  无
 * @retval 无
 */
void GUI_Init(void)
{
    g_GuiData.timestamp = 1768732100; /* 2000-01-01 UTC */
    GUI_SwitchPage(GUI_PAGE_MAIN, 0);  // 默认切换到第一页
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
    g_GuiData.lightBrightnessNear = rxPacket[2];

    /* 从sendFlag中提取模式状态 */
    uint8_t sendFlag = rxPacket[1];

    /* 逐个提取所有标志位 */
    g_GuiData.carState = (sendFlag >> 2) & 0x03;         // 位2-3: 小车状态
    g_GuiData.conditionBeep = (sendFlag >> 3) & 0x01;    // 位4: 条件域蜂鸣标志
    g_GuiData.conditionCancel = (sendFlag >> 4) & 0x01;  // 位5: 条件域报警取消标志
    g_GuiData.imuStatic = (sendFlag >> 5) & 0x01;        // 位6: IMU静止标志
    g_GuiData.servoControl = (sendFlag >> 6) & 0x03;     // 位7-8: 舵机控制标志

    /* 传感器数据 */
    g_GuiData.batteryVoltage = Battery_GetVal();

    g_GuiData.servoA = (float)__read_u16(&rxPacket[4]) / 32767.0f * 180.0f;
    g_GuiData.servoB = (float)__read_u16(&rxPacket[6]) / 32767.0f * 180.0f;
    g_GuiData.yaw = (float)__read_u16(&rxPacket[8]) / 32767.0f * 180.0f;
    g_GuiData.pitch = (float)__read_u16(&rxPacket[10]) / 32767.0f * 90.0f;
    g_GuiData.roll = (float)__read_u16(&rxPacket[12]) / 32767.0f * 180.0f;
    g_GuiData.speedT = (float)__read_u16(&rxPacket[14]) / 32767.0f * 300.0f;
    g_GuiData.speedX = (float)__read_u16(&rxPacket[16]) / 32767.0f * 1.0f;

    g_GuiData.poseX = __read_float(&rxPacket[18]);
    g_GuiData.poseY = __read_float(&rxPacket[22]);

    /* 超声波距离数据 */
    g_GuiData.frontUltraSonicDistance = rxPacket[30] * 300.0f / 255.0f;
    g_GuiData.backUltraSonicDistance = rxPacket[31] * 300.0f / 255.0f;

    /* 时间戳 */
    g_GuiData.timestamp = MIN(__read_u32(&rxPacket[26]), 1768732100); /* 2000-01-01 UTC */
}

/**
 * @brief 界面 ShowBatteryPencent。
 * @return 无返回值
 */
void GUI_ShowBatteryPencent(void)
{
    /* 电池电量 */
    uint8_t batteryPencent = Battery_GetPercent(g_RemoteBatteryVoltage);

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

    OLED_ReverseArea(88, 0, 40, 16);
}

/**
 * @brief 界面 ShowUseImuSetIcon。
 * @return 无返回值
 */
void GUI_ShowUseImuSetIcon(void)
{
    if (g_GuiData.useImuSet)
    {
        OLED_ClearArea(0, 0, 12, 16);
        OLED_DrawLine(0, 2, 12, 2);
        OLED_DrawLine(0, 13, 12, 13);
        OLED_ShowString(0, 4, "AT", OLED_6X8);
        OLED_ReverseArea(0, 0, 12, 16);
    }
}

/**
 * @brief 初始化主界面
 */
void GUI_InitMainPage(void *Param)
{
    OLED_Clear();
    OLED_ShowString(20, 0, "主界面", OLED_8X16);
    OLED_ReverseArea(0, 0, 128, 16);
    OLED_ShowString(0, 16, "状态: ", OLED_8X16);
    OLED_ShowString(0, 32, "设置: ", OLED_8X16);
}

/**
 * @brief 显示主界面内容
 */
void GUI_DisplayMainPage(void *Param)
{
    OLED_ShowString(44, 32, (char *)modeStr[g_GuiData.setMode], OLED_8X16);
    OLED_ShowString(44, 16, (char *)carStateStr[g_GuiData.carState], OLED_8X16);
    GUI_ShowUseImuSetIcon();
    GUI_ShowBatteryPencent();

    /* 显示控制量 */
    if (g_GuiData.setMode == NRF24L01_SET_MODE_SERVO)
    {
        OLED_ShowString(0, 48, "A=", OLED_6X8);
        OLED_ShowString(0, 56, "B=", OLED_6X8);

        OLED_ShowFloatNum(12, 48, g_GuiData.servoA - 90, 3, 1, OLED_6X8);
        OLED_ShowFloatNum(12, 56, g_GuiData.servoB, 3, 1, OLED_6X8);
    }
    else if (g_GuiData.setMode == NRF24L01_SET_MODE_LIGHT)
    {
        OLED_ShowString(0, 48, "F=   %", OLED_6X8);
        OLED_ShowString(0, 56, "N=   %", OLED_6X8);
        OLED_ShowNum(12, 48, g_GuiData.lightBrightness, 3, OLED_6X8);
        OLED_ShowNum(12, 56, g_GuiData.lightBrightnessNear, 3, OLED_6X8);
    }
    else
    {
        OLED_ShowString(0, 48, "X=", OLED_6X8);
        OLED_ShowString(0, 56, "T=", OLED_6X8);
        OLED_ShowFloatNum(12, 48, g_GuiData.speedT, 3, 1, OLED_6X8);
        OLED_ShowFloatNum(12, 56, g_GuiData.speedX, 1, 3, OLED_6X8);
    }

    OLED_ClearArea(80, 16, 48, 48);
    OLED_DrawLine(80, 16, 80, 64);
    OLED_DrawLine(104, 16, 104, 64);
    OLED_DrawLine(80, 40, 128, 40);

    int8_t H_Length = 24 * g_HorizontalControl / 100.0f;
    int8_t V_Length = 24 * g_VerticalControl / 100.0f;

    if (H_Length > 0) OLED_DrawRectangle(104, 36, H_Length, 8, OLED_FILLED);
    if (H_Length < 0) OLED_DrawRectangle(104 + H_Length, 36, -H_Length, 8, OLED_FILLED);
    if (V_Length > 0) OLED_DrawRectangle(100, 40, 8, V_Length, OLED_FILLED);
    if (V_Length < 0) OLED_DrawRectangle(100, 40 + V_Length, 8, -V_Length, OLED_FILLED);

    OLED_Update();

    // SEL1切换界面
    if (Key_Check(KEY_GUI_SEL1, KEY_SINGLE))
    {
        GUI_SwitchPage(GUI_PAGE_REMOTE, NULL);
    }
}

/**
 * @brief 初始化主界面
 */
void GUI_InitRemotePage(void *Param)
{
    OLED_Clear();
    OLED_ShowString(12, 0, "位置姿态", OLED_8X16);
    OLED_ReverseArea(0, 0, 128, 16);
    OLED_ShowString(0, 32, "    -  -     :  :  ", OLED_6X8);
    OLED_ShowString(0, 18, "State:", OLED_6X8);
    OLED_ShowString(72, 18, "Set:", OLED_6X8);
    OLED_DrawLine(0, 28, 128, 28);
    OLED_ShowString(0, 40, "Pitch=", OLED_6X8);
    OLED_ShowString(60, 40, "Roll=", OLED_6X8);
    OLED_ShowString(0, 48, "Yaw=", OLED_6X8);
    OLED_ShowString(64, 48, "(deg)", OLED_6X8);
    OLED_ShowString(0, 56, "X=", OLED_6X8);
    OLED_ShowString(60, 56, "Y=", OLED_6X8);
    OLED_ShowString(110, 56, "(m)", OLED_6X8);
}

/**
 * @brief 显示主界面内容
 */
void GUI_DisplayRemotePage(void *Param)
{
    OLED_ShowString(36, 18, (char *)carStateStrEn[g_GuiData.carState], OLED_6X8);
    OLED_ShowString(96, 18, (char *)modeStrEn[g_GuiData.setMode], OLED_6X8);
    GUI_ShowUseImuSetIcon();
    GUI_ShowBatteryPencent();

    /* 时间显示 */
    struct tm rtc = GUI_ConvertTimestamp(g_GuiData.timestamp);
    OLED_ShowNum(0, 32, rtc.tm_year, 4, OLED_6X8);
    OLED_ShowNum(30, 32, rtc.tm_mon + 1, 2, OLED_6X8);
    OLED_ShowNum(48, 32, rtc.tm_mday, 2, OLED_6X8);
    OLED_ShowNum(66, 32, rtc.tm_hour, 2, OLED_6X8);
    OLED_ShowNum(84, 32, rtc.tm_min, 2, OLED_6X8);
    OLED_ShowNum(102, 32, rtc.tm_sec, 2, OLED_6X8);

    /* 小车状态 */
    OLED_ShowSignedNum(36, 40, g_GuiData.pitch, 2, OLED_6X8);
    OLED_ShowSignedNum(90, 40, g_GuiData.roll, 3, OLED_6X8);
    OLED_ShowFloatNum(24, 48, g_GuiData.yaw, 3, 1, OLED_6X8);
    OLED_ShowFloatNum(12, 56, g_GuiData.poseX, 2, 2, OLED_6X8);
    OLED_ShowFloatNum(72, 56, g_GuiData.poseY, 2, 2, OLED_6X8);

    OLED_Update();

    // SEL1切换界面
    if (Key_Check(KEY_GUI_SEL1, KEY_SINGLE))
    {
        GUI_SwitchPage(GUI_PAGE_MAIN, NULL);
    }
}

/**
 * @brief 切换到指定页面
 * @param page 要切换到的页面索引 (0-3)
 */
void GUI_SwitchPage(GUIPage_T page, void *Param)
{
    if (page >= GUI_PAGE_COUNT) return;  // 确保页面索引在有效范围内
    s_CurrentPage = page;
    s_GUI_Page[s_CurrentPage].Param = Param;

    if (s_GUI_Page[s_CurrentPage].Init != NULL) { s_GUI_Page[s_CurrentPage].Init(Param); }  // 初始化新页面内容
}

/**
 * @brief  显示当前界面
 * @param  无
 * @retval 无
 */
void GUI_Display(void)
{
    uint8_t initFlag = 0;

    if (!initFlag)
    {
        GUI_Init();
        initFlag = 1;
    }

    if (s_CurrentPage >= GUI_PAGE_COUNT) { s_CurrentPage = GUI_PAGE_MAIN; }  // 如果当前页面索引无效，重置为第一页
    if (s_GUI_Page[s_CurrentPage].Display != NULL) { s_GUI_Page[s_CurrentPage].Display(s_GUI_Page[s_CurrentPage].Param); }  // 显示当前页面内容

    // SEL2设置模式
    if (Key_Check(KEY_GUI_SEL2, KEY_SINGLE))
    {
        g_GuiData.setMode = (g_GuiData.setMode + 1) % NRF24L01_SET_MODE_COUNT;
    }

    // SEL2设置模式
    if (Key_Check(KEY_IMU_VAL_SET, KEY_SINGLE))
    {
        g_GuiData.useImuSet ^= 1;
    }
}

/**
 * @brief  时间戳转换为UTC时间
 * @param  timestamp: 时间戳
 * @param  tmStruct: 时间结构体
 * @retval 无
 */
struct tm GUI_ConvertTimestamp(time_t timestamp)
{
    timestamp += 8 * 60 * 60;
    return *gmtime(&timestamp);  // 转换为UTC时间
}
