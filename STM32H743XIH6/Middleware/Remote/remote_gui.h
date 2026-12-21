#ifndef __REMOTE_RemoteGUI_H
#define __REMOTE_RemoteGUI_H

#include <time.h>
#include "bsp_oled.h"
#include "bsp_nrf24l01.h"
#include "car.h"
#include "imu.h"
#include "gui.h"

/* 函数声明 */
/**
 * @brief  初始化遥控器图形界面
 * @return 无返回值
 */
void RemoteGUI_Init(void);
/**
 * @brief  更新数据
 * @param  rxPacket rxPacket 数据指针
 * @return 无返回值
 */
void RemoteGUI_UpdateData(uint8_t *rxPacket);
/**
 * @brief  遥控器界面绘制入口
 * @return 无返回值
 */
void RemoteGUI_Display(void);
/**
 * @brief  遥控器按键事件处理
 * @return 无返回值
 */
void RemoteGUI_KeyHandle(void);
/**
 * @brief  转换Timestamp
 * @param  timestamp 时间戳（微秒）
 * @param  tmStruct tmStruct 数据指针
 * @return 无返回值
 */
void RemoteGUI_ConvertTimestamp(time_t timestamp, struct tm *tmStruct);

/**
 * @brief  遥控器主屏幕绘制
 * @return 无返回值
 */
void RemoteGUI_DisplayMainScreen(void);
/**
 * @brief  遥控器状态屏幕绘制
 * @return 无返回值
 */
void RemoteGUI_DisplayRemoteScreen(void);

#endif
