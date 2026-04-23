#include "gui.h"
#include "car.h"
#include "imu.h"
#include "store.h"

#include "gui_user_main_define.h"

extern float g_FrontUltraSonicDistance, g_BackUltraSonicDistance;
extern uint8_t g_WirelessControlFlag, g_ServoControlFlag;

uint16_t LuaRunner_Function(GUI_FuncItem_T *sender, GUI_MenuParam_T *param);

/**
 * @brief 主界面回调函数
 * @param sender 触发事件的发送者
 * @param object 事件相关的对象
 */
uint16_t Main_Run(GUI_FuncItem_T *sender, GUI_MenuParam_T *param)
{
    /* 初始化界面 */
    if (param->InitFlag != 0)
    {
        Key_ClearAll();
        GUI_LCD_SetShowFont(GUI_FONT_TYPE_GB2312_24);
        GUI_LCD_FillColor(0, 0, 360, 480, GUI_BLACK);
        GUI_LCD_DrawBuffer(360, 0, 440, 480, (uint16_t*)gImage_image);

        /* 标题区域 */
        GUI_LCD_FillColor(0, 0, 360, 30, GUI_BLUE);
        GUI_LCD_ShowString(0, 3, g_ParamData.info_guiMainTitle, GUI_WHITE, GUI_BLUE);
        GUI_LCD_ShowString(0, 33, "模式:          ", GUI_WHITE, GUI_BLACK);
        GUI_LCD_ShowString(0, 63, "控制:           ", GUI_WHITE, GUI_BLACK);

        /* 公共数据显示区域 */
        GUI_LCD_FillColor(0, 90, 360, 30, GUI_RED);
        GUI_LCD_ShowString(0, 93, "系统状态信息                  ", GUI_WHITE, GUI_RED);
        GUI_LCD_ShowString(0, 123, "时钟:     -  -     :  :      ", GUI_WHITE, GUI_BLACK);
        GUI_LCD_ShowString(0, 153, "雷达:          ", GUI_WHITE, GUI_BLACK);
        GUI_LCD_ShowString(0, 183, "方向:       度  电压:       V ", GUI_WHITE, GUI_BLACK);
        GUI_LCD_ShowString(0, 213, "前障:       cm  后障:       cm", GUI_WHITE, GUI_BLACK);
        GUI_LCD_ShowString(0, 243, "云台:       度", GUI_WHITE, GUI_BLACK);
        GUI_LCD_ShowString(0, 273, "遥控:           灯光:       % ", GUI_WHITE, GUI_BLACK);

        /* 底部按键提示 */
        GUI_LCD_FillColor(0, 450, 360, 30, GUI_BROWN);
//        GUI_LCD_ShowString(0, 453, "进入-菜单 模式-脚本 向上-U盘", GUI_WHITE, GUI_BROWN);
        GUI_LCD_ShowString(0, 453, "进入-菜单 向上-U盘", GUI_WHITE, GUI_BROWN);
        
        /* 强制首次刷新 */
        param->userState = 0xFF;
    }

    /* 更新状态特定信息 */
    if (g_Car.state != CAR_STATE_STOP) /* 遥控模式 - 显示控制参数 */
    {
        /* 状态变化时初始化 */
        if (param->userState != g_Car.state)
        {
            GUI_LCD_ShowString(72, 33, g_Car.state == CAR_STATE_REMOTE ? "遥控模式" : "避障模式", g_Car.state == CAR_STATE_REMOTE ? GUI_MAGENTA : GUI_CYAN, GUI_BLACK);
            GUI_LCD_ShowString(72, 63, "串口控制", GUI_YELLOW, GUI_BLACK);
            GUI_LCD_FillColor(0, 300, 360, 150, GUI_BLACK);
            GUI_LCD_FillColor(0, 300, 360, 30, GUI_MAGENTA);
            GUI_LCD_ShowString(0, 303, "当前小车运动状态", GUI_WHITE, GUI_MAGENTA);
            GUI_LCD_ShowString(0, 333, "前进V_X=     m/s X=     m", GUI_WHITE, GUI_BLACK);
            GUI_LCD_ShowString(0, 363, "横向V_Y=     m/s Y=     m", GUI_WHITE, GUI_BLACK);
            GUI_LCD_ShowString(0, 393, "转向W_Z=       deg/s", GUI_WHITE, GUI_BLACK);
            GUI_LCD_ShowString(0, 423, "主频:     MHz 看门狗:         ", GUI_WHITE, GUI_BLACK);
            GUI_LCD_ShowNumber(72, 423, SystemCoreClock / 1000000, 3, GUI_YELLOW, GUI_BLACK, FALSE);
            GUI_LCD_ShowString(264, 423, SYSTEM_DEBUG_MODE ? "关闭" : "开启", GUI_YELLOW, GUI_BLACK);
            param->userState = g_Car.state;
        }

        /* 显示当前小车运动状态 */
        GUI_LCD_ShowFloatNumber(96, 333, g_IMU.OdomSpeedX, 1, 3, GUI_YELLOW, GUI_BLACK, TRUE);
        GUI_LCD_ShowFloatNumber(96, 363, g_IMU.OdomSpeedY, 1, 3, GUI_YELLOW, GUI_BLACK, TRUE);
        GUI_LCD_ShowFloatNumber(228, 333, g_Car.remote.carLocationX, 3, 1, GUI_YELLOW, GUI_BLACK, TRUE);
        GUI_LCD_ShowFloatNumber(228, 363, g_Car.remote.carLocationY, 3, 1, GUI_YELLOW, GUI_BLACK, TRUE);
        GUI_LCD_ShowFloatNumber(96, 393, g_Car.remote.actualSpeedT, 3, 3, GUI_YELLOW, GUI_BLACK, TRUE);
    }
    else /* 停止模式 */
    {                                                                                                                                                     
        /* 状态变化时初始化 */
        if (param->userState != g_Car.state)
        {
            GUI_LCD_ShowString(72, 33, "停止模式", GUI_GREEN, GUI_BLACK);
            GUI_LCD_ShowString(72, 63, "系统待机", GUI_YELLOW, GUI_BLACK);
            GUI_LCD_FillColor(0, 300, 360, 150, GUI_BLACK);
            GUI_LCD_FillColor(0, 300, 360, 30, GUI_MAGENTA);
            GUI_LCD_ShowString(0, 303, "设备信息", GUI_WHITE, GUI_MAGENTA);
            GUI_LCD_ShowString(0, 333, g_ParamData.info_guiMainWinProjectTitle, GUI_WHITE, GUI_BLACK);
            GUI_LCD_ShowString(72, 333, g_ParamData.info_guiMainWinProjectName, GUI_YELLOW, GUI_BLACK);
            GUI_LCD_ShowString(0, 363, "主控: ", GUI_WHITE, GUI_BLACK);
            GUI_LCD_ShowString(72, 363, "STM32H743XIH6 TFBGA240", GUI_YELLOW, GUI_BLACK);
            GUI_LCD_ShowString(0, 393, g_ParamData.info_guiMainWinExtraTitle, GUI_WHITE, GUI_BLACK);
            GUI_LCD_ShowString(72, 393, g_ParamData.info_guiMainWinExtraName, GUI_YELLOW, GUI_BLACK);
            GUI_LCD_ShowString(0, 423, "主频:     MHz 看门狗:         ", GUI_WHITE, GUI_BLACK);
            GUI_LCD_ShowNumber(72, 423, SystemCoreClock / 1000000, 3, GUI_YELLOW, GUI_BLACK, FALSE);
            GUI_LCD_ShowString(264, 423, SYSTEM_DEBUG_MODE ? "关闭" : "开启", GUI_YELLOW, GUI_BLACK);
            param->userState = g_Car.state;
        }
    }
    
    /* 时间 */
    GUI_LCD_ShowNumber(72, 123, g_RTC_Data.year, 4, GUI_YELLOW, GUI_BLACK, FALSE);
    GUI_LCD_ShowNumber(132, 123, g_RTC_Data.month, 2, GUI_YELLOW, GUI_BLACK, FALSE);
    GUI_LCD_ShowNumber(168, 123, g_RTC_Data.day, 2, GUI_YELLOW, GUI_BLACK, FALSE);
    GUI_LCD_ShowNumber(204, 123, g_RTC_Data.hour, 2, GUI_YELLOW, GUI_BLACK, FALSE);
    GUI_LCD_ShowNumber(240, 123, g_RTC_Data.minute, 2, GUI_YELLOW, GUI_BLACK, FALSE);
    GUI_LCD_ShowNumber(276, 123, g_RTC_Data.second, 2, GUI_YELLOW, GUI_BLACK, FALSE);
    
    /* 设备信息 */
    GUI_LCD_ShowString(72, 153, s_LidarDevice[g_LidarState.currentLidarType], GUI_YELLOW, GUI_BLACK);

    /* 姿态角度/电池电压 */
    GUI_LCD_ShowFloatNumber(72, 183, g_Car.remote.carYaw, 3, 0, GUI_YELLOW, GUI_BLACK, TRUE);
    GUI_LCD_ShowFloatNumber(264, 183, g_GUI_User.batteryVoltage, 2, 2, GUI_YELLOW, GUI_BLACK, FALSE);
    
    /* 距离信息 */
    GUI_LCD_ShowFloatNumber(72, 213, g_FrontUltraSonicDistance, 3, 1, GUI_YELLOW, GUI_BLACK, FALSE);
    GUI_LCD_ShowFloatNumber(264, 213, g_BackUltraSonicDistance, 3, 1, GUI_YELLOW, GUI_BLACK, FALSE);

    /* 云台/灯光 */
    GUI_LCD_ShowFloatNumber(72, 243, g_ServoAngle[SERVO_1], 3, 1, GUI_YELLOW, GUI_BLACK, FALSE);
    
    /* 遥控显示 */
    GUI_LCD_ShowString(72, 273, g_WirelessControlFlag > 0 ? "遥控器  " : "串口遥控", GUI_YELLOW, GUI_BLACK);
    GUI_LCD_ShowFloatNumber(264, 273, g_LightBrightness, 3, 1, GUI_YELLOW, GUI_BLACK, FALSE);
    
    /* KEY_ENTER 进入菜单 */
    if (Key_IsAction(KEY_ENTER))
    {
        Car_SetState(CAR_STATE_STOP);
        Key_ClearAll();
        GUI_EnterMenu(&g_GUI_User.device, g_GUI_User.rootMenu);
        param->InitFlag = TRUE;
    }
    
//    /* KEY_MODE Lua程序运行 */
//    if (Key_IsAction(KEY_MODE))
//    {
//        Car_SetState(CAR_STATE_STOP);
//        Key_ClearAll();
//        GUI_EnterPage(&g_GUI_User.device, LuaRunner_Function);
//        param->InitFlag = TRUE;
//    }
    
    /* KEY_UP USB传输模式 */
    if (Key_IsLongPressed(KEY_UP))
    {
        RTC_WriteBKP(0x12341234);
        NVIC_SystemReset();
    }

    /* 更新运行状态 */
    return param->userState;
}
