#ifndef __BSP_LCD_H
#define __BSP_LCD_H

#include "bsp_system.h"
#include "bsp_lcd_data.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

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
/**
  * @brief  定义LCD方向枚举
  */
typedef enum __LCD_Direction_T
{
    LCD_HORIZONTAL = 0,     /* 水平 */
    LCD_REV_HORIZONTAL = 1, /* 水平反转 */
    LCD_VERTICAL = 2,       /* 垂直 */
    LCD_REV_VERTICAL = 3    /* 垂直反转 */
} LCD_Direction_T;

// 定义LCD方向枚举
/**
  * @brief  LCDFontSize类型定义
  */
typedef enum __LCD_FontSize_T
{
    LCD_FontSize12 = 12,  // 1206
    LCD_FontSize16 = 16,  // 1608
    LCD_FontSize24 = 24,  // 2412
    LCD_FontSize32 = 32,  // 3216
} LCD_FontSize_T;

// 定义LCD绘图方式
/**
  * @brief  LCDMonoFill类型定义
  */
typedef enum __LCD_MonoFill_T
{
    LCD_Cover = 0,        // 覆盖模式
    LCD_Transparent = 1,  // 透明模式
} LCD_MonoFill_T;

/* 函数声明 */
/**
  * @brief  初始化LCD，自动识别屏幕类型并选择对应驱动
  * @return 无返回值
  */
void LCD_Init(void);
extern void (*LCD_SetDirection)(LCD_Direction_T Direction);
extern void (*LCD_DrawPoint)(uint16_t x, uint16_t y, uint16_t color);
extern void (*LCD_ShowImage)(uint16_t x, uint16_t y, uint16_t Width, uint16_t Height, const uint8_t *image);
extern void (*LCD_Fill)(uint16_t StartX, uint16_t StartY, uint16_t Width, uint16_t Height, uint16_t color);
extern void (*LCD_ChangeMemoryAccess)(void);
extern void (*LCD_ShowMonoImage)(uint16_t X, uint16_t Y, uint16_t Width, uint16_t Height, const uint8_t *Image, uint16_t FontColor, uint16_t BlackColor);
extern void (*LCD_ON)(void);
extern void (*LCD_OFF)(void);

/**
  * @brief  LCD绘制单个点
  * @param  x 点的X坐标
  * @param  y 点的Y坐标
  * @param  color 点的颜色，16位RGB565格式
  * @return 无返回值
  */
void LCD_RGB_DrawPoint(uint16_t x, uint16_t y, uint16_t color);
/**
  * @brief  显示RGB565格式图像
  * @param  x 起始X坐标
  * @param  y 起始Y坐标
  * @param  Width 图像宽度
  * @param  Height 图像高度
  * @param  image 指向RGB565数据的指针（字节序：高位在前）
  * @return 无返回值
  */
void LCD_RGB_ShowImage(uint16_t x, uint16_t y, uint16_t Width, uint16_t Height, const uint8_t *image);
/**
  * @brief  填充指定矩形区域
  * @param  StartX 起始X坐标
  * @param  StartY 起始Y坐标
  * @param  Width 区域宽度
  * @param  Height 区域高度
  * @param  color RGB565填充颜色
  * @return 无返回值
  */
void LCD_RGB_Fill(uint16_t StartX, uint16_t StartY, uint16_t Width, uint16_t Height, uint16_t color);

// 显示函数
/**
  * @brief  设置LCD字体大小
  * @param  Size 字体大小
  * @return 无返回值
  */
void LCD_SetFontSize(LCD_FontSize_T Size);
/**
  * @brief  设置LCD单色图像填充模式
  * @param  Fill 填充模式
  * @return 无返回值
  */
void LCD_SetMonoFill(LCD_MonoFill_T Fill);
/**
  * @brief  显示ASCII字符
  * @param  X 起始X坐标
  * @param  Y 起始Y坐标
  * @param  ShowChar 待显示的字符
  * @param  FontColor 前景色
  * @param  BlackColor 参数说明
  * @return 无返回值
  */
void LCD_ShowChar(uint16_t X, uint16_t Y, uint8_t ShowChar, uint16_t FontColor, uint16_t BlackColor);
/**
  * @brief  显示字符串
  * @param  X 起始X坐标
  * @param  Y 起始Y坐标
  * @param  String 待显示的字符串
  * @param  FontColor 前景色
  * @param  BlackColor 参数说明
  * @return 无返回值
  */
void LCD_ShowString(uint16_t X, uint16_t Y, const char *String, uint16_t FontColor, uint16_t BlackColor);
/**
  * @brief  显示整数
  * @param  X 起始X坐标
  * @param  Y 起始Y坐标
  * @param  Number 待显示的整数
  * @param  Length 整数位数
  * @param  FontColor 前景色
  * @param  BackColor 背景色
  * @param  ShowSign 是否显示符号
  * @return 无返回值
  */
void LCD_ShowNumber(uint16_t X, uint16_t Y, int32_t Number, uint8_t Length, uint16_t FontColor, uint16_t BackColor, uint8_t ShowSign);
/**
  * @brief  显示十六进制数字
  * @param  X 起始X坐标
  * @param  Y 起始Y坐标
  * @param  Number 待显示的数字
  * @param  Length 显示位数
  * @param  FontColor 前景色
  * @param  BlackColor 参数说明
  * @return 无返回值
  */
void LCD_ShowHexNumber(int16_t X, int16_t Y, uint32_t Number, uint8_t Length, uint16_t FontColor, uint16_t BlackColor);
/**
  * @brief  显示二进制数字
  * @param  X 起始X坐标
  * @param  Y 起始Y坐标
  * @param  Number 待显示的数字
  * @param  Length 显示位数
  * @param  FontColor 前景色
  * @param  BlackColor 参数说明
  * @return 无返回值
  */
void LCD_ShowBinNumber(int16_t X, int16_t Y, uint32_t Number, uint8_t Length, uint16_t FontColor, uint16_t BlackColor);
/**
  * @brief  显示浮点数
  * @param  X 起始X坐标
  * @param  Y 起始Y坐标
  * @param  Number 待显示的浮点数
  * @param  IntLength 整数部分位数
  * @param  FraLength 小数部分位数
  * @param  FontColor 前景色
  * @param  BackColor 背景色
  * @param  showSign 参数说明
  * @return 无返回值
  */
void LCD_ShowFloatNumber(int16_t X, int16_t Y, double Number, uint8_t IntLength, uint8_t FraLength, uint16_t FontColor, uint16_t BackColor, uint8_t showSign);
/**
  * @brief  打印格式化字符串
  * @param  X 起始X坐标
  * @param  Y 起始Y坐标
  * @param  FontColor 前景色
  * @param  BlackColor 参数说明
  * @param  String 格式化字符串
  * @return 无返回值
  */
void LCD_Printf(uint16_t X, uint16_t Y, uint16_t FontColor, uint16_t BlackColor, const char *String, ...);

// 绘图函数
/**
  * @brief  画直线
  * @param  X0 起点X坐标
  * @param  Y0 起点Y坐标
  * @param  X1 终点X坐标
  * @param  Y1 终点Y坐标
  * @param  Color 直线颜色
  * @return 无返回值
  */
void LCD_DrawLine(uint16_t X0, uint16_t Y0, uint16_t X1, uint16_t Y1, uint16_t Color);
/**
  * @brief  画矩形
  * @param  X 起始X坐标
  * @param  Y 起始Y坐标
  * @param  Width 矩形宽度
  * @param  Height 矩形高度
  * @param  Color 矩形颜色
  * @return 无返回值
  */
void LCD_DrawRectangle(uint16_t X, uint16_t Y, uint16_t Width, uint16_t Height, uint16_t Color);
/**
  * @brief  画三角形
  * @param  X0 第一个顶点X坐标
  * @param  Y0 第一个顶点Y坐标
  * @param  X1 第二个顶点X坐标
  * @param  Y1 第二个顶点Y坐标
  * @param  X2 第三个顶点X坐标
  * @param  Y2 第三个顶点Y坐标
  * @param  Color 三角形颜色
  * @return 无返回值
  */
void LCD_DrawTriangle(uint16_t X0, uint16_t Y0, uint16_t X1, uint16_t Y1, uint16_t X2, uint16_t Y2, uint16_t Color);
/**
  * @brief  画多边形
  * @param  vx 顶点X坐标数组
  * @param  vy 顶点Y坐标数组
  * @param  n 顶点数
  * @param  Color 多边形颜色
  * @return 无返回值
  */
void LCD_DrawPoly(uint16_t vx[], uint16_t vy[], int n, uint16_t Color);
/**
  * @brief  绘制圆形
  * @param  x 圆心X坐标
  * @param  y 圆心Y坐标
  * @param  radius 圆半径
  * @param  color 圆形颜色
  * @return 无返回值
  */
void LCD_DrawCircle(uint16_t x, uint16_t y, uint16_t radius, uint16_t color);
/**
  * @brief  画椭圆
  * @param  X 椭圆中心X坐标
  * @param  Y 椭圆中心Y坐标
  * @param  A 椭圆长轴
  * @param  B 椭圆短轴
  * @param  Color 椭圆颜色
  * @return 无返回值
  */
void LCD_DrawEllipse(uint16_t X, uint16_t Y, uint16_t A, uint16_t B, uint16_t Color);
/**
  * @brief  LCDDrawArc（LCD_DrawArc）
  * @param  X 参数说明
  * @param  Y 参数说明
  * @param  Radius 参数说明
  * @param  StartAngle 参数说明
  * @param  EndAngle 参数说明
  * @param  Color 参数说明
  * @return 无返回值
  */
void LCD_DrawArc(uint16_t X, uint16_t Y, uint8_t Radius, int16_t StartAngle, int16_t EndAngle, uint16_t Color);
/**
  * @brief  画粗直线
  * @param  X0 起点X坐标
  * @param  Y0 起点Y坐标
  * @param  X1 终点X坐标
  * @param  Y1 终点Y坐标
  * @param  thickness 直线粗细
  * @param  Color 直线颜色
  * @return 无返回值
  */
void LCD_DrawThickLine(uint16_t X0, uint16_t Y0, uint16_t X1, uint16_t Y1, uint16_t thickness, uint16_t Color);

// DMA2D绘制函数
/**
  * @brief  使用DMA2D在内存之间复制一个矩形区域的RGB565图像数据
  * @param  x 目标区域起始X坐标
  * @param  y 目标区域起始Y坐标
  * @param  w 矩形区域宽度
  * @param  h 矩形区域高度
  * @param  src_ptr 源数据缓冲区指针
  * @param  dst_ptr 目标显示缓存指针
  * @param  lcd_width 目标缓存的行宽度
  * @return 无返回值
  */
void DMA2D_MemCopy(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint32_t *src_ptr, uint32_t *dst_ptr, uint16_t lcd_width);
/**
  * @brief  使用DMA2D在目标缓存中填充一个指定矩形区域为纯色（RGB565）
  * @param  x 填充区域起始X坐标
  * @param  y 填充区域起始Y坐标
  * @param  w 填充区域宽度
  * @param  h 填充区域高度
  * @param  color 填充颜色值（RGB565格式）
  * @param  dst_ptr 目标显示缓存指针
  * @param  lcd_width 目标缓存的行宽度
  * @return 无返回值
  */
void DMA2D_MemFill(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color, uint32_t *dst_ptr, uint16_t lcd_width);

/* 定义一个结构体，用于存储LCD设备的相关参数 */
/**
  * @brief  定义一个结构体，用于存储LCD设备的相关参数
  */
typedef struct __LCD_T
{
    volatile LCD_Direction_T Direction; /* 显示方向 */
    volatile LCD_FontSize_T FontSize;   // 字体大小
    volatile LCD_MonoFill_T MonoFill;   // 单色覆盖
    volatile uint16_t Height;           /* 显示高度 */
    volatile uint16_t Width;            /* 显示宽度 */
    volatile uint8_t FinishFlag;        /* 发送完成标志 */
    volatile uint8_t TftFlag;           /* 是否为TFT屏幕 */

    SPI_HandleTypeDef SPI; /* SPI_HandleTypeDef 结构体变量 */
    DMA_HandleTypeDef DMA; /* DMA_HandleTypeDef 结构体变量 */
} LCD_T;

extern LCD_T g_LCD;

#ifdef __cplusplus
}
#endif

#endif /* _LCD_H */
