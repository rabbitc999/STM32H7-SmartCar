#ifndef __BSP_BATTERY_H
#define __BSP_BATTERY_H

#include "bsp_system.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
  * @brief  初始化电池电压检测所需的ADC模块
  * @return 无返回值
  */
void Battery_Init(void);
/**
  * @brief  获取电池电压值（启动一次ADC转换并读取）
  * @return 返回处理结果
  */
float Battery_GetVoltage(void);
/**
  * @brief  根据电压计算SOC（电池电量百分比），采用电压-SOC特征表线性插值
  * @param  voltage 电池电压
  * @return 返回处理结果
  */
uint8_t Battery_GetPercent(float voltage);

#ifdef __cplusplus
}
#endif

#endif