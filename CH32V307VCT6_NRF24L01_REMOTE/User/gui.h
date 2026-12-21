#ifndef __REMOTE_GUI_H
#define __REMOTE_GUI_H

#include <bsp_battery.h>
#include <bsp_nrf24l01.h>
#include <bsp_oled.h>
#include <time.h>

/* 页面初始化函数声明 */
typedef enum tagGUIPage_T
{
    GUI_PAGE_MAIN = 0,
    GUI_PAGE_REMOTE,
    GUI_PAGE_COUNT
} GUIPage_T;

typedef struct __GUI_Page_T {
    void (*Init)(void *Param);
    void (*Display)(void *Param);
    void *Param;
} GUI_Page_T;

// 小车状态定义
typedef enum __CarState_T
{
    CAR_STATE_STOP = 0,  /* 停止模式 */
    CAR_STATE_REMOTE,    /* 遥控模式 */
    CAR_STATE_AVOIDANCE, /* 避障模式 */
    CAR_STATE_COUNT,     /* 模式个数 */
} CarState_T;

// NRF控制模式
typedef enum __NRF24L01_Mode
{
    NRF24L01_SET_MODE_SERVO,
    NRF24L01_SET_MODE_LIGHT,
    NRF24L01_SET_MODE_SPEED,
    NRF24L01_SET_MODE_COUNT
} NRF24L01_Mode;

/* GUI显示数据结构体 */
typedef struct __GuiData_T
{
    uint8_t lightBrightness;        // 灯光亮度
    uint8_t lightBrightnessNear;    // 灯光亮度 (近光灯)
    uint8_t setMode;                // 设置模式标志 (位0-1)
    uint8_t carState;               // 小车状态标志 (位2-3)
    uint8_t conditionBeep;          // 条件蜂鸣标志1 (位4)
    uint8_t conditionCancel;        // 条件蜂鸣标志2 (位5)
    uint8_t imuStatic;              // IMU静态标志 (位6)
    uint8_t servoControl;           // 舵机控制标志 (位7-8)
    float servoA;                   // 舵机A（云台）
    float servoB;                   // 舵机B（偏移）
    float yaw;                      // 偏航角（度）
    float pitch;                    // 俯仰角（度）
    float roll;                     // 翻滚角（度）
    float speedT;                   // 前进速度
    float speedX;                   // 横向速度
    float poseX;                    // X坐标
    float poseY;                    // Y坐标
    time_t timestamp;               // UTC时间戳
    float batteryVoltage;           // 电池电压
    float frontUltraSonicDistance;  // 前超声波距离
    float backUltraSonicDistance;   // 后超声波距离

    uint8_t useImuSet;  // 是否使用IMU体感设置
} GuiData_T;

/* 外部变量声明 */
extern GuiData_T g_GuiData;

/* 函数声明 */

/* 函数声明 */
/**
 * @brief 界面初始化。
 * @return 无返回值
 */
void GUI_Init(void);
/**
 * @brief 界面显示。
 * @return 无返回值
 */
void GUI_Display(void);
/**
 * @brief 界面 SwitchPage。
 * @param page 输入参数。
 * @param Param 输入参数。
 * @return 无返回值
 */
void GUI_SwitchPage(GUIPage_T page, void *Param);

/**
 * @brief 界面 InitMainPage。
 * @param Param 输入参数。
 * @return 无返回值
 */
void GUI_InitMainPage(void *Param);
/**
 * @brief 界面 DisplayMainPage。
 * @param Param 输入参数。
 * @return 无返回值
 */
void GUI_DisplayMainPage(void *Param);

/**
 * @brief 界面 InitRemotePage。
 * @param Param 输入参数。
 * @return 无返回值
 */
void GUI_InitRemotePage(void *Param);
/**
 * @brief 界面 DisplayRemotePage。
 * @param Param 输入参数。
 * @return 无返回值
 */
void GUI_DisplayRemotePage(void *Param);

struct tm GUI_ConvertTimestamp(time_t timestamp);
/**
 * @brief 界面 UpdateData。
 * @param rxPacket 输入参数。
 * @return 无返回值
 */
void GUI_UpdateData(uint8_t *rxPacket);

/**
 * @brief 界面初始化。
 * @return 无返回值
 */
void GUI_Init(void);

#define MIN(a, b)               ((a) < (b) ? (a) : (b))
#define BLACK(x, exp)           (((x) / (exp) % 10 == 0) ? ' ' : ((x) / (exp) % 10 + '0'))

#endif
