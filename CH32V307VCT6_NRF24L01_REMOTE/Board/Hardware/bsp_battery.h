/*
 * ICM42688.h
 *
 *  Created on: 2026年5月1日
 *      Author: rabbitc
 */

#ifndef HARDWARE_BSP_BATTERY_H_
#define HARDWARE_BSP_BATTERY_H_

#include "bsp_periph.h"

#include "../../Library/inc/ch32v30x.h"

#ifdef __cplusplus
extern "C" {
#endif

/* 函数声明 */
/**
 * @brief Battery初始化。
 * @return 无返回值
 */
void Battery_Init(void);
/**
 * @brief BatteryGetVal。
 * @return 函数执行结果。
 */
float Battery_GetVal(void);
/**
 * @brief BatteryGetPercent。
 * @param voltage 输入参数。
 * @return 函数执行结果。
 */
uint8_t Battery_GetPercent(float voltage);

#ifdef __cplusplus
}
#endif

#endif /* HARDWARE_ICM42688_H_ */
