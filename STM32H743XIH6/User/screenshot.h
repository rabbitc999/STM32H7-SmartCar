#ifndef __SCREENSHOT_H
#define __SCREENSHOT_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SCREEN_SELECT_MAIN_WINDOWS   0
#define SCREEN_SELECT_OLED_WINDOWS_1 1
#define SCREEN_SELECT_OLED_WINDOWS_2 2
    
/**
 * @brief  运行截图
 * @param  filename 文件名
 * @param  filenameSize filenameSize 整数参数
 * @param  selected 选择项
 * @return 返回状态码，0 表示成功
 */
uint32_t Screenshot_Run(char* filename, uint32_t filenameSize, uint8_t selected);
/**
 * @brief  绘制缓冲区
 * @param  x X 坐标或输入值
 * @param  y Y 坐标或输入值
 * @param  buffer 数据缓冲区
 * @param  Width 宽度
 * @param  Height 高度
 * @return 无返回值
 */
void Screenshot_BufferDrawBuffer(uint16_t x, uint16_t y, const uint8_t *buffer, uint16_t Width, uint16_t Height);
/**
 * @brief  填充颜色
 * @param  x X 坐标或输入值
 * @param  y Y 坐标或输入值
 * @param  Width 宽度
 * @param  Height 高度
 * @param  color 颜色值
 * @return 无返回值
 */
void Screenshot_BufferFillColor(uint16_t x, uint16_t y, uint16_t Width, uint16_t Height, uint32_t color);
/**
 * @brief  绘制点
 * @param  x X 坐标或输入值
 * @param  y Y 坐标或输入值
 * @param  color 颜色值
 * @return 无返回值
 */
void Screenshot_BufferDrawPoint(uint16_t x, uint16_t y, uint32_t color);
/**
 * @brief  绘制缓冲区
 * @param  x X 坐标或输入值
 * @param  y Y 坐标或输入值
 * @param  buffer 数据缓冲区
 * @param  Width 宽度
 * @param  Height 高度
 * @return 无返回值
 */
void Screenshot_OLED_BufferDrawBuffer(uint16_t x, uint16_t y, const uint8_t *buffer, uint16_t Width, uint16_t Height);
/**
 * @brief  填充颜色
 * @param  x X 坐标或输入值
 * @param  y Y 坐标或输入值
 * @param  Width 宽度
 * @param  Height 高度
 * @param  color 颜色值
 * @return 无返回值
 */
void Screenshot_OLED_BufferFillColor(uint16_t x, uint16_t y, uint16_t Width, uint16_t Height, uint32_t color);
/**
 * @brief  绘制点
 * @param  x X 坐标或输入值
 * @param  y Y 坐标或输入值
 * @param  color 颜色值
 * @return 无返回值
 */
void Screenshot_OLED_BufferDrawPoint(uint16_t x, uint16_t y, uint32_t color);

#ifdef __cplusplus
}
#endif

#endif /* MOTOR_CONTROL_H */
