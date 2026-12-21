#ifndef __GUI_USER_MENU_OPERATOR_H
#define __GUI_USER_MENU_OPERATOR_H

#ifdef __cplusplus
extern "C" {
#endif

/* 设置使用的中间变量 */
float s_SpeedX, s_SpeedT;

#include "car.h"
#include "imu.h"
#include "cmd.h"
#include "gui.h"
#include "store.h"

/**
 * @brief  菜单操作：设定小车遥控目标速度
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void SetSpeedOperator(GUI_BaseItem_T *sender)
{
    CarControl_SetSpeed(&g_Car.remote, s_SpeedX, s_SpeedT);
}

/**
 * @brief  菜单操作：保存位置环 X/Y PID 参数
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void SavePIDLocationOperator(GUI_BaseItem_T *sender)
{
    Param_Save(PARAM_SAVE_LOC_X_PID_DATA | PARAM_SAVE_LOC_Y_PID_DATA);
}

/**
 * @brief  菜单操作：恢复位置环 X/Y PID 默认参数
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void LoadPIDLocationOperator(GUI_BaseItem_T *sender)
{
    Param_LoadDefault(PARAM_SAVE_LOC_X_PID_DATA | PARAM_SAVE_LOC_Y_PID_DATA);
}

/**
 * @brief  菜单操作：恢复航向角 PID 默认参数
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void LoadPIDYawOperator(GUI_BaseItem_T *sender)
{
    Param_LoadDefault(PARAM_SAVE_YAW_PID_DATA);
}

/**
 * @brief  菜单操作：保存航向角 PID 参数
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void SavePIDYawOperator(GUI_BaseItem_T *sender)
{
    Param_Save(PARAM_SAVE_YAW_PID_DATA);
}

/**
 * @brief  菜单操作：恢复电机 PID 默认参数
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void LoadPIDMotorOperator(GUI_BaseItem_T *sender)
{
    Param_LoadDefault(PARAM_SAVE_MOTOR_PID_DATA);
}

/**
 * @brief  菜单操作：保存电机 PID 参数
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void SavePIDMotorOperator(GUI_BaseItem_T *sender)
{
    Param_Save(PARAM_SAVE_MOTOR_PID_DATA);
}

/**
 * @brief  菜单操作：恢复小车控制默认参数
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void LoadCarControlOperator(GUI_BaseItem_T *sender)
{
    Param_LoadDefault(PARAM_SAVE_CAR_CTRL_DATA);
}

/**
 * @brief  菜单操作：保存小车控制参数
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void SaveCarControlOperator(GUI_BaseItem_T *sender)
{
    Param_Save(PARAM_SAVE_CAR_CTRL_DATA);
}

/**
 * @brief  菜单操作：恢复打滑检测默认参数
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void LoadSlipDetectOperator(GUI_BaseItem_T *sender)
{
    Param_LoadDefault(PARAM_SAVE_SLIP_DET_DATA);
}

/**
 * @brief  菜单操作：保存打滑检测参数
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void SaveSlipDetectOperator(GUI_BaseItem_T *sender)
{
    Param_Save(PARAM_SAVE_SLIP_DET_DATA);
}

/**
 * @brief  菜单操作：恢复电机映射默认参数
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void LoadMotorMapperOperator(GUI_BaseItem_T *sender)
{
    Param_LoadDefault(PARAM_SAVE_MOTOR_MAPPER_DATA);
}

/**
 * @brief  菜单操作：保存电机映射参数
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void SaveMotorMapperOperator(GUI_BaseItem_T *sender)
{
    Param_Save(PARAM_SAVE_MOTOR_MAPPER_DATA);
}

/**
 * @brief  菜单操作：恢复命令相关默认参数
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void LoadCommandOperator(GUI_BaseItem_T *sender)
{
    Param_LoadDefault(PARAM_SAVE_COMMAND_DATA);
}

/**
 * @brief  菜单操作：保存命令相关参数
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void SaveCommandOperator(GUI_BaseItem_T *sender)
{
    Param_Save(PARAM_SAVE_COMMAND_DATA);
}

/**
 * @brief  菜单操作：恢复避障默认参数
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void LoadAvoidanceOperator(GUI_BaseItem_T *sender)
{
    Param_LoadDefault(PARAM_SAVE_AVOIDANCE_DATA);
}

/**
 * @brief  菜单操作：保存避障参数
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void SaveAvoidanceOperator(GUI_BaseItem_T *sender)
{
    Param_Save(PARAM_SAVE_AVOIDANCE_DATA);
}

/**
 * @brief  菜单操作：恢复系统默认参数
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void LoadSystemOperator(GUI_BaseItem_T *sender)
{
    Param_LoadDefault(PARAM_SAVE_AVOIDANCE_DATA);
}

/**
 * @brief  菜单操作：保存系统参数
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void SaveSystemOperator(GUI_BaseItem_T *sender)
{
    Param_Save(PARAM_SAVE_AVOIDANCE_DATA);
}

/**
 * @brief  菜单操作：切换使用新版 UI 并重启生效
 * @note   置位 gui_useNewUI、保存后调用系统复位。
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void UseNewUIOperator(GUI_BaseItem_T *sender)
{
    g_ParamData.gui_useNewUI = 1;
    Param_Save(PARAM_SAVE_GUI_DATA);
    NVIC_SystemReset();
}

/**
 * @brief  菜单操作：进入 USB 文件模式并重启
 * @note   写备份寄存器标志后复位，由启动流程判断进入文件传输。
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void USB_FileOperator(GUI_BaseItem_T *sender)
{
    RTC_WriteBKP(0x12341234);
    NVIC_SystemReset();
}

/**
 * @brief  菜单操作：为指定电机设置调试初速度，方便观察映射方向
 * @note   电机序号由菜单项标题解析得到。
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void MapperMotorOperator(GUI_BaseItem_T *sender)
{
    /* 寻找对应电机，并给一定初速度方便调试 */
    uint8_t index = sender->title[5] - '1' + CAR_INDEX_M1;
    g_Car.stopMotorSpeed[index] = 200;
}

/**
 * @brief  菜单操作：应用指定串口的波特率设置
 * @note   串口号由菜单标题解析得到。
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void BaudRateSetOperator(GUI_BaseItem_T *sender)
{
    uint8_t comX = sender->baseMenu->title[7] - '1' + COM1;
    UART_SetBaudRate(comX, g_ParamData.uart_baudRate[comX]);
}

/**
 * @brief  菜单操作：应用指定串口的校验位设置
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void ParitySetOperator(GUI_BaseItem_T *sender)
{
    uint8_t comX = sender->baseMenu->title[7] - '1' + COM1;
    UART_SetParity(comX, g_ParamData.uart_parity[comX]);
}

/**
 * @brief  菜单操作：应用指定串口的停止位设置
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void StopBitsSetOperator(GUI_BaseItem_T *sender)
{
    uint8_t comX = sender->baseMenu->title[7] - '1' + COM1;
    UART_SetStopBits(comX, g_ParamData.uart_stopBits[comX]);
}

/**
 * @brief  菜单操作：清零编码器计数值
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void MapperEncoderOperator(GUI_BaseItem_T *sender)
{
    Encoder_Clear();
}

/**
 * @brief  菜单操作：复位系统
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void ResetSystemOperator(GUI_BaseItem_T *sender)
{
    HAL_NVIC_SystemReset();
}

/**
 * @brief  菜单操作：开始设置 RTC 时间，进入时间编辑态
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void StartSetTimeOperator(GUI_BaseItem_T *sender)
{
    PWR_RecordTime();
    g_GUI_User.rtcSetFlag = 1;
}

/**
 * @brief  菜单操作：停止设置并应用 RTC 时间
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void StopSetTimeOperator(GUI_BaseItem_T *sender)
{
    PWR_RecordTime();
    RTC_SetTime();
    g_GUI_User.rtcSetFlag = 0;
}

/**
 * @brief  菜单操作：将秒清零并立即写入 RTC
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void SetSecondOperator(GUI_BaseItem_T *sender)
{
    PWR_RecordTime();
    g_GUI_User.rtcSetFlag = 1;
    g_RTC_Data.second = 0;
    RTC_SetTime();
    g_GUI_User.rtcSetFlag = 0;
}

/**
 * @brief  菜单操作：复位 IMU 姿态朝向
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void ImuResetOrientationOperator(GUI_BaseItem_T *sender)
{
    IMU_ResetOrientation();
}

/**
 * @brief  菜单操作：进入激光雷达点云显示页
 * @note   配置极坐标图、切换避障模式并初始化绘图缓冲。
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void StartShowLidarOperator(GUI_BaseItem_T *sender)
{
    /* 绘图设置 */
    g_GUI_User.device.menuPainter.Height = 180;
    g_GUI_User.device.menuPainter.Width = 240;
    g_GUI_User.device.menuPainter.StartY = 140;
    g_GUI_User.device.updateAllFlag = TRUE;
    
    /* 绘图设置 */
    s_polarGraph.StartX = 0;
    s_polarGraph.StartY = 0;
    s_polarGraph.Width = 240;
    s_polarGraph.Height = 140;
    
    g_GUI_User.showPlotIndex = 6; /* 激光雷达点云图像 */
    
    /* 设置环 */
    float ringRadii[] = {0.25f, 0.5f, 0.75f, 1.0f};
    uint16_t ringColors[] = {GUI_GRAY, GUI_GRAY, GUI_GRAY, GUI_WHITE};
    const char *ringLabels[] = {"0.25", "0.5", "0.75", "1.0"};
    
    GUI_PolarGraphSetRings(&s_polarGraph, ringRadii, ringColors, ringLabels, 4);
    
    /* 初始化电机图表缓冲区 */
    GUI_PolarGraphInit(&s_polarGraph);

    /* 清空曲线区域 */
    GUI_LCD_FillColor(0, 0, g_LCD.Width, g_LCD.Height, GUI_BLACK);
    
    /* 设置为避障模式 */
    Car_SetMode(CAR_MODE_AVOIDANCE);

    /* 在图像区域显示提示信息 */
    GUI_LCD_ShowString(0, 0, "正在初始化激光雷达点云...", GUI_WHITE, GUI_BLACK);
    g_GUI_User.dragonClicked = 0;
}

/**
 * @brief  菜单操作：退出激光雷达点云显示并恢复菜单布局
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void StopShowLidarOperator(GUI_BaseItem_T *sender)
{
    /* 反初始化电机图表缓冲区 */
    GUI_PolarGraphDeinit(&s_polarGraph);

    /* 清空整个屏幕 */
    GUI_LCD_FillColor(0, 0, g_LCD.Width, g_LCD.Height, GUI_BLACK);
    
    /* 设置为停止模式 */
    Car_SetMode(CAR_MODE_STOP);
    
    /* 恢复设置 */
    g_GUI_User.device.menuPainter.Height = 320;
    g_GUI_User.device.menuPainter.StartY = 0;
    g_GUI_User.device.updateAllFlag = TRUE;
    g_GUI_User.showPlotIndex = 0;
    g_GUI_User.dragonClicked = 1;
}

/**
 * @brief  菜单操作：进入小车遥控曲线调试页
 * @note   切换到遥控模式并初始化坐标图。
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
void StartRemoteDebugOperator(GUI_BaseItem_T *sender)
{
    /* 设置小车状态 */
    Car_SetMode(CAR_MODE_REMOTE);
    
    /* 绘图设置 */
    g_GUI_User.device.menuPainter.Height = 180;
    g_GUI_User.device.menuPainter.Width = 240;
    g_GUI_User.device.menuPainter.StartY = 140;
    g_GUI_User.device.updateAllFlag = TRUE;
    
    /* 绘图设置 */
    g_CarGraph.StartX = 0;
    g_CarGraph.StartY = 0;
    g_CarGraph.Width = 240;
    g_CarGraph.Height = 140;
    
    /* 绘图设置 */
    g_GUI_User.showPlotIndex = 4; /* 小车遥控控制图像 */
    
    /* 初始化电机图表缓冲区 */
    GUI_CoordinateGraphInit(&g_CarGraph);

    /* 清空曲线区域（菜单下方120像素区域） */
    GUI_LCD_FillColor(0, 0, g_LCD.Width, g_LCD.Height, GUI_BLACK);

    /* 在图像区域显示提示信息 */
    GUI_LCD_ShowString(0, 0, "正在初始化小车遥控曲线...", GUI_WHITE, GUI_BLACK);
    g_GUI_User.dragonClicked = 0;
}

/**
 * @brief  菜单操作：退出遥控调试页并恢复菜单布局
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
void StopRemoteDebugOperator(GUI_BaseItem_T *sender)
{
    /* 反初始化电机图表缓冲区 */
    GUI_CoordinateGraphDeinit(&g_CarGraph);

    /* 清空整个屏幕 */
    GUI_LCD_FillColor(0, 0, g_LCD.Width, g_LCD.Height, GUI_BLACK);
    
    /* 设置小车状态 */
    Car_SetMode(CAR_MODE_STOP);
    
    /* 恢复设置 */
    g_GUI_User.device.menuPainter.Height = 320;
    g_GUI_User.device.menuPainter.StartY = 0;
    g_GUI_User.device.updateAllFlag = TRUE;
    g_GUI_User.showPlotIndex = 0;
    g_GUI_User.dragonClicked = 1;
}

/**
 * @brief  菜单操作：进入电机映射曲线调试页
 * @note   打开编码器读取并初始化映射曲线缓冲。
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void StartShowMapperPlotDebugOperator(GUI_BaseItem_T *sender)
{
    /* 绘图设置 */
    g_MotorMapperGraph.StartX = 0;
    g_MotorMapperGraph.StartY = 0;
    g_MotorMapperGraph.Width = 240;
    g_MotorMapperGraph.Height = 140;
    
    g_GUI_User.showPlotIndex = 5; /* 电机图像 */
    g_Car.readMotorEncoderFlag = 1;
    
    /* 设置小车状态 */
    Car_SetMode(CAR_MODE_STOP);
    
    /* 初始化电机图表缓冲区 */
    GUI_CoordinateGraphDeinit(&g_CarGraph);
    GUI_CoordinateGraphInit(&g_MotorMapperGraph);

    /* 清空曲线区域（菜单下方120像素区域） */
    GUI_LCD_FillColor(0, 0, g_LCD.Width, g_LCD.Height, GUI_BLACK);

    /* 在图像区域显示提示信息 */
    GUI_LCD_ShowString(0, 0, "正在初始化映射曲线...", GUI_WHITE, GUI_BLACK);
}

/**
 * @brief  菜单操作：退出电机映射调试并恢复遥控状态
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void StopShowMapperPlotDebugOperator(GUI_BaseItem_T *sender)
{
    /* 反初始化电机图表缓冲区 */
    GUI_CoordinateGraphDeinit(&g_MotorMapperGraph);
    GUI_CoordinateGraphInit(&g_CarGraph);
    
    /* 设置小车状态 */
    Car_SetMode(CAR_MODE_REMOTE);
    
    /* 绘图设置 */
    g_CarGraph.StartX = 0;
    g_CarGraph.StartY = 0;
    g_CarGraph.Width = 240;
    g_CarGraph.Height = 140;
    
    g_GUI_User.showPlotIndex = 4; /* 电机图像 */
    g_Car.readMotorEncoderFlag = 0;
    
    /* 清空速度 */
    for (uint8_t i = 0; i < CAR_MAX_INDEX; i++)
    {
        g_Car.stopMotorSpeed[i] = 0;
    }

    /* 清空整个屏幕 */
    GUI_LCD_FillColor(0, 0, g_LCD.Width, g_LCD.Height, GUI_BLACK);
}

/**
 * @brief  菜单操作：进入打滑度曲线调试页
 * @note   打开编码器读取并初始化打滑度曲线缓冲。
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void StartShowSilpPlotDebugOperator(GUI_BaseItem_T *sender)
{
    /* 绘图设置 */
    g_SlipGraph.StartX = 0;
    g_SlipGraph.StartY = 0;
    g_SlipGraph.Width = 240;
    g_SlipGraph.Height = 140;
    
    g_GUI_User.showPlotIndex = 1; /* 打滑度图像 */
    g_Car.readMotorEncoderFlag = 1;
    
    /* 初始化电机图表缓冲区 */
    GUI_CoordinateGraphDeinit(&g_CarGraph);
    GUI_CoordinateGraphInit(&g_SlipGraph);

    /* 清空曲线区域（菜单下方120像素区域） */
    GUI_LCD_FillColor(0, 0, g_LCD.Width, g_LCD.Height, GUI_BLACK);

    /* 在图像区域显示提示信息 */
    GUI_LCD_ShowString(0, 0, "正在初始化打滑度曲线...", GUI_WHITE, GUI_BLACK);
}

/**
 * @brief  菜单操作：退出打滑度调试并恢复遥控状态
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void StopShowSilpPlotDebugOperator(GUI_BaseItem_T *sender)
{
    /* 反初始化电机图表缓冲区 */
    GUI_CoordinateGraphDeinit(&g_SlipGraph);
    GUI_CoordinateGraphInit(&g_CarGraph);
    
    /* 绘图设置 */
    g_CarGraph.StartX = 0;
    g_CarGraph.StartY = 0;
    g_CarGraph.Width = 240;
    g_CarGraph.Height = 140;
    g_GUI_User.showPlotIndex = 4; /* 电机图像 */
    g_Car.readMotorEncoderFlag = 0;
    
    /* 清空速度 */
    for (uint8_t i = 0; i < CAR_MAX_INDEX; i++)
    {
        g_Car.stopMotorSpeed[i] = 0;
    }

    /* 清空整个屏幕 */
    GUI_LCD_FillColor(0, 0, g_LCD.Width, g_LCD.Height, GUI_BLACK);
}

/**
 * @brief  菜单操作：进入 IMU 姿态曲线调试页
 * @note   初始化 IMU 曲线缓冲并显示提示。
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void StartImuDebugOperator(GUI_BaseItem_T *sender)
{
    /* 绘图设置 */
    g_GUI_User.device.menuPainter.Height = 180;
    g_GUI_User.device.menuPainter.Width = 240;
    g_GUI_User.device.menuPainter.StartY = 140;
    g_GUI_User.device.updateAllFlag = TRUE;
    
    /* 绘图设置 */
    g_ImuGraph.StartX = 0;
    g_ImuGraph.StartY = 0;
    g_ImuGraph.Width = 240;
    g_ImuGraph.Height = 140;
    
    g_GUI_User.showPlotIndex = 2; /* IMU图像 */

    /* 初始化电机图表缓冲区 */
    GUI_CoordinateGraphInit(&g_ImuGraph);

    /* 清空曲线区域（菜单下方120像素区域） */
    GUI_LCD_FillColor(0, 0, g_LCD.Width, g_LCD.Height, GUI_BLACK);

    /* 在图像区域显示提示信息 */
    GUI_LCD_ShowString(0, 0, "正在初始化陀螺仪曲线...", GUI_WHITE, GUI_BLACK);
    g_GUI_User.dragonClicked = 0;
}

/**
 * @brief  菜单操作：退出 IMU 调试页并恢复菜单布局
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void StopImuDebugOperator(GUI_BaseItem_T *sender)
{
    /* 恢复设置 */
    g_GUI_User.device.menuPainter.Height = 320;
    g_GUI_User.device.menuPainter.StartY = 0;
    g_GUI_User.device.updateAllFlag = TRUE;
    g_GUI_User.showPlotIndex = 0;

    /* 反初始化电机图表缓冲区 */
    GUI_CoordinateGraphDeinit(&g_ImuGraph);

    /* 清空整个屏幕 */
    GUI_LCD_FillColor(0, 0, g_LCD.Width, g_LCD.Height, GUI_BLACK);
    g_GUI_User.dragonClicked = 1;
}

/**
 * @brief  菜单操作：进入电机详情曲线页
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void StartDetailOperator(GUI_BaseItem_T *sender)
{
    
    g_GUI_User.showPlotIndex = 3; /* 详情图像 */

    /* 初始化电机图表缓冲区 */
    GUI_CoordinateGraphInit(&g_DetailGraph);

    /* 清空曲线区域（菜单下方120像素区域） */
    GUI_LCD_FillColor(0, 0, g_LCD.Width, g_LCD.Height, GUI_BLACK);

    /* 在图像区域显示提示信息 */
    GUI_LCD_ShowString(0, 0, "正在初始化电机曲线...", GUI_WHITE, GUI_BLACK);
    g_GUI_User.dragonClicked = 0;
}

/**
 * @brief  菜单操作：退出电机详情曲线页并恢复菜单布局
 * @param  sender 触发操作的菜单项
 * @retval 无
 */
static void StopDetailOperator(GUI_BaseItem_T *sender)
{
    /* 恢复设置 */
    g_GUI_User.device.menuPainter.Height = 320;
    g_GUI_User.device.menuPainter.StartY = 0;
    g_GUI_User.device.updateAllFlag = TRUE;
    g_GUI_User.showPlotIndex = 0;

    /* 反初始化电机图表缓冲区 */
    GUI_CoordinateGraphDeinit(&g_DetailGraph);

    /* 清空整个屏幕 */
    GUI_LCD_FillColor(0, 0, g_LCD.Width, g_LCD.Height, GUI_BLACK);
    g_GUI_User.dragonClicked = 1;
}

#ifdef __cplusplus
}
#endif

#endif
