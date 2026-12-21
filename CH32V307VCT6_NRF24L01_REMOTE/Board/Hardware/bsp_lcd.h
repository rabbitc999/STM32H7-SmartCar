/*
 * LCD.h
 *
 *  Created on: 2026年5月1日
 *      Author: rabbitc
 */

#ifndef HARDWARE_BSP_LCD_H_
#define HARDWARE_BSP_LCD_H_

#include "bsp_periph.h"
#include "ch32v30x.h"

/* RGB565格式颜色定义 (16位) */
#define LCD_WHITE         0xFFFF
#define LCD_BLACK         0x0000
#define LCD_BLUE          0x001F
#define LCD_BRED          0XF81F
#define LCD_RED           0xF800
#define LCD_MAGENTA       0xF81F
#define LCD_GREEN         0x07E0
#define LCD_CYAN          0x7FFF
#define LCD_YELLOW        0xFFE0
#define LCD_BROWN         0XBC40 /* 棕色 */
#define LCD_GRAY          0X8430 /* 灰色 */
#define LCD_DARK_BLUE     0X01CF /* 深蓝色 */
#define LCD_LIGHT_BLUE    0X7D7C /* 浅蓝色 */
#define LCD_GRAY_BLUE     0X5458 /* 灰蓝色 */
#define LCD_LIGHT_GREEN   0X841F /* 浅绿色 */
#define LCD_LIGHT_RED     0XF810 /* 浅红色 - 248,8,0 */
#define LCD_LIGHT_YELLOW  0XFFF0 /* 浅黄色 - 255,255,0 */
#define LCD_LIGHT_MAGENTA 0XF81F /* 浅洋红色 - 248,8,255 */
#define LCD_LIGHT_CYAN    0X07FF /* 浅青色 - 0,255,255 */

/* 定义LCD方向枚举 */
typedef enum tagLCD_Direction_T
{
    LCD_HORIZONTAL = 0,     /* 水平 */
    LCD_REV_HORIZONTAL = 1, /* 水平反转 */
    LCD_VERTICAL = 2,       /* 垂直 */
    LCD_REV_VERTICAL = 3    /* 垂直反转 */
} LCD_Direction_T;

// 定义LCD方向枚举
typedef enum tagLCD_FontSize_T
{
    LCD_FontSize12 = 12,  // 1206
    LCD_FontSize16 = 16,  // 1608
    LCD_FontSize24 = 24,  // 2412
    LCD_FontSize32 = 32,  // 3216
} LCD_FontSize_T;

// 定义LCD绘图方式
typedef enum tagLCD_MonoFill_T
{
    LCD_Cover = 0,        // 覆盖模式
    LCD_Transparent = 1,  // 透明模式
} LCD_MonoFill_T;

/* 函数声明 */
/**
 * @brief LCD初始化。
 * @return 无返回值
 */
void LCD_Init(void);
/**
 * @brief LCDSetDirection。
 * @param Direction 输入参数。
 * @return 无返回值
 */
void LCD_SetDirection(LCD_Direction_T Direction);
/**
 * @brief LCDDrawPoint。
 * @param x 输入参数。
 * @param y 输入参数。
 * @param color 输入参数。
 * @return 无返回值
 */
void LCD_DrawPoint(uint16_t x, uint16_t y, uint16_t color);
/**
 * @brief LCDShowImage。
 * @param x 输入参数。
 * @param y 输入参数。
 * @param Width 输入参数。
 * @param Height 输入参数。
 * @param image 输入参数。
 * @return 无返回值
 */
void LCD_ShowImage(uint16_t x, uint16_t y, uint16_t Width, uint16_t Height, const uint8_t *image);
/**
 * @brief LCDFill。
 * @param StartX 输入参数。
 * @param StartY 输入参数。
 * @param Width 输入参数。
 * @param Height 输入参数。
 * @param color 输入参数。
 * @return 无返回值
 */
void LCD_Fill(uint16_t StartX, uint16_t StartY, uint16_t Width, uint16_t Height, uint16_t color);
/**
 * @brief LCDChangeMemoryAccess。
 * @return 无返回值
 */
void LCD_ChangeMemoryAccess(void);
/**
 * @brief LCDSetFontSize。
 * @param Size 输入参数。
 * @return 无返回值
 */
void LCD_SetFontSize(LCD_FontSize_T Size);
/**
 * @brief LCDSetMonoFill。
 * @param Fill 输入参数。
 * @return 无返回值
 */
void LCD_SetMonoFill(LCD_MonoFill_T Fill);

// 显示函数
/**
 * @brief LCDShowChar。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param ShowChar 输入参数。
 * @param FontColor 输入参数。
 * @param BlackColor 输入参数。
 * @return 无返回值
 */
void LCD_ShowChar(uint16_t X, uint16_t Y, uint8_t ShowChar, uint16_t FontColor, uint16_t BlackColor);
/**
 * @brief LCDShowString。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param String 输入参数。
 * @param FontColor 输入参数。
 * @param BlackColor 输入参数。
 * @return 无返回值
 */
void LCD_ShowString(uint16_t X, uint16_t Y, const char *String, uint16_t FontColor, uint16_t BlackColor);
/**
 * @brief LCDShowNumber。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param Number 输入参数。
 * @param Length 输入参数。
 * @param FontColor 输入参数。
 * @param BackColor 输入参数。
 * @param ShowSign 输入参数。
 * @return 无返回值
 */
void LCD_ShowNumber(uint16_t X, uint16_t Y, int32_t Number, uint8_t Length, uint16_t FontColor, uint16_t BackColor, uint8_t ShowSign);
/**
 * @brief LCDShowHexNumber。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param Number 输入参数。
 * @param Length 输入参数。
 * @param FontColor 输入参数。
 * @param BlackColor 输入参数。
 * @return 无返回值
 */
void LCD_ShowHexNumber(int16_t X, int16_t Y, uint32_t Number, uint8_t Length, uint16_t FontColor, uint16_t BlackColor);
/**
 * @brief LCDShowBinNumber。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param Number 输入参数。
 * @param Length 输入参数。
 * @param FontColor 输入参数。
 * @param BlackColor 输入参数。
 * @return 无返回值
 */
void LCD_ShowBinNumber(int16_t X, int16_t Y, uint32_t Number, uint8_t Length, uint16_t FontColor, uint16_t BlackColor);
/**
 * @brief LCDShowFloatNumber。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param Number 输入参数。
 * @param IntLength 输入参数。
 * @param FraLength 输入参数。
 * @param FontColor 输入参数。
 * @param BackColor 输入参数。
 * @param showSign 输入参数。
 * @return 无返回值
 */
void LCD_ShowFloatNumber(int16_t X, int16_t Y, double Number, uint8_t IntLength, uint8_t FraLength, uint16_t FontColor, uint16_t BackColor, uint8_t showSign);
/**
 * @brief LCDShowMonoImage。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param Width 输入参数。
 * @param Height 输入参数。
 * @param Image 输入参数。
 * @param FontColor 输入参数。
 * @param BlackColor 输入参数。
 * @return 无返回值
 */
void LCD_ShowMonoImage(uint16_t X, uint16_t Y, uint16_t Width, uint16_t Height, const uint8_t *Image, uint16_t FontColor, uint16_t BlackColor);
/**
 * @brief LCDPrintf。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param FontColor 输入参数。
 * @param BlackColor 输入参数。
 * @param String 输入参数。
 * @return 无返回值
 */
void LCD_Printf(uint16_t X, uint16_t Y, uint16_t FontColor, uint16_t BlackColor, const char *String, ...);

// 绘图函数
/**
 * @brief LCDDrawLine。
 * @param X0 输入参数。
 * @param Y0 输入参数。
 * @param X1 输入参数。
 * @param Y1 输入参数。
 * @param Color 输入参数。
 * @return 无返回值
 */
void LCD_DrawLine(uint16_t X0, uint16_t Y0, uint16_t X1, uint16_t Y1, uint16_t Color);
/**
 * @brief LCDDrawRectangle。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param Width 输入参数。
 * @param Height 输入参数。
 * @param Color 输入参数。
 * @return 无返回值
 */
void LCD_DrawRectangle(uint16_t X, uint16_t Y, uint16_t Width, uint16_t Height, uint16_t Color);
/**
 * @brief LCDDrawTriangle。
 * @param X0 输入参数。
 * @param Y0 输入参数。
 * @param X1 输入参数。
 * @param Y1 输入参数。
 * @param X2 输入参数。
 * @param Y2 输入参数。
 * @param Color 输入参数。
 * @return 无返回值
 */
void LCD_DrawTriangle(uint16_t X0, uint16_t Y0, uint16_t X1, uint16_t Y1, uint16_t X2, uint16_t Y2, uint16_t Color);
/**
 * @brief LCDDrawPoly。
 * @param n 输入参数。
 * @param Color 输入参数。
 * @return 无返回值
 */
void LCD_DrawPoly(uint16_t vx[], uint16_t vy[], int n, uint16_t Color);
/**
 * @brief LCDDrawCircle。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param Radius 输入参数。
 * @param Color 输入参数。
 * @return 无返回值
 */
void LCD_DrawCircle(uint16_t X, uint16_t Y, uint16_t Radius, uint16_t Color);
/**
 * @brief LCDDrawEllipse。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param A 输入参数。
 * @param B 输入参数。
 * @param Color 输入参数。
 * @return 无返回值
 */
void LCD_DrawEllipse(uint16_t X, uint16_t Y, uint16_t A, uint16_t B, uint16_t Color);
/**
 * @brief LCDDrawThickLine。
 * @param X0 输入参数。
 * @param Y0 输入参数。
 * @param X1 输入参数。
 * @param Y1 输入参数。
 * @param thickness 输入参数。
 * @param Color 输入参数。
 * @return 无返回值
 */
void LCD_DrawThickLine(uint16_t X0, uint16_t Y0, uint16_t X1, uint16_t Y1, uint16_t thickness, uint16_t Color);


/* 定义一个结构体，用于存储LCD设备的相关参数 */
typedef struct tagLCD_T
{
    volatile LCD_Direction_T Direction;   /* 显示方向 */
    volatile LCD_FontSize_T FontSize;     // 字体大小
    volatile LCD_MonoFill_T MonoFill;     // 单色覆盖
    volatile uint16_t Height;             /* 显示高度 */
    volatile uint16_t Width;              /* 显示宽度 */
    volatile uint8_t FinishFlag;          /* 发送完成标志 */
} LCD_T;

extern LCD_T g_LCD;


#endif /* HARDWARE_BSP_LCD_H_ */
