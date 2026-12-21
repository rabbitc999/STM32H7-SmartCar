#ifndef __PCA9685_H
#define __PCA9685_H

#include "bsp_system.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
  * @brief  PCA9685初始化函数（复位并设置200Hz PWM频率，关闭各通道输出）
  * @return 无返回值
  */
void PCA9685_Init(void);
/**
  * @brief  PCA9685写入（PCA9685_Write）
  * @param  addr 参数说明
  * @param  data 参数说明
  * @return 无返回值
  */
void PCA9685_Write(uint8_t addr, uint8_t data);
/**
  * @brief  PCA9685读取（PCA9685_Read）
  * @param  addr 参数说明
  * @return 返回处理结果
  */
uint8_t PCA9685_Read(uint8_t addr);
/**
  * @brief  PCA9685设置PWM（PCA9685_SetPWM）
  * @param  num 参数说明
  * @param  on 参数说明
  * @param  off 参数说明
  * @return 无返回值
  */
void PCA9685_SetPWM(uint8_t num, uint32_t on, uint32_t off);
/**
  * @brief  PCA9685设置PWM频率函数
  * @param  freq PWM频率，单位为赫兹
  * @return 无返回值
  */
void PCA9685_SetFreq(float freq);

#ifdef __cplusplus
}
#endif

#endif