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
 * @brief 设置目标速度
 */
static void SetSpeedOperator(GUI_BaseItem_T *sender)
{
    RemoteControl_SetSpeed(&g_Car.remote, s_SpeedX, s_SpeedT);
}

/**
 * @brief 设置目标速度
 */
static void USB_FileOperator(GUI_BaseItem_T *sender)
{
    RTC_WriteBKP(0x12341234);
    NVIC_SystemReset();
}

/**
 * @brief 电机映射设置
 */
static void MapperMotorOperator(GUI_BaseItem_T *sender)
{
    /* 寻找对应电机，并给一定初速度方便调试 */
    uint8_t index = sender->title[5] - '1' + REMOTE_INDEX_M1;
    g_Car.stopMotorSpeed[index] = 200;
}

/**
 * @brief 波特率设置
 */
static void BaudRateSetOperator(GUI_BaseItem_T *sender)
{
    uint8_t comX = sender->baseMenu->title[7] - '1' + COM1;
    UART_SetBaudRate(comX, g_CMD.uartConfig[comX].baudRate);
}

/**
 * @brief 校验位设置
 */
static void ParitySetOperator(GUI_BaseItem_T *sender)
{
    uint8_t comX = sender->baseMenu->title[7] - '1' + COM1;
    UART_SetParity(comX, g_CMD.uartConfig[comX].parity);
}

/**
 * @brief 停止位设置
 */
static void StopBitsSetOperator(GUI_BaseItem_T *sender)
{
    uint8_t comX = sender->baseMenu->title[7] - '1' + COM1;
    UART_SetStopBits(comX, g_CMD.uartConfig[comX].stopBits);
}

/**
 * @brief 重置系统
 */
static void MapperEncoderOperator(GUI_BaseItem_T *sender)
{
    Encoder_Clear();
}

/**
 * @brief 重置系统
 */
static void ResetSystemOperator(GUI_BaseItem_T *sender)
{
    HAL_NVIC_SystemReset();
}

/**
 * @brief 开始设置时间
 */
static void StartSetTimeOperator(GUI_BaseItem_T *sender)
{
    PWR_RecordTime();
    g_GUI_User.rtcSetFlag = 1;
}

/**
 * @brief 停止设置时间
 */
static void StopSetTimeOperator(GUI_BaseItem_T *sender)
{
    PWR_RecordTime();
    RTC_SetTime();
    g_GUI_User.rtcSetFlag = 0;
}

/**
 * @brief 设置时间秒为零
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
 * @brief 陀螺仪姿态清零
 */
static void ImuResetOrientationOperator(GUI_BaseItem_T *sender)
{
    IMU_ResetOrientation();
}

/**
 * @brief 开始显示遥控模式曲线
 */
static void StartShowLidarOperator(GUI_BaseItem_T *sender)
{
    /* 绘图设置 */
    g_GUI_User.device.menuPainter.Height = g_LCD.Height;
    g_GUI_User.device.menuPainter.Width = 360;
    g_GUI_User.device.menuPainter.StartY = 0;
    g_GUI_User.device.updateAllFlag = TRUE;
    
    /* 绘图设置 */
    s_polarGraph.StartX = 360;
    s_polarGraph.StartY = 0;
    s_polarGraph.Width = 440;
    s_polarGraph.Height = 480;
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
    Car_SetState(CAR_STATE_AVOIDANCE);

    /* 在图像区域显示提示信息 */
    GUI_LCD_ShowString(0, 0, "正在初始化激光雷达点云...", GUI_WHITE, GUI_BLACK);
    g_GUI_User.dragonClicked = 0;
}

/**
 * @brief 结束显示曲线
 */
static void StopShowLidarOperator(GUI_BaseItem_T *sender)
{
    /* 反初始化电机图表缓冲区 */
    GUI_PolarGraphDeinit(&s_polarGraph);

    /* 清空整个屏幕 */
    GUI_LCD_FillColor(0, 0, g_LCD.Width, g_LCD.Height, GUI_BLACK);
    GUI_LCD_DrawBuffer(360, 0, 440, 480, (uint16_t*)gImage_image);
    
    /* 设置为停止模式 */
    Car_SetState(CAR_STATE_STOP);
    
    /* 恢复设置 */
    g_GUI_User.device.menuPainter.Height = g_LCD.Height;
    g_GUI_User.device.menuPainter.StartY = 0;
    g_GUI_User.device.updateAllFlag = TRUE;
    g_GUI_User.showPlotIndex = 0;
    g_GUI_User.dragonClicked = 1;
}

/**
 * @brief 开始显示遥控模式曲线
 */
void StartRemoteDebugOperator(GUI_BaseItem_T *sender)
{
    /* 设置小车状态 */
    Car_SetState(CAR_STATE_REMOTE);
    
    /* 绘图设置 */
    g_GUI_User.device.menuPainter.Height = g_LCD.Height;
    g_GUI_User.device.menuPainter.Width = 360;
    g_GUI_User.device.menuPainter.StartY = 0;
    g_GUI_User.device.updateAllFlag = TRUE;
    
    /* 绘图设置 */
    g_CarGraph.StartX = 360;
    g_CarGraph.StartY = 0;
    g_CarGraph.Width = 440;
    g_CarGraph.Height = 480;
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
 * @brief 结束显示曲线
 */
void StopRemoteDebugOperator(GUI_BaseItem_T *sender)
{
    /* 反初始化电机图表缓冲区 */
    GUI_CoordinateGraphDeinit(&g_CarGraph);

    /* 清空整个屏幕 */
    GUI_LCD_FillColor(0, 0, g_LCD.Width, g_LCD.Height, GUI_BLACK);
    GUI_LCD_DrawBuffer(360, 0, 440, 480, (uint16_t*)gImage_image);
    
    /* 设置小车状态 */
    Car_SetState(CAR_STATE_STOP);
    
    /* 恢复设置 */
    g_GUI_User.device.menuPainter.Height = g_LCD.Height;
    g_GUI_User.device.menuPainter.StartY = 0;
    g_GUI_User.device.updateAllFlag = TRUE;
    g_GUI_User.showPlotIndex = 0;
    g_GUI_User.dragonClicked = 1;
}

/**
 * @brief 开始显示遥控模式曲线
 */
static void StartShowMapperPlotDebugOperator(GUI_BaseItem_T *sender)
{
    /* 绘图设置 */
    g_MotorMapperGraph.StartX = 360;
    g_MotorMapperGraph.StartY = 0;
    g_MotorMapperGraph.Width = 440;
    g_MotorMapperGraph.Height = 480;
    g_GUI_User.showPlotIndex = 5; /* 电机图像 */
    g_Car.readMotorEncoderFlag = 1;
    
    /* 设置小车状态 */
    Car_SetState(CAR_STATE_STOP);
    
    /* 初始化电机图表缓冲区 */
    GUI_CoordinateGraphDeinit(&g_CarGraph);
    GUI_CoordinateGraphInit(&g_MotorMapperGraph);

    /* 清空曲线区域（菜单下方120像素区域） */
    GUI_LCD_FillColor(0, 0, g_LCD.Width, g_LCD.Height, GUI_BLACK);

    /* 在图像区域显示提示信息 */
    GUI_LCD_ShowString(0, 0, "正在初始化映射曲线...", GUI_WHITE, GUI_BLACK);
}

/**
 * @brief 结束显示曲线
 */
static void StopShowMapperPlotDebugOperator(GUI_BaseItem_T *sender)
{
    /* 反初始化电机图表缓冲区 */
    GUI_CoordinateGraphDeinit(&g_MotorMapperGraph);
    GUI_CoordinateGraphInit(&g_CarGraph);
    
    /* 设置小车状态 */
    Car_SetState(CAR_STATE_REMOTE);
    
    /* 绘图设置 */
    g_CarGraph.StartX = 360;
    g_CarGraph.StartY = 0;
    g_CarGraph.Width = 440;
    g_CarGraph.Height = 480;
    g_GUI_User.showPlotIndex = 4; /* 电机图像 */
    g_Car.readMotorEncoderFlag = 0;
    
    /* 清空速度 */
    for (uint8_t i = 0; i < REMOTE_MAX_INDEX; i++)
    {
        g_Car.stopMotorSpeed[i] = 0;
    }

    /* 清空整个屏幕 */
    GUI_LCD_FillColor(0, 0, g_LCD.Width, g_LCD.Height, GUI_BLACK);
}

/**
 * @brief 开始显示遥控模式曲线
 */
static void StartShowSilpPlotDebugOperator(GUI_BaseItem_T *sender)
{
    /* 绘图设置 */
    g_SlipGraph.StartX = 360;
    g_SlipGraph.StartY = 0;
    g_SlipGraph.Width = 440;
    g_SlipGraph.Height = 480;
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
 * @brief 结束显示曲线
 */
static void StopShowSilpPlotDebugOperator(GUI_BaseItem_T *sender)
{
    /* 反初始化电机图表缓冲区 */
    GUI_CoordinateGraphDeinit(&g_SlipGraph);
    GUI_CoordinateGraphInit(&g_CarGraph);
    
    /* 绘图设置 */
    g_CarGraph.StartX = 360;
    g_CarGraph.StartY = 0;
    g_CarGraph.Width = 440;
    g_CarGraph.Height = 480;
    g_GUI_User.showPlotIndex = 4; /* 电机图像 */
    g_Car.readMotorEncoderFlag = 0;
    
    /* 清空速度 */
    for (uint8_t i = 0; i < REMOTE_MAX_INDEX; i++)
    {
        g_Car.stopMotorSpeed[i] = 0;
    }

    /* 清空整个屏幕 */
    GUI_LCD_FillColor(0, 0, g_LCD.Width, g_LCD.Height, GUI_BLACK);
}

/**
 * @brief 开始陀螺仪调试
 */
static void StartImuDebugOperator(GUI_BaseItem_T *sender)
{
    /* 绘图设置 */
    g_GUI_User.device.menuPainter.Height = g_LCD.Height;
    g_GUI_User.device.menuPainter.Width = 360;
    g_GUI_User.device.menuPainter.StartY = 0;
    g_GUI_User.device.updateAllFlag = TRUE;
    g_ImuGraph.StartX = 360;
    g_ImuGraph.StartY = 0;
    g_ImuGraph.Width = 440;
    g_ImuGraph.Height = 480;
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
 * @brief 结束陀螺仪调试
 */
static void StopImuDebugOperator(GUI_BaseItem_T *sender)
{
    /* 恢复设置 */
    g_GUI_User.device.menuPainter.Height = g_LCD.Height;
    g_GUI_User.device.menuPainter.StartY = 0;
    g_GUI_User.device.updateAllFlag = TRUE;
    g_GUI_User.showPlotIndex = 0;

    /* 反初始化电机图表缓冲区 */
    GUI_CoordinateGraphDeinit(&g_ImuGraph);

    /* 清空整个屏幕 */
    GUI_LCD_FillColor(0, 0, g_LCD.Width, g_LCD.Height, GUI_BLACK);
    GUI_LCD_DrawBuffer(360, 0, 440, 480, (uint16_t*)gImage_image);
    g_GUI_User.dragonClicked = 1;
}

/**
 * @brief 详情界面调试
 */
static void StartDetailOperator(GUI_BaseItem_T *sender)
{
    /* 绘图设置 */
    g_GUI_User.device.menuPainter.Height = g_LCD.Height;
    g_GUI_User.device.menuPainter.Width = 360;
    g_GUI_User.device.menuPainter.StartY = 0;
    g_GUI_User.device.updateAllFlag = TRUE;
    g_DetailGraph.StartX = 360;
    g_DetailGraph.StartY = 0;
    g_DetailGraph.Width = 440;
    g_DetailGraph.Height = 480;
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
 * @brief 详情界面调试
 */
static void StopDetailOperator(GUI_BaseItem_T *sender)
{
    /* 恢复设置 */
    g_GUI_User.device.menuPainter.Height = g_LCD.Height;
    g_GUI_User.device.menuPainter.StartY = 0;
    g_GUI_User.device.updateAllFlag = TRUE;
    g_GUI_User.showPlotIndex = 0;

    /* 反初始化电机图表缓冲区 */
    GUI_CoordinateGraphDeinit(&g_DetailGraph);

    /* 清空整个屏幕 */
    GUI_LCD_FillColor(0, 0, g_LCD.Width, g_LCD.Height, GUI_BLACK);
    GUI_LCD_DrawBuffer(360, 0, 440, 480, (uint16_t*)gImage_image);
    g_GUI_User.dragonClicked = 1;
}

#ifdef __cplusplus
}
#endif

#endif
