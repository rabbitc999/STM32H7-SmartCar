#ifndef __OLED_H
#define __OLED_H

#include <stdint.h>
#include "bsp_oled_data.h"

/*参数宏定义*********************/

/*FontSize参数取值*/
/*此参数值不仅用于判断，而且用于计算横向字符偏移，默认值为字体像素宽度*/
#define OLED_8X16				8
#define OLED_6X8				6

/*IsFilled参数数值*/
#define OLED_UNFILLED			0
#define OLED_FILLED				1

/*********************参数宏定义*/


/*函数声明*********************/

/*显存控制函数*/
/**
 * @brief  清空 OLED 显存缓冲
 * @return 无返回值
 */
void OLED_Clear(void);
/**
 * @brief  清空Area
 * @param  X X 坐标或输入值
 * @param  Y Y 坐标或输入值
 * @param  Width 宽度
 * @param  Height 高度
 * @return 无返回值
 */
void OLED_ClearArea(int16_t X, int16_t Y, uint8_t Width, uint8_t Height);
/**
 * @brief  OLEDReverse处理
 * @return 无返回值
 */
void OLED_Reverse(void);
/**
 * @brief  OLEDReverseArea处理
 * @param  X X 坐标或输入值
 * @param  Y Y 坐标或输入值
 * @param  Width 宽度
 * @param  Height 高度
 * @return 无返回值
 */
void OLED_ReverseArea(int16_t X, int16_t Y, uint8_t Width, uint8_t Height);

/*显示函数*/
/**
 * @brief  显示Char
 * @param  X X 坐标或输入值
 * @param  Y Y 坐标或输入值
 * @param  Char Char 整数参数
 * @param  FontSize FontSize 整数参数
 * @return 无返回值
 */
void OLED_ShowChar(int16_t X, int16_t Y, char Char, uint8_t FontSize);
/**
 * @brief  显示字符串
 * @param  X X 坐标或输入值
 * @param  Y Y 坐标或输入值
 * @param  String 输入字符串
 * @param  FontSize FontSize 整数参数
 * @return 无返回值
 */
void OLED_ShowString(int16_t X, int16_t Y, char *String, uint8_t FontSize);
/**
 * @brief  显示Num
 * @param  X X 坐标或输入值
 * @param  Y Y 坐标或输入值
 * @param  Number Number 整数参数
 * @param  Length 缓冲区长度
 * @param  FontSize FontSize 整数参数
 * @return 无返回值
 */
void OLED_ShowNum(int16_t X, int16_t Y, uint32_t Number, uint8_t Length, uint8_t FontSize);
/**
 * @brief  显示SignedNum
 * @param  X X 坐标或输入值
 * @param  Y Y 坐标或输入值
 * @param  Number Number 整数参数
 * @param  Length 缓冲区长度
 * @param  FontSize FontSize 整数参数
 * @return 无返回值
 */
void OLED_ShowSignedNum(int16_t X, int16_t Y, int32_t Number, uint8_t Length, uint8_t FontSize);
/**
 * @brief  显示十六进制Num
 * @param  X X 坐标或输入值
 * @param  Y Y 坐标或输入值
 * @param  Number Number 整数参数
 * @param  Length 缓冲区长度
 * @param  FontSize FontSize 整数参数
 * @return 无返回值
 */
void OLED_ShowHexNum(int16_t X, int16_t Y, uint32_t Number, uint8_t Length, uint8_t FontSize);
/**
 * @brief  显示BinNum
 * @param  X X 坐标或输入值
 * @param  Y Y 坐标或输入值
 * @param  Number Number 整数参数
 * @param  Length 缓冲区长度
 * @param  FontSize FontSize 整数参数
 * @return 无返回值
 */
void OLED_ShowBinNum(int16_t X, int16_t Y, uint32_t Number, uint8_t Length, uint8_t FontSize);
/**
 * @brief  显示浮点数Num
 * @param  X X 坐标或输入值
 * @param  Y Y 坐标或输入值
 * @param  Number Number 浮点参数
 * @param  IntLength IntLength 整数参数
 * @param  FraLength FraLength 整数参数
 * @param  FontSize FontSize 整数参数
 * @return 无返回值
 */
void OLED_ShowFloatNum(int16_t X, int16_t Y, double Number, uint8_t IntLength, uint8_t FraLength, uint8_t FontSize);
/**
 * @brief  显示图像
 * @param  X X 坐标或输入值
 * @param  Y Y 坐标或输入值
 * @param  Width 宽度
 * @param  Height 高度
 * @param  Image Image 数据指针
 * @return 无返回值
 */
void OLED_ShowImage(int16_t X, int16_t Y, uint8_t Width, uint8_t Height, const uint8_t *Image);
/**
 * @brief  OLEDPrintf处理
 * @param  X X 坐标或输入值
 * @param  Y Y 坐标或输入值
 * @param  FontSize FontSize 整数参数
 * @param  format 格式化字符串
 * @return 无返回值
 */
void OLED_Printf(int16_t X, int16_t Y, uint8_t FontSize, char *format, ...);

/*绘图函数*/
/**
 * @brief  绘制点
 * @param  X X 坐标或输入值
 * @param  Y Y 坐标或输入值
 * @return 无返回值
 */
void OLED_DrawPoint(int16_t X, int16_t Y);
/**
 * @brief  获取点
 * @param  X X 坐标或输入值
 * @param  Y Y 坐标或输入值
 * @return 返回状态码，0 表示成功
 */
uint8_t OLED_GetPoint(int16_t X, int16_t Y);
/**
 * @brief  绘制Line
 * @param  X0 X0 整数参数
 * @param  Y0 Y0 整数参数
 * @param  X1 左上角 X 坐标
 * @param  Y1 左上角 Y 坐标
 * @return 无返回值
 */
void OLED_DrawLine(int16_t X0, int16_t Y0, int16_t X1, int16_t Y1);
/**
 * @brief  绘制Rectangle
 * @param  X X 坐标或输入值
 * @param  Y Y 坐标或输入值
 * @param  Width 宽度
 * @param  Height 高度
 * @param  IsFilled IsFilled 整数参数
 * @return 无返回值
 */
void OLED_DrawRectangle(int16_t X, int16_t Y, uint8_t Width, uint8_t Height, uint8_t IsFilled);
/**
 * @brief  绘制Triangle
 * @param  X0 X0 整数参数
 * @param  Y0 Y0 整数参数
 * @param  X1 左上角 X 坐标
 * @param  Y1 左上角 Y 坐标
 * @param  X2 右下角 X 坐标
 * @param  Y2 右下角 Y 坐标
 * @param  IsFilled IsFilled 整数参数
 * @return 无返回值
 */
void OLED_DrawTriangle(int16_t X0, int16_t Y0, int16_t X1, int16_t Y1, int16_t X2, int16_t Y2, uint8_t IsFilled);
/**
 * @brief  绘制Circle
 * @param  X X 坐标或输入值
 * @param  Y Y 坐标或输入值
 * @param  Radius Radius 整数参数
 * @param  IsFilled IsFilled 整数参数
 * @return 无返回值
 */
void OLED_DrawCircle(int16_t X, int16_t Y, uint8_t Radius, uint8_t IsFilled);
/**
 * @brief  绘制Ellipse
 * @param  X X 坐标或输入值
 * @param  Y Y 坐标或输入值
 * @param  A 第一个输入值
 * @param  B 第二个输入值
 * @param  IsFilled IsFilled 整数参数
 * @return 无返回值
 */
void OLED_DrawEllipse(int16_t X, int16_t Y, uint8_t A, uint8_t B, uint8_t IsFilled);
/**
 * @brief  绘制Arc
 * @param  X X 坐标或输入值
 * @param  Y Y 坐标或输入值
 * @param  Radius Radius 整数参数
 * @param  StartAngle StartAngle 整数参数
 * @param  EndAngle EndAngle 整数参数
 * @param  IsFilled IsFilled 整数参数
 * @return 无返回值
 */
void OLED_DrawArc(int16_t X, int16_t Y, uint8_t Radius, int16_t StartAngle, int16_t EndAngle, uint8_t IsFilled);

/*********************函数声明*/

#endif


/*****************江协科技|版权所有****************/
/*****************jiangxiekeji.com*****************/
