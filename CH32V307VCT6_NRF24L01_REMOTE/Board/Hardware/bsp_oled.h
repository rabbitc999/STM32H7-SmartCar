#ifndef __OLED_H
#define __OLED_H

#include "bsp_oled_data.h"
#include "bsp_periph.h"
#include <stdint.h>

/*参数宏定义*********************/

/*FontSize参数取值*/
/*此参数值不仅用于判断，而且用于计算横向字符偏移，默认值为字体像素宽度*/
#define OLED_8X16               8
#define OLED_6X8                6

/*IsFilled参数数值*/
#define OLED_UNFILLED           0
#define OLED_FILLED             1

/*********************参数宏定义*/


/*函数声明*********************/

/*初始化函数*/
/**
 * @brief OLED初始化。
 * @return 无返回值
 */
void OLED_Init(void);

/*更新函数*/
/**
 * @brief OLED更新。
 * @return 无返回值
 */
void OLED_Update(void);
/**
 * @brief OLEDUpdateArea。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param Width 输入参数。
 * @param Height 输入参数。
 * @return 无返回值
 */
void OLED_UpdateArea(int16_t X, int16_t Y, uint8_t Width, uint8_t Height);

/*显存控制函数*/
/**
 * @brief OLED清除。
 * @return 无返回值
 */
void OLED_Clear(void);
/**
 * @brief OLEDClearArea。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param Width 输入参数。
 * @param Height 输入参数。
 * @return 无返回值
 */
void OLED_ClearArea(int16_t X, int16_t Y, uint8_t Width, uint8_t Height);
/**
 * @brief OLEDReverse。
 * @return 无返回值
 */
void OLED_Reverse(void);
/**
 * @brief OLEDReverseArea。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param Width 输入参数。
 * @param Height 输入参数。
 * @return 无返回值
 */
void OLED_ReverseArea(int16_t X, int16_t Y, uint8_t Width, uint8_t Height);

/*显示函数*/
/**
 * @brief OLEDShowChar。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param Char 输入参数。
 * @param FontSize 输入参数。
 * @return 无返回值
 */
void OLED_ShowChar(int16_t X, int16_t Y, char Char, uint8_t FontSize);
/**
 * @brief OLEDShowString。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param String 输入参数。
 * @param FontSize 输入参数。
 * @return 无返回值
 */
void OLED_ShowString(int16_t X, int16_t Y, char *String, uint8_t FontSize);
/**
 * @brief OLEDShowNum。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param Number 输入参数。
 * @param Length 输入参数。
 * @param FontSize 输入参数。
 * @return 无返回值
 */
void OLED_ShowNum(int16_t X, int16_t Y, uint32_t Number, uint8_t Length, uint8_t FontSize);
/**
 * @brief OLEDShowSignedNum。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param Number 输入参数。
 * @param Length 输入参数。
 * @param FontSize 输入参数。
 * @return 无返回值
 */
void OLED_ShowSignedNum(int16_t X, int16_t Y, int32_t Number, uint8_t Length, uint8_t FontSize);
/**
 * @brief OLEDShowHexNum。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param Number 输入参数。
 * @param Length 输入参数。
 * @param FontSize 输入参数。
 * @return 无返回值
 */
void OLED_ShowHexNum(int16_t X, int16_t Y, uint32_t Number, uint8_t Length, uint8_t FontSize);
/**
 * @brief OLEDShowBinNum。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param Number 输入参数。
 * @param Length 输入参数。
 * @param FontSize 输入参数。
 * @return 无返回值
 */
void OLED_ShowBinNum(int16_t X, int16_t Y, uint32_t Number, uint8_t Length, uint8_t FontSize);
/**
 * @brief OLEDShowFloatNum。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param Number 输入参数。
 * @param IntLength 输入参数。
 * @param FraLength 输入参数。
 * @param FontSize 输入参数。
 * @return 无返回值
 */
void OLED_ShowFloatNum(int16_t X, int16_t Y, double Number, uint8_t IntLength, uint8_t FraLength, uint8_t FontSize);
/**
 * @brief OLEDShowImage。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param Width 输入参数。
 * @param Height 输入参数。
 * @param Image 输入参数。
 * @return 无返回值
 */
void OLED_ShowImage(int16_t X, int16_t Y, uint8_t Width, uint8_t Height, const uint8_t *Image);
/**
 * @brief OLEDPrintf。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param FontSize 输入参数。
 * @param format 输入参数。
 * @return 无返回值
 */
void OLED_Printf(int16_t X, int16_t Y, uint8_t FontSize, char *format, ...);

/*绘图函数*/
/**
 * @brief OLEDDrawPoint。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @return 无返回值
 */
void OLED_DrawPoint(int16_t X, int16_t Y);
/**
 * @brief OLEDGetPoint。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @return 函数执行结果。
 */
uint8_t OLED_GetPoint(int16_t X, int16_t Y);
/**
 * @brief OLEDDrawLine。
 * @param X0 输入参数。
 * @param Y0 输入参数。
 * @param X1 输入参数。
 * @param Y1 输入参数。
 * @return 无返回值
 */
void OLED_DrawLine(int16_t X0, int16_t Y0, int16_t X1, int16_t Y1);
/**
 * @brief OLEDDrawRectangle。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param Width 输入参数。
 * @param Height 输入参数。
 * @param IsFilled 输入参数。
 * @return 无返回值
 */
void OLED_DrawRectangle(int16_t X, int16_t Y, uint8_t Width, uint8_t Height, uint8_t IsFilled);
/**
 * @brief OLEDDrawTriangle。
 * @param X0 输入参数。
 * @param Y0 输入参数。
 * @param X1 输入参数。
 * @param Y1 输入参数。
 * @param X2 输入参数。
 * @param Y2 输入参数。
 * @param IsFilled 输入参数。
 * @return 无返回值
 */
void OLED_DrawTriangle(int16_t X0, int16_t Y0, int16_t X1, int16_t Y1, int16_t X2, int16_t Y2, uint8_t IsFilled);
/**
 * @brief OLEDDrawCircle。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param Radius 输入参数。
 * @param IsFilled 输入参数。
 * @return 无返回值
 */
void OLED_DrawCircle(int16_t X, int16_t Y, uint8_t Radius, uint8_t IsFilled);
/**
 * @brief OLEDDrawEllipse。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param A 输入参数。
 * @param B 输入参数。
 * @param IsFilled 输入参数。
 * @return 无返回值
 */
void OLED_DrawEllipse(int16_t X, int16_t Y, uint8_t A, uint8_t B, uint8_t IsFilled);
/**
 * @brief OLEDDrawArc。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param Radius 输入参数。
 * @param StartAngle 输入参数。
 * @param EndAngle 输入参数。
 * @param IsFilled 输入参数。
 * @return 无返回值
 */
void OLED_DrawArc(int16_t X, int16_t Y, uint8_t Radius, int16_t StartAngle, int16_t EndAngle, uint8_t IsFilled);

/*********************函数声明*/

#endif


/*****************江协科技|版权所有****************/
/*****************jiangxiekeji.com*****************/
