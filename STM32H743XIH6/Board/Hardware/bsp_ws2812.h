#ifndef __BSP_WS2812_H
#define __BSP_WS2812_H

#include "bsp_system.h"

#include <stdio.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
  * @brief  初始化WS2812驱动（配置GPIO并默认熄灭所有LED）
  * @return 无返回值
  */
void WS2812_Init(void);
/**
  * @brief  更新LED显示（发送所有LED数据）
  * @return 无返回值
  */
void WS2812_Update(void);
/**
  * @brief  设置LED颜色(RGB格式)
  * @param  led_id LED编号（一共有2个LED，编号范围0-1）
  * @param  r 红色亮度（0-255）
  * @param  g 绿色亮度（0-255）
  * @param  b 蓝色亮度（0-255）
  * @return 无返回值
  */
void WS2812_SetRGB(uint8_t led_id, uint8_t r, uint8_t g, uint8_t b);
/**
  * @brief  设置LED颜色（24bit颜色格式）
  * @param  led_id LED编号（一共有2个LED，编号范围0-1）
  * @param  color 24bit颜色
  * @return 无返回值
  */
void WS2812_Set(uint8_t led_id, uint32_t color);
/**
  * @brief  设置所有LED颜色（24bit颜色格式）
  * @param  color 24bit颜色
  * @return 无返回值
  */
void WS2812_SetAll(uint32_t color);

#ifdef __cplusplus
}
#endif

#endif