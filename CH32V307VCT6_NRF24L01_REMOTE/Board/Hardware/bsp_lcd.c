/*
 * LCD.c
 *
 *  Created on: 2026年5月2日
 *      Author: rabbitc
 */

#include "bsp_lcd.h"
#include "bsp_lcd_font.h"
#include "bsp_debug.h"

#include <stdarg.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#define LCD_USE_SOFT_SPI  0

#define LCD_SPI           SPI2
#define LCD_SCL_PORT      GPIOB
#define LCD_SCL_PIN       GPIO_Pin_13
#define LCD_SDA_PORT      GPIOB
#define LCD_SDA_PIN       GPIO_Pin_15
#define LCD_RES_PORT      GPIOB
#define LCD_RES_PIN       GPIO_Pin_7
#define LCD_DC_PORT       GPIOD
#define LCD_DC_PIN        GPIO_Pin_7
#define LCD_CS_PORT       GPIOD
#define LCD_CS_PIN        GPIO_Pin_4
#define LCD_BLK_PORT      GPIOD
#define LCD_BLK_PIN       GPIO_Pin_0

#define LCD_WR_RES(x)     BSP_GPIO_WritePin(LCD_RES_PORT, LCD_RES_PIN, (x))
#define LCD_WR_DC(x)      BSP_GPIO_WritePin(LCD_DC_PORT, LCD_DC_PIN, (x))
#define LCD_WR_CS(x)      BSP_GPIO_WritePin(LCD_CS_PORT, LCD_CS_PIN, (x))
#define LCD_WR_BLK(x)     BSP_GPIO_WritePin(LCD_BLK_PORT, LCD_BLK_PIN, (x))
#define LCD_WR_SCL(x)     BSP_GPIO_WritePin(LCD_SCL_PORT, LCD_SCL_PIN, (x))
#define LCD_WR_SDA(x)     BSP_GPIO_WritePin(LCD_SDA_PORT, LCD_SDA_PIN, (x))

#define LCD_DEVICE_HEIGHT 240
#define LCD_DEVICE_WIDTH  135

LCD_T g_LCD;

#if LCD_USE_SOFT_SPI
// 软件 SPI 模式下的 GPIO 操作函数
/**
 * @brief LCDWRBUS。
 * @param dat 输入参数。
 * @return 无返回值
 */
void LCD_WR_BUS(uint8_t dat)
{
	for (int i = 0; i < 8; i++)
	{
		LCD_WR_SCL(0); // 拉低 SCL
		LCD_WR_SDA((dat & 0x80) ? 1 : 0); // 根据数据的最高位设置 SDA
		dat <<= 1; // 数据左移一位，准备发送下一位
		LCD_WR_SCL(1); // 拉高 SCL，完成一个时钟周期
	}
}

/**
 * @brief LCDWRBUS8ARRAY。
 * @param dat 输入参数。
 * @param len 输入参数。
 * @return 无返回值
 */
void LCD_WR_BUS8_ARRAY(uint8_t *dat, uint32_t len)
{
	while (len--)
	{
		LCD_WR_BUS(*dat++);
	}
}

/**
 * @brief LCDWRBUS16。
 * @param dat 输入参数。
 * @return 无返回值
 */
void LCD_WR_BUS16(uint16_t dat)
{
	LCD_WR_BUS(dat >> 8); // 先发送高字节
	LCD_WR_BUS(dat & 0xFF); // 再发送低字节
}

/**
 * @brief LCDWRBUS16ARRAY。
 * @param dat 输入参数。
 * @param len 输入参数。
 * @return 无返回值
 */
void LCD_WR_BUS16_ARRAY(uint16_t *dat, uint32_t len)
{
	while (len--)
	{
		LCD_WR_BUS16(*dat++);
	}
}

/**
 * @brief LCDWRBUS16WHILE。
 * @param dat 输入参数。
 * @param len 输入参数。
 * @return 无返回值
 */
void LCD_WR_BUS16_WHILE(uint16_t dat, uint32_t len)
{
	while (len--)
	{
		LCD_WR_BUS16(dat);
	}
}

#else
// 硬件 SPI 模式下的 SPI 发送函数
/**
 * @brief LCDWRBUS。
 * @param dat 输入参数。
 * @return 无返回值
 */
void LCD_WR_BUS(const uint8_t dat)
{
    LCD_SPI->DATAR = dat;                                  // 发送数据
    while ((LCD_SPI->STATR & SPI_I2S_FLAG_BSY) != RESET);  // 发送为空
}

/**
 * @brief LCDWRBUS8ARRAY。
 * @param dat 输入参数。
 * @param len 输入参数。
 * @return 无返回值
 */
void LCD_WR_BUS8_ARRAY(const uint8_t *dat, uint32_t len)
{
    while (len--)
    {
        LCD_SPI->DATAR = *(dat++);
        while ((LCD_SPI->STATR & SPI_I2S_FLAG_TXE) == RESET);
    }
    while ((LCD_SPI->STATR & SPI_I2S_FLAG_BSY) != RESET);
}

/**
 * @brief LCDWRBUS16。
 * @param dat 输入参数。
 * @return 无返回值
 */
void LCD_WR_BUS16(const uint16_t dat)
{
    LCD_SPI->DATAR = (uint8_t)((dat & 0xFF00) >> 8);
    while ((LCD_SPI->STATR & SPI_I2S_FLAG_TXE) == RESET);

    LCD_SPI->DATAR = (uint8_t)(dat & 0x00FF);
    while ((LCD_SPI->STATR & SPI_I2S_FLAG_BSY) != RESET);
}

/**
 * @brief LCDWRBUS16ARRAY。
 * @param dat 输入参数。
 * @param len 输入参数。
 * @return 无返回值
 */
void LCD_WR_BUS16_ARRAY(const uint16_t *dat, uint32_t len)
{
    while (len--)
    {
        LCD_SPI->DATAR = (uint8_t)((*dat & 0xFF00) >> 8);
        while ((LCD_SPI->STATR & SPI_I2S_FLAG_TXE) == RESET);
        LCD_SPI->DATAR = (uint8_t)(*dat++ & 0x00FF);
        while ((LCD_SPI->STATR & SPI_I2S_FLAG_TXE) == RESET);
    }
    while ((LCD_SPI->STATR & SPI_I2S_FLAG_BSY) != RESET);
}

/**
 * @brief LCDWRBUS16WHILE。
 * @param dat 输入参数。
 * @param len 输入参数。
 * @return 无返回值
 */
void LCD_WR_BUS16_WHILE(const uint16_t dat, uint32_t len)
{
    while (len--)
    {
        LCD_SPI->DATAR = (uint8_t)((dat & 0xFF00) >> 8);
        while ((LCD_SPI->STATR & SPI_I2S_FLAG_TXE) == RESET);
        LCD_SPI->DATAR = (uint8_t)(dat & 0x00FF);
        while ((LCD_SPI->STATR & SPI_I2S_FLAG_TXE) == RESET);
    }
    while ((LCD_SPI->STATR & SPI_I2S_FLAG_BSY) != RESET);
}
#endif

/* 写8位数据 */
/**
 * @brief LCDWRDATA8。
 * @param data 输入参数。
 * @return 无返回值
 */
void LCD_WR_DATA8(uint8_t data)
{
    LCD_WR_DC(1);     /* 设置为数据模式 */
    LCD_WR_CS(0);     /* 拉低CS引脚 */
    LCD_WR_BUS(data); /* 写入数据 */
    LCD_WR_CS(1);     /* 拉高CS引脚 */
}

/* 写16位数据 */
/**
 * @brief LCDWRDATA16。
 * @param data 输入参数。
 * @return 无返回值
 */
void LCD_WR_DATA16(uint16_t data)
{
    LCD_WR_DC(1);       /* 设置为数据模式 */
    LCD_WR_CS(0);       /* 拉低CS引脚 */
    LCD_WR_BUS16(data); /* 写入数据 */
    LCD_WR_CS(1);       /* 拉高CS引脚 */
}

/* 写命令 */
/**
 * @brief LCDWRREG。
 * @param data 输入参数。
 * @return 无返回值
 */
void LCD_WR_REG(uint8_t data)
{
    LCD_WR_DC(0);     /* 设置为命令模式 */
    LCD_WR_CS(0);     /* 拉低CS引脚 */
    LCD_WR_BUS(data); /* 写入命令 */
    LCD_WR_CS(1);     /* 拉高CS引脚 */
}

/* 设置显示区域 */
/**
 * @brief LCDAddressSet。
 * @param StartX 输入参数。
 * @param StartY 输入参数。
 * @param endX 输入参数。
 * @param endY 输入参数。
 * @return 无返回值
 */
void LCD_AddressSet(uint16_t StartX, uint16_t StartY, uint16_t endX, uint16_t endY)
{
    if (g_LCD.Direction == LCD_HORIZONTAL)
    {
        LCD_WR_REG(0x2a); /* 列地址设置 */
        LCD_WR_DATA16(StartX + 52);
        LCD_WR_DATA16(endX + 52);
        LCD_WR_REG(0x2b); /* 行地址设置 */
        LCD_WR_DATA16(StartY + 40);
        LCD_WR_DATA16(endY + 40);
        LCD_WR_REG(0x2c); /* 储存器写 */
    }
    else if (g_LCD.Direction == LCD_REV_HORIZONTAL)
    {
        LCD_WR_REG(0x2a); /* 列地址设置 */
        LCD_WR_DATA16(StartX + 53);
        LCD_WR_DATA16(endX + 53);
        LCD_WR_REG(0x2b); /* 行地址设置 */
        LCD_WR_DATA16(StartY + 40);
        LCD_WR_DATA16(endY + 40);
        LCD_WR_REG(0x2c); /* 储存器写 */
    }
    else if (g_LCD.Direction == LCD_VERTICAL)
    {
        LCD_WR_REG(0x2a); /* 列地址设置 */
        LCD_WR_DATA16(StartX + 40);
        LCD_WR_DATA16(endX + 40);
        LCD_WR_REG(0x2b); /* 行地址设置 */
        LCD_WR_DATA16(StartY + 53);
        LCD_WR_DATA16(endY + 53);
        LCD_WR_REG(0x2c); /* 储存器写 */
    }
    else
    {
        LCD_WR_REG(0x2a); /* 列地址设置 */
        LCD_WR_DATA16(StartX + 40);
        LCD_WR_DATA16(endX + 40);
        LCD_WR_REG(0x2b); /* 行地址设置 */
        LCD_WR_DATA16(StartY + 52);
        LCD_WR_DATA16(endY + 52);
        LCD_WR_REG(0x2c); /* 储存器写 */
    }
}

/* LCD设置显示方向 */
/**
 * @brief LCDSetDirection。
 * @param Direction 输入参数。
 * @return 无返回值
 */
void LCD_SetDirection(LCD_Direction_T Direction)
{
    g_LCD.Direction = Direction; /* 更新方向参数 */

    LCD_WR_REG(0x36); /* 写入方向控制寄存器 */

    if (g_LCD.Direction == LCD_HORIZONTAL)
    {
        LCD_WR_DATA8(0x00); /* 水平方向，正常显示 */
        g_LCD.Height = LCD_DEVICE_HEIGHT;
        g_LCD.Width = LCD_DEVICE_WIDTH;
    }
    else if (g_LCD.Direction == LCD_REV_HORIZONTAL)
    {
        LCD_WR_DATA8(0xC0); /* 水平方向，反转显示 */
        g_LCD.Height = LCD_DEVICE_HEIGHT;
        g_LCD.Width = LCD_DEVICE_WIDTH;
    }
    else if (g_LCD.Direction == LCD_VERTICAL)
    {
        LCD_WR_DATA8(0x70); /* 垂直方向，正常显示 */
        g_LCD.Height = LCD_DEVICE_WIDTH;
        g_LCD.Width = LCD_DEVICE_HEIGHT;
    }
    else
    {
        LCD_WR_DATA8(0xA0); /* 垂直方向，反转显示 */
        g_LCD.Height = LCD_DEVICE_WIDTH;
        g_LCD.Width = LCD_DEVICE_HEIGHT;
    }
}

/* LCD绘制单个点 */
/**
 * @brief LCDDrawPoint。
 * @param x 输入参数。
 * @param y 输入参数。
 * @param color 输入参数。
 * @return 无返回值
 */
void LCD_DrawPoint(uint16_t x, uint16_t y, uint16_t color)
{
    if (x >= g_LCD.Width || y >= g_LCD.Height)
        return;
    LCD_AddressSet(x, y, x, y); /* 设置光标位置 */
    LCD_WR_DATA16(color);       /* 写入颜色数据 */
}

/* LCD显示图片 */
/**
 * @brief LCDShowImage。
 * @param x 输入参数。
 * @param y 输入参数。
 * @param Width 输入参数。
 * @param Height 输入参数。
 * @param image 输入参数。
 * @return 无返回值
 */
void LCD_ShowImage(uint16_t x, uint16_t y, uint16_t Width, uint16_t Height, const uint8_t *image)
{
    if (Width == 0 || Height == 0 || x + Width > g_LCD.Width || y + Height > g_LCD.Height) { return; }

    uint32_t size = (uint32_t)Width * Height * 2;        /* 计算填充区域的像素数 */
    LCD_AddressSet(x, y, x + Width - 1, y + Height - 1); /* 设置显示区域 */
    LCD_WR_CS(0);                                        /* 拉低CS引脚 */
    LCD_WR_DC(1);                                        /* 设置为数据模式 */
    LCD_WR_BUS8_ARRAY((uint8_t *)image, size);           /* 写入数据 */
    LCD_WR_CS(1);                                        /* 拉高CS引脚 */
}

/* LCD填充颜色 */
/**
 * @brief LCDFill。
 * @param x 输入参数。
 * @param y 输入参数。
 * @param Width 输入参数。
 * @param Height 输入参数。
 * @param color 输入参数。
 * @return 无返回值
 */
void LCD_Fill(uint16_t x, uint16_t y, uint16_t Width, uint16_t Height, uint16_t color)
{
    if (x + Width > g_LCD.Width) { Width = g_LCD.Width - x; }
    if (y + Height > g_LCD.Height) { Height = g_LCD.Height - y; }
    if (Width == 0 || Height == 0) { return; }

    uint32_t size = Width * Height + 3;                  /* 计算填充区域的像素数 */
    LCD_AddressSet(x, y, x + Width - 1, y + Height - 1); /* 设置显示区域 */
    LCD_WR_CS(0);                                        /* 拉低CS引脚 */
    LCD_WR_DC(1);                                        /* 设置为数据模式 */
    LCD_WR_BUS16_WHILE(color, size);                     /* 写入数据 */
    LCD_WR_CS(1);                                        /* 拉高CS引脚 */
}

/* LCD设置内存访问方式 */
/**
 * @brief LCDChangeMemoryAccess。
 * @return 无返回值
 */
void LCD_ChangeMemoryAccess(void)
{
    static uint8_t memoryAccess = 0;

    if (memoryAccess == 0)
    {
        memoryAccess = 1;
        LCD_WR_REG(0x20); /* 设置内存访问方向 */
    }
    else
    {
        memoryAccess = 0;
        LCD_WR_REG(0x21); /* 设置内存访问方向 */
    }
}

/* 判断指定点是否在指定多边形内部 */
/**
 * @brief LCDIsPointInPoly。
 * @param nvert 输入参数。
 * @param vertx 输入参数。
 * @param verty 输入参数。
 * @param testx 输入参数。
 * @param testy 输入参数。
 * @return 函数执行结果。
 */
uint8_t LCD_IsPointInPoly(uint8_t nvert, uint16_t *vertx, uint16_t *verty, uint16_t testx, uint16_t testy)
{
    uint16_t i, j, c = 0;

    /* 此算法由W. Randolph Franklin提出 */
    /* 参考链接：https://wrfranklin.org/Research/Short_Notes/pnpoly.html */
    for (i = 0, j = nvert - 1; i < nvert; j = i++)
    {
        if (((verty[i] > testy) != (verty[j] > testy)) && (testx < (vertx[j] - vertx[i]) * (testy - verty[i]) / (verty[j] - verty[i]) + vertx[i]))
        {
            c = !c;
        }
    }
    return c;
}

/* 获取最大值 */
/**
 * @brief LCDGetMax。
 * @param n 输入参数。
 * @return 函数执行结果。
 */
int16_t LCD_GetMax(uint16_t Array[], int n)
{
    uint16_t Max = Array[0];
    uint8_t i;

    for (i = 1; i < n; i++)
    {
        if (Array[i] > Max)
        {
            Max = Array[i];
        }
    }

    return Max;
}

/* 获取最小值 */
/**
 * @brief LCDGetMin。
 * @param n 输入参数。
 * @return 函数执行结果。
 */
int16_t LCD_GetMin(uint16_t Array[], int n)
{
    uint16_t Min = Array[0];
    uint8_t i;

    for (i = 1; i < n; i++)
    {
        if (Array[i] < Min)
        {
            Min = Array[i];
        }
    }

    return Min;
}

/* 判断指定点是否在指定角度内 */
/**
 * @brief LCDIsInAngle。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param StartAngle 输入参数。
 * @param EndAngle 输入参数。
 * @return 函数执行结果。
 */
uint8_t LCD_IsInAngle(uint16_t X, uint16_t Y, int16_t StartAngle, int16_t EndAngle)
{
    uint16_t PointAngle;
    PointAngle = atan2(Y, X) / 3.14 * 180;  // 计算指定点的弧度，并转换为角度表示
    if (StartAngle < EndAngle)              // 起始角度小于终止角度的情况
    {
        /* 如果指定角度在起始终止角度之间，则判定指定点在指定角度 */
        if (PointAngle >= StartAngle && PointAngle <= EndAngle)
        {
            return 1;
        }
    }
    else  // 起始角度大于于终止角度的情况
    {
        /* 如果指定角度大于起始角度或者小于终止角度，则判定指定点在指定角度 */
        if (PointAngle >= StartAngle || PointAngle <= EndAngle)
        {
            return 1;
        }
    }
    return 0;  // 不满足以上条件，则判断判定指定点不在指定角度
}

/* 绝对值函数 */
/**
 * @brief LCDABS。
 * @param X 输入参数。
 * @return 函数执行结果。
 */
int32_t LCD_ABS(int32_t X)
{
    return X > 0 ? X : -X;  // 不满足以上条件，则判断判定指定点不在指定角度
}

/* 指数函数 */
/**
 * @brief LCDPow。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @return 函数执行结果。
 */
uint32_t LCD_Pow(uint32_t X, uint32_t Y)
{
    uint32_t Result = 1;  // 结果默认为1
    while (Y--)           // 累乘Y次
    {
        Result *= X;  // 每次把X累乘到结果上
    }
    return Result;
}

/* LCD字体大小设置 */
/**
 * @brief LCDSetFontSize。
 * @param Size 输入参数。
 * @return 无返回值
 */
void LCD_SetFontSize(LCD_FontSize_T Size)
{
    g_LCD.FontSize = Size;  // 更新字体大小
}

/* LCD透明填充模式 */
/**
 * @brief LCDSetMonoFill。
 * @param Fill 输入参数。
 * @return 无返回值
 */
void LCD_SetMonoFill(LCD_MonoFill_T Fill)
{
    g_LCD.MonoFill = Fill;  // 更新绘图颜色
}

/* LCD清空颜色为背景色 */
/**
 * @brief LCD清除。
 * @param Color 输入参数。
 * @return 无返回值
 */
void LCD_Clear(uint16_t Color)
{
    LCD_Fill(0, 0, g_LCD.Width, g_LCD.Height, Color);  // 使能SPI
}

/* LCD显示ASCII字符 */
/**
 * @brief LCDShowChar。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param ShowChar 输入参数。
 * @param FontColor 输入参数。
 * @param BackColor 输入参数。
 * @return 无返回值
 */
void LCD_ShowChar(uint16_t X, uint16_t Y, uint8_t ShowChar, uint16_t FontColor, uint16_t BackColor)
{
    if (g_LCD.FontSize == LCD_FontSize12)
        LCD_ShowMonoImage(X, Y, 6, 12, LCD_F12X06[ShowChar - ' '], FontColor, BackColor);
    if (g_LCD.FontSize == LCD_FontSize16)
        LCD_ShowMonoImage(X, Y, 8, 16, LCD_F16X08[ShowChar - ' '], FontColor, BackColor);
    if (g_LCD.FontSize == LCD_FontSize24)
        LCD_ShowMonoImage(X, Y, 12, 24, LCD_F24X12[ShowChar - ' '], FontColor, BackColor);
    if (g_LCD.FontSize == LCD_FontSize32)
        LCD_ShowMonoImage(X, Y, 16, 32, LCD_F32X16[ShowChar - ' '], FontColor, BackColor);
}

/* LCD显示字符串 */
/**
 * @brief LCDShowString。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param String 输入参数。
 * @param FontColor 输入参数。
 * @param BackColor 输入参数。
 * @return 无返回值
 */
void LCD_ShowString(uint16_t X, uint16_t Y, const char *String, uint16_t FontColor, uint16_t BackColor)
{
    uint16_t i = 0;
    char SingleChar[3];
    uint8_t CharLength = 0;
    uint16_t XOffset = 0;
    uint16_t pIndex;
    uint16_t FontSize = (uint16_t)g_LCD.FontSize / 2;  // 字体大小

    while (String[i] != '\0')  // 遍历字符串
    {
        /*此段代码的目的是，提取GB2312字符串中的一个字符，转存到SingleChar子字符串中*/
        /*判断GB2312字节的最高位标志位*/
        if ((String[i] & 0x80) == 0x00)  // 最高位为0
        {
            CharLength = 1;               // 字符为1字节
            SingleChar[0] = String[i++];  // 将第一个字节写入SingleChar第0个位置，随后i指向下一个字节
            SingleChar[1] = '\0';         // 为SingleChar添加字符串结束标志位
        }
        else  // 最高位为1
        {
            CharLength = 2;                    // 字符为2字节
            SingleChar[0] = String[i++];       // 将第一个字节写入SingleChar第0个位置，随后i指向下一个字节
            if (String[i] == '\0') { break; }  // 意外情况，跳出循环，结束显示
            SingleChar[1] = String[i++];       // 将第二个字节写入SingleChar第1个位置，随后i指向下一个字节
            SingleChar[2] = '\0';              // 为SingleChar添加字符串结束标志位
        }

        /*显示上述代码提取到的SingleChar*/
        if (CharLength == 1)  // 如果是单字节字符
        {
            /*使用OLED_ShowChar显示此字符*/
            LCD_ShowChar(X + XOffset, Y, SingleChar[0], FontColor, BackColor);
            XOffset += FontSize;
        }
        else  // 否则，即多字节字符
        {
            /*遍历整个字模库，从字模库中寻找此字符的数据*/
            /*如果找到最后一个字符（定义为空字符串），则表示字符未在字模库定义，停止寻找*/
            for (pIndex = 0; strcmp(LCD_CF16x16[pIndex].Index, "") != 0; pIndex++)
            {
                /*找到匹配的字符*/
                if (strcmp(LCD_CF16x16[pIndex].Index, SingleChar) == 0)
                {
                    break;  // 跳出循环，此时pIndex的值为指定字符的索引
                }
            }
            if (g_LCD.FontSize == LCD_FontSize16)  // 给定字体为8*16点阵
            {
                /*将字模库LCD_CF16x16的指定数据以16*16的图像格式显示*/
                LCD_ShowMonoImage(X + XOffset, Y, 16, 16, LCD_CF16x16[pIndex].Data, FontColor, BackColor);
            }
            else
            {
                /* 空间不足，此位置显示'??' */
                LCD_ShowChar(X + XOffset, Y, '?', FontColor, BackColor);
                LCD_ShowChar(X + XOffset + FontSize, Y, '?', FontColor, BackColor);
            }

            XOffset += FontSize * 2;
        }
    }
}

/* LCD显示整数 */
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
void LCD_ShowNumber(uint16_t X, uint16_t Y, int32_t Number, uint8_t Length, uint16_t FontColor, uint16_t BackColor, uint8_t ShowSign)
{
    uint8_t i, FontSize = g_LCD.FontSize >> 1;

    if (ShowSign)
    {
        if (Number >= 0)  // 数字大于等于0
        {
            LCD_ShowChar(X, Y, '+', FontColor, BackColor);  // 显示+号
        }
        else  // 数字小于0
        {
            LCD_ShowChar(X, Y, '-', FontColor, BackColor);  // 显示-号
            Number = -Number;                               // Number1等于Number取负
        }

        X += FontSize;
    }

    for (i = 0; i < Length; i++)  // 遍历数字的每一位
    {
        /* 调用LCD_ShowChar函数，依次显示每个数字 */
        /* Number / LCD_Pow(10, Length - i - 1) % 10 可以十进制提取数字的每一位 */
        /* + '0' 可将数字转换为字符格式 */
        LCD_ShowChar(X + i * FontSize, Y, Number / LCD_Pow(10, Length - i - 1) % 10 + '0', FontColor, BackColor);
    }
}

/* LCD显示十六进制数字 */
/**
 * @brief LCDShowHexNumber。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param Number 输入参数。
 * @param Length 输入参数。
 * @param FontColor 输入参数。
 * @param BackColor 输入参数。
 * @return 无返回值
 */
void LCD_ShowHexNumber(int16_t X, int16_t Y, uint32_t Number, uint8_t Length, uint16_t FontColor, uint16_t BackColor)
{
    uint8_t i, SingleNumber, FontSize = g_LCD.FontSize >> 1;

    for (i = 0; i < Length; i++) /* 遍历数字的每一位 */
    {
        /* 以十六进制提取数字的每一位 */
        SingleNumber = Number / LCD_Pow(16, Length - i - 1) % 16;

        if (SingleNumber < 10)  // 单个数字小于10
        {
            /* 调用LCD_ShowChar函数，显示此数字 */
            /* + '0' 可将数字转换为字符格式 */
            LCD_ShowChar(X + i * FontSize, Y, SingleNumber + '0', FontColor, BackColor);
        }
        else  // 单个数字大于10
        {
            /* 调用LCD_ShowChar函数，显示此数字 */
            /* + 'A' 可将数字转换为从A开始的十六进制字符 */
            LCD_ShowChar(X + i * FontSize, Y, SingleNumber - 10 + 'A', FontColor, BackColor);
        }
    }
}

/* LCD显示二进制数字 */
/**
 * @brief LCDShowBinNumber。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param Number 输入参数。
 * @param Length 输入参数。
 * @param FontColor 输入参数。
 * @param BackColor 输入参数。
 * @return 无返回值
 */
void LCD_ShowBinNumber(int16_t X, int16_t Y, uint32_t Number, uint8_t Length, uint16_t FontColor, uint16_t BackColor)
{
    uint8_t i, FontSize = g_LCD.FontSize >> 1;

    for (i = 0; i < Length; i++)  // 遍历数字的每一位
    {
        /* 调用LCD_ShowChar函数，依次显示每个数字 */
        /* Number / LCD_Pow(2, Length - i - 1) % 2 可以二进制提取数字的每一位 */
        /* + '0' 可将数字转换为字符格式 */
        LCD_ShowChar(X + i * FontSize, Y, Number / LCD_Pow(2, Length - i - 1) % 2 + '0', FontColor, BackColor);
    }
}

/* LCD显示浮点数 */
/**
 * @brief LCDShowFloatNumber。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param Number 输入参数。
 * @param IntLength 输入参数。
 * @param FraLength 输入参数。
 * @param FontColor 输入参数。
 * @param BackColor 输入参数。
 * @param ShowSign 输入参数。
 * @return 无返回值
 */
void LCD_ShowFloatNumber(int16_t X, int16_t Y, double Number, uint8_t IntLength, uint8_t FraLength, uint16_t FontColor, uint16_t BackColor, uint8_t ShowSign)
{
    uint32_t PowNum, IntNum, FraNum, FontSize = g_LCD.FontSize >> 1;

    if (ShowSign)
    {
        if (Number >= 0)  // 数字大于等于0
        {
            LCD_ShowChar(X, Y, '+', FontColor, BackColor);  // 显示+号
        }
        else  // 数字小于0
        {
            LCD_ShowChar(X, Y, '-', FontColor, BackColor);  // 显示-号
            Number = -Number;                               // Number取负
        }
    }

    /* 提取整数部分和小数部分 */
    IntNum = Number;                   // 直接赋值给整型变量，提取整数
    Number -= IntNum;                  // 将Number的整数减掉，防止之后将小数乘到整数时因数过大造成错误
    PowNum = LCD_Pow(10, FraLength);   // 根据指定小数的位数，确定乘数
    FraNum = roundf(Number * PowNum);  // 将小数乘到整数，同时四舍五入，避免显示误差
    IntNum += FraNum / PowNum;         // 若四舍五入造成了进位，则需要再加给整数

    /* 显示整数部分 */
    LCD_ShowNumber(X + FontSize, Y, IntNum, IntLength, FontColor, BackColor, 0);

    if (FraLength > 0)
    {
        /* 显示小数点 */
        LCD_ShowChar(X + (IntLength + 1) * FontSize, Y, '.', FontColor, BackColor);

        /* 显示小数部分 */
        LCD_ShowNumber(X + (IntLength + 2) * FontSize, Y, FraNum, FraLength, FontColor, BackColor, 0);
    }
}

/* LCD打印格式化字符串 */
/**
 * @brief LCDPrintf。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param FontColor 输入参数。
 * @param BackColor 输入参数。
 * @param String 输入参数。
 * @return 无返回值
 */
void LCD_Printf(uint16_t X, uint16_t Y, uint16_t FontColor, uint16_t BackColor, const char *String, ...)
{
    static char Buffer[100];        // 定义字符数组
    va_list arg;                    // 定义可变参数列表
    va_start(arg, String);          // 初始化可变参数列表
    vsprintf(Buffer, String, arg);  // 格式化字符串
    va_end(arg);                    // 结束可变参数列表
    LCD_ShowString(X, Y, Buffer, FontColor, BackColor);
}

/* LCD显示单色图片 */
/**
 * @brief LCDShowMonoImage。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param Width 输入参数。
 * @param Height 输入参数。
 * @param Image 输入参数。
 * @param PaintColor 输入参数。
 * @param BackColor 输入参数。
 * @return 无返回值
 */
void LCD_ShowMonoImage(uint16_t X, uint16_t Y, uint16_t Width, uint16_t Height, const uint8_t *Image, uint16_t PaintColor, uint16_t BackColor)
{
    uint8_t mask = 0x01, i, j = 0, OffsetX = 0, OffsetY = 0;

    if (X + Width > g_LCD.Width || Y + Height > g_LCD.Height)
        return;

    uint32_t tmpWidth = Width % 8 == 0 ? Width : (Width - Width % 8 + 8);
    uint32_t Size = (uint32_t)tmpWidth * Height / 8;  // 计算填充区域的像素数

    /* 覆盖模式优化处理 */
    if (g_LCD.MonoFill == LCD_Cover)
    {
        LCD_AddressSet(X, Y, X + Width - 1, Y + Height - 1);

        uint32_t bytesProcessed = 0;

        while (bytesProcessed < Size)
        {
            mask = 0x01;  // 重置掩码
            uint8_t currentByte = *Image;

            // 处理当前字节的8个位
            for (i = 0; i < 8 && j < Width; i++)
            {
                // 直接存储16位颜色值
                LCD_WR_DATA16((currentByte & mask) ? PaintColor : BackColor);

                mask <<= 1;
                j++;
            }

            // 移动到下一个数据字节
            Image++;
            bytesProcessed++;

            // 行结束处理
            if (j >= Width)
            {
                j = 0;
                OffsetY++;

                // 跳过当前行剩余的数据
                uint32_t remainingBytes = (tmpWidth - Width) / 8;
                Image += remainingBytes;
                bytesProcessed += remainingBytes;
            }
        }
    }
    /* 非覆盖模式（透明模式）*/
    else
    {
        while (Size--)
        {
            mask = 0x01;

            // 处理当前字节的8个位
            for (i = 0; i < 8 && j < Width; i++)
            {
                if (*Image & mask)
                {
                    OffsetX = j;
                    LCD_DrawPoint(X + OffsetX, Y + OffsetY, PaintColor);
                }

                mask <<= 1;
                j++;
            }

            // 行结束处理
            if (j >= Width)
            {
                j = 0;
                OffsetY++;
            }

            Image++;
        }
    }
}

/* LCD画直线 */
/**
 * @brief LCDDrawLine。
 * @param X0 输入参数。
 * @param Y0 输入参数。
 * @param X1 输入参数。
 * @param Y1 输入参数。
 * @param Color 输入参数。
 * @return 无返回值
 */
void LCD_DrawLine(uint16_t X0, uint16_t Y0, uint16_t X1, uint16_t Y1, uint16_t Color)
{
    int16_t x, y, dx, dy, d, incrE, incrNE, temp;
    int16_t x0 = X0, y0 = Y0, x1 = X1, y1 = Y1;
    uint8_t yflag = 0, xyflag = 0;

    if (y0 == y1)  // 横线单独处理
    {
        /* 0号点X坐标大于1号点X坐标，则交换两点X坐标 */
        if (x0 > x1)
        {
            temp = x0;
            x0 = x1;
            x1 = temp;
        }

        /* 遍历X坐标 */
        LCD_Fill(x0, y0, x1, y0 + 1, Color);
    }
    else if (x0 == x1)  // 竖线单独处理
    {
        /*0号点Y坐标大于1号点Y坐标，则交换两点Y坐标*/
        if (y0 > y1)
        {
            temp = y0;
            y0 = y1;
            y1 = temp;
        }

        /*遍历Y坐标*/
        LCD_Fill(x0, y0, x0 + 1, y1, Color);
    }
    else  // 斜线
    {
        /* 使用Bresenham算法画直线，可以避免耗时的浮点运算，效率更高 */
        /* 参考文档：https://www.cs.montana.edu/courses/spring2009/425/dslectures/Bresenham.pdf */
        /* 参考教程：https://www.bilibili.com/video/BV1364y1d7Lo */

        if (x0 > x1)  // 0号点X坐标大于1号点X坐标
        {
            temp = x0;
            x0 = x1;
            x1 = temp;
            temp = y0;
            y0 = y1;
            y1 = temp;
        }

        if (y0 > y1)  // 0号点Y坐标大于1号点Y坐标
        {
            y0 = -y0;
            y1 = -y1;
            yflag = 1;
        }

        if (y1 - y0 > x1 - x0)  // 画线斜率大于1
        {
            temp = x0;
            x0 = y0;
            y0 = temp;
            temp = x1;
            x1 = y1;
            y1 = temp;
            xyflag = 1;
        }

        dx = x1 - x0;
        dy = y1 - y0;
        incrE = 2 * dy;
        incrNE = 2 * (dy - dx);
        d = 2 * dy - dx;
        x = x0;
        y = y0;

        if (yflag && xyflag)
        {
            LCD_DrawPoint(y, -x, Color);
        }
        else if (yflag)
        {
            LCD_DrawPoint(x, -y, Color);
        }
        else if (xyflag)
        {
            LCD_DrawPoint(y, x, Color);
        }
        else
        {
            LCD_DrawPoint(x, y, Color);
        }

        while (x < x1)  // 遍历X轴的每个点
        {
            x++;
            if (d < 0)  // 下一个点在当前点东方
            {
                d += incrE;
            }
            else  // 下一个点在当前点东北方
            {
                y++;
                d += incrNE;
            }

            /* 画每一个点，同时判断标志位，将坐标换回来 */
            if (yflag && xyflag)
            {
                LCD_DrawPoint(y, -x, Color);
            }
            else if (yflag)
            {
                LCD_DrawPoint(x, -y, Color);
            }
            else if (xyflag)
            {
                LCD_DrawPoint(y, x, Color);
            }
            else
            {
                LCD_DrawPoint(x, y, Color);
            }
        }
    }
}

/* LCD画矩形 */
/**
 * @brief LCDDrawRectangle。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param Width 输入参数。
 * @param Height 输入参数。
 * @param Color 输入参数。
 * @return 无返回值
 */
void LCD_DrawRectangle(uint16_t X, uint16_t Y, uint16_t Width, uint16_t Height, uint16_t Color)
{
    /* 判断是否为填充模式 */
    if (g_LCD.MonoFill == LCD_Cover)
    {
        LCD_Fill(X, Y, X + Width, Y + Height, Color);
    }
    else
    {
        LCD_DrawLine(X, Y, X + Width - 1, Y, Color);                            // 上边
        LCD_DrawLine(X, Y, X, Y + Height - 1, Color);                           // 左边
        LCD_DrawLine(X + Width - 1, Y, X + Width - 1, Y + Height - 1, Color);   // 右边
        LCD_DrawLine(X, Y + Height - 1, X + Width - 1, Y + Height - 1, Color);  // 下边
    }
}

/* LCD画三角形 */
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
void LCD_DrawTriangle(uint16_t X0, uint16_t Y0, uint16_t X1, uint16_t Y1, uint16_t X2, uint16_t Y2, uint16_t Color)
{
    uint16_t minx, miny, maxx, maxy;
    uint16_t i, j;
    uint16_t vx[] = { X0, X1, X2 };
    uint16_t vy[] = { Y0, Y1, Y2 };

    if (g_LCD.MonoFill == LCD_Transparent)  // 指定三角形不填充
    {
        LCD_DrawLine(X0, Y0, X1, Y1, Color);
        LCD_DrawLine(X0, Y0, X2, Y2, Color);
        LCD_DrawLine(X1, Y1, X2, Y2, Color);
    }
    else  // 指定三角形填充
    {
        minx = LCD_GetMin(vx, 3);
        miny = LCD_GetMin(vy, 3);
        maxx = LCD_GetMax(vx, 3);
        maxy = LCD_GetMax(vy, 3);

        for (i = minx; i <= maxx; i++)
        {
            for (j = miny; j <= maxy; j++)
            {
                if (LCD_IsPointInPoly(3, vx, vy, i, j))
                {
                    LCD_DrawPoint(i, j, Color);
                }
            }
        }
    }
}

/* LCD画多边形 */
/**
 * @brief LCDDrawPoly。
 * @param n 输入参数。
 * @param Color 输入参数。
 * @return 无返回值
 */
void LCD_DrawPoly(uint16_t vx[], uint16_t vy[], int n, uint16_t Color)
{
    uint16_t minx, miny, maxx, maxy;
    uint16_t i, j;

    if (g_LCD.MonoFill == LCD_Transparent)  // 指定填充
    {
        /* 调用画线函数，将各个点用直线连接 */
        for (i = 0; i < n - 1; i++)
        {
            LCD_DrawLine(vx[i], vy[i], vx[i + 1], vy[i + 1], Color);
        }
        LCD_DrawLine(vx[0], vx[0], vx[n - 1], vx[n - 1], Color);
    }
    else  // 指定填充
    {
        /* 找到最小的X、Y坐标 */
        minx = LCD_GetMin(vx, n);
        miny = LCD_GetMin(vy, n);

        /* 找到最大的X、Y坐标 */
        maxx = LCD_GetMax(vx, n);
        maxy = LCD_GetMax(vy, n);

        for (i = minx; i <= maxx; i++)
        {
            for (j = miny; j <= maxy; j++)
            {
                if (LCD_IsPointInPoly(n, vx, vy, i, j))
                {
                    LCD_DrawPoint(i, j, Color);
                }
            }
        }
    }
}

/**
 * @brief 绘制圆形
 * @param deviceInfo 设备信息结构体
 * @param x 圆心X坐标
 * @param y 圆心Y坐标
 * @param radius 圆半径
 * @param color 圆形颜色
 * @param fillMode 填充模式(填充或仅边框)
 * @note 使用中点圆算法绘制圆形
 */
void LCD_DrawCircle(uint16_t x, uint16_t y, uint16_t radius, uint16_t color)
{
    if (g_LCD.MonoFill == LCD_Cover)
    {
        /* 填充圆 */
        for (int16_t dy = -radius; dy <= radius; dy++)
        {
            for (int16_t dx = -radius; dx <= radius; dx++)
            {
                if (dx * dx + dy * dy <= radius * radius)
                {
                    LCD_DrawPoint(x + dx, y + dy, color);
                }
            }
        }
    }
    else
    {
        /* 绘制圆边框 */
        int16_t x0 = 0;
        int16_t y0 = radius;
        int16_t d = 3 - 2 * radius;

        while (x0 <= y0)
        {
            LCD_DrawPoint(x + x0, y + y0, color);
            LCD_DrawPoint(x - x0, y + y0, color);
            LCD_DrawPoint(x + x0, y - y0, color);
            LCD_DrawPoint(x - x0, y - y0, color);
            LCD_DrawPoint(x + y0, y + x0, color);
            LCD_DrawPoint(x - y0, y + x0, color);
            LCD_DrawPoint(x + y0, y - x0, color);
            LCD_DrawPoint(x - y0, y - x0, color);

            if (d < 0)
            {
                d += 4 * x0 + 6;
            }
            else
            {
                d += 4 * (x0 - y0) + 10;
                y0--;
            }
            x0++;
        }
    }
}

/* LCD画椭圆 */
/**
 * @brief LCDDrawEllipse。
 * @param X 输入参数。
 * @param Y 输入参数。
 * @param A 输入参数。
 * @param B 输入参数。
 * @param Color 输入参数。
 * @return 无返回值
 */
void LCD_DrawEllipse(uint16_t X, uint16_t Y, uint16_t A, uint16_t B, uint16_t Color)
{
    uint16_t x, y, j;
    uint16_t a = A, b = B;
    float d1, d2;

    /* 使用Bresenham算法画椭圆，可以避免部分耗时的浮点运算，效率更高 */
    /* 参考链接：https://blog.csdn.net/myf_666/article/details/128167392 */

    x = 0;
    y = b;
    d1 = b * b + a * a * (-b + 0.5);

    if (g_LCD.MonoFill == LCD_Cover)  // 指定椭圆填充
    {
        /* 遍历起始点Y坐标 */
        for (j = -y; j < y; j++)
        {
            /* 在指定区域画点，填充部分椭圆 */
            LCD_DrawPoint(X, Y + j, Color);
            LCD_DrawPoint(X, Y + j, Color);
        }
        LCD_Fill(X, Y - y, X + 1, Y + y, Color);
    }

    /* 画椭圆弧的起始点 */
    LCD_DrawPoint(X + x, Y + y, Color);
    LCD_DrawPoint(X - x, Y - y, Color);
    LCD_DrawPoint(X - x, Y + y, Color);
    LCD_DrawPoint(X + x, Y - y, Color);

    /* 画椭圆中间部分 */
    while (b * b * (x + 1) < a * a * (y - 0.5))
    {
        if (d1 <= 0) /* 下一个点在当前点东方 */
        {
            d1 += b * b * (2 * x + 3);
        }
        else /* 下一个点在当前点东南方 */
        {
            d1 += b * b * (2 * x + 3) + a * a * (-2 * y + 2);
            y--;
        }
        x++;

        if (g_LCD.MonoFill == LCD_Cover) /* 指定椭圆填充 */
        {
            /* 遍历中间部分 */
            LCD_Fill(X + x, Y - y, X + x + 1, Y + y, Color);
            LCD_Fill(X - x, Y - y, X - x + 1, Y + y, Color);
        }

        /* 画椭圆中间部分圆弧 */
        LCD_DrawPoint(X + x, Y + y, Color);
        LCD_DrawPoint(X - x, Y - y, Color);
        LCD_DrawPoint(X - x, Y + y, Color);
        LCD_DrawPoint(X + x, Y - y, Color);
    }

    /* 画椭圆两侧部分 */
    d2 = b * b * (x + 0.5) * (x + 0.5) + a * a * (y - 1) * (y - 1) - a * a * b * b;

    while (y > 0)
    {
        if (d2 <= 0)  // 下一个点在当前点东方
        {
            d2 += b * b * (2 * x + 2) + a * a * (-2 * y + 3);
            x++;
        }
        else  // 下一个点在当前点东南方
        {
            d2 += a * a * (-2 * y + 3);
        }
        y--;

        if (g_LCD.MonoFill == LCD_Cover)  // 指定椭圆填充
        {
            /* 遍历两侧部分 */
            LCD_Fill(X + x, Y - y, X + x + 1, Y + y, Color);
            LCD_Fill(X - x, Y - y, X - x + 1, Y + y, Color);
        }

        /* 画椭圆两侧部分圆弧 */
        LCD_DrawPoint(X + x, Y + y, Color);
        LCD_DrawPoint(X - x, Y - y, Color);
        LCD_DrawPoint(X - x, Y + y, Color);
        LCD_DrawPoint(X + x, Y - y, Color);
    }
}

/* LCD画直线 */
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
void LCD_DrawThickLine(uint16_t X0, uint16_t Y0, uint16_t X1, uint16_t Y1, uint16_t thickness, uint16_t Color)
{
    int16_t x, y, dx, dy, d, incrE, incrNE, temp;
    int16_t x0 = X0, y0 = Y0, x1 = X1, y1 = Y1;
    uint8_t yflag = 0, xyflag = 0;

    if (y0 == y1)  // 横线单独处理
    {
        /* 0号点X坐标大于1号点X坐标，则交换两点X坐标 */
        if (x0 > x1)
        {
            temp = x0;
            x0 = x1;
            x1 = temp;
        }

        /* 遍历X坐标 */
        LCD_Fill(x0, y0 - thickness, x1, y0 + thickness, Color);
        LCD_DrawCircle(x0, y0, thickness, Color);
        LCD_DrawCircle(x1, y0, thickness, Color);
    }
    else if (x0 == x1)  // 竖线单独处理
    {
        /*0号点Y坐标大于1号点Y坐标，则交换两点Y坐标*/
        if (y0 > y1)
        {
            temp = y0;
            y0 = y1;
            y1 = temp;
        }

        /*遍历Y坐标*/
        LCD_Fill(x0 - thickness, y0, x0 + thickness, y1, Color);
        LCD_DrawCircle(x0, y0, thickness, Color);
        LCD_DrawCircle(x1, y0, thickness, Color);
    }
    else  // 斜线
    {
        /* 使用Bresenham算法画直线，可以避免耗时的浮点运算，效率更高 */
        /* 参考文档：https://www.cs.montana.edu/courses/spring2009/425/dslectures/Bresenham.pdf */
        /* 参考教程：https://www.bilibili.com/video/BV1364y1d7Lo */

        if (x0 > x1)  // 0号点X坐标大于1号点X坐标
        {
            temp = x0;
            x0 = x1;
            x1 = temp;
            temp = y0;
            y0 = y1;
            y1 = temp;
        }

        if (y0 > y1)  // 0号点Y坐标大于1号点Y坐标
        {
            y0 = -y0;
            y1 = -y1;
            yflag = 1;
        }

        if (y1 - y0 > x1 - x0)  // 画线斜率大于1
        {
            temp = x0;
            x0 = y0;
            y0 = temp;
            temp = x1;
            x1 = y1;
            y1 = temp;
            xyflag = 1;
        }

        dx = x1 - x0;
        dy = y1 - y0;
        incrE = 2 * dy;
        incrNE = 2 * (dy - dx);
        d = 2 * dy - dx;
        x = x0;
        y = y0;

        if (yflag && xyflag)
        {
            LCD_DrawCircle(y, -x, thickness, Color);
        }
        else if (yflag)
        {
            LCD_DrawCircle(x, -y, thickness, Color);
        }
        else if (xyflag)
        {
            LCD_DrawCircle(y, x, thickness, Color);
        }
        else
        {
            LCD_DrawCircle(x, y, thickness, Color);
        }

        while (x < x1)  // 遍历X轴的每个点
        {
            x++;
            if (d < 0)  // 下一个点在当前点东方
            {
                d += incrE;
            }
            else  // 下一个点在当前点东北方
            {
                y++;
                d += incrNE;
            }

            /* 画每一个点，同时判断标志位，将坐标换回来 */
            if (yflag && xyflag)
            {
                LCD_DrawCircle(y, -x, thickness, Color);
            }
            else if (yflag)
            {
                LCD_DrawCircle(x, -y, thickness, Color);
            }
            else if (xyflag)
            {
                LCD_DrawCircle(y, x, thickness, Color);
            }
            else
            {
                LCD_DrawCircle(x, y, thickness, Color);
            }
        }
    }
}

/* LCD初始化 */
/**
 * @brief LCD初始化。
 * @return 无返回值
 */
void LCD_Init(void)
{
#if LCD_USE_SOFT_SPI
    BSP_GPIO_Init(LCD_SCL_PORT, LCD_SCL_PIN, OUT_PP);  // SPI2_SCK
    BSP_GPIO_Init(LCD_SDA_PORT, LCD_SDA_PIN, OUT_PP);  // SPI2_MOSI
#else
    BSP_SPI_ClkEnable(LCD_SPI);

    BSP_GPIO_Init(LCD_SCL_PORT, LCD_SCL_PIN, OUT_AF_PP);  // SPI2_SCK
    BSP_GPIO_Init(LCD_SDA_PORT, LCD_SDA_PIN, OUT_AF_PP);  // SPI2_MOSI

    SPI_InitTypeDef SPI_InitStructure = { 0 };
    SPI_InitStructure.SPI_Direction = SPI_Direction_1Line_Tx;  // SPI设置为单线半双工
    SPI_InitStructure.SPI_Mode = SPI_Mode_Master;              // 设置SPI工作模式:设置为主SPI
    SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;          // 设置SPI的数据大小:SPI发送接收8位帧结构
    SPI_InitStructure.SPI_CPOL = SPI_CPOL_Low;                 // 串行同步时钟的空闲状态为低电平
    SPI_InitStructure.SPI_CPHA = SPI_CPHA_1Edge;               // 串行同步时钟的第一个跳变沿（上升或下降）数据被采样

    SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_4;  // 定义波特率预分频的值
    SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;                           // 主机模式，使用软件控制NSS引脚
    SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;                  // 指定数据传输从MSB位还是LSB位开始:数据传输从MSB位开始
    SPI_InitStructure.SPI_CRCPolynomial = 0;                            // CRC值计算的多项式
    SPI_Init(LCD_SPI, &SPI_InitStructure);                              // 根据SPI_InitStruct中指定的参数初始化外设SPIx寄存器

    SPI_Cmd(LCD_SPI, ENABLE);  // 使能SPI外设
#endif

    BSP_GPIO_Init(LCD_RES_PORT, LCD_RES_PIN, OUT_PP);
    BSP_GPIO_Init(LCD_DC_PORT, LCD_DC_PIN, OUT_PP);
    BSP_GPIO_Init(LCD_CS_PORT, LCD_CS_PIN, OUT_PP);
    BSP_GPIO_Init(LCD_BLK_PORT, LCD_BLK_PIN, OUT_PP);

    LCD_WR_BLK(0); /* 打开背光 */
    LCD_WR_RES(0); /* 复位 */
    Delay_Ms(100); /* 延时 */
    LCD_WR_RES(1); /* 释放复位 */
    Delay_Ms(10);
    LCD_WR_REG(0x01); /* 软件复位 */
    Delay_Ms(150);
    LCD_WR_REG(0x11); /* 睡眠模式关闭 */
    Delay_Ms(1200);   /* 延时 */
    LCD_WR_BLK(1); /* 打开背光 */

    LCD_WR_REG(0x3A);   /* 设置像素格式 */
    LCD_WR_DATA8(0x05); /* 设置为18位RGB格式 */

    LCD_WR_REG(0xB2);   /* 设置帧速率控制 */
    LCD_WR_DATA8(0x0C); /* 设置帧速率控制参数 */
    LCD_WR_DATA8(0x0C);
    LCD_WR_DATA8(0x00);
    LCD_WR_DATA8(0x33);
    LCD_WR_DATA8(0x33);

    LCD_WR_REG(0xB7);   /* 设置输出控制 */
    LCD_WR_DATA8(0x35); /* 设置输出控制参数 */

    LCD_WR_REG(0xBB);   /* 设置VCOM控制 */
    LCD_WR_DATA8(0x19); /* 设置VCOM控制参数 */

    LCD_WR_REG(0xC2);   /* 设置功率控制 */
    LCD_WR_DATA8(0x01); /* 设置功率控制参数 */

    LCD_WR_REG(0xC0);   /* 设置电源控制 */
    LCD_WR_DATA8(0x2C); /* 设置电源控制参数 */

    LCD_WR_REG(0xC3);   /* 设置功率控制 */
    LCD_WR_DATA8(0x12); /* 设置功率控制参数 */

    LCD_WR_REG(0xC4);   /* 设置功率控制 */
    LCD_WR_DATA8(0x20); /* 设置功率控制参数 */

    LCD_WR_REG(0xC6);   /* 设置功率控制 */
    LCD_WR_DATA8(0x0F); /* 设置功率控制参数 */

    LCD_WR_REG(0xD0);   /* 设置功率控制 */
    LCD_WR_DATA8(0xA4); /* 设置功率控制参数 */
    LCD_WR_DATA8(0xA1); /* 设置功率控制参数 */

    LCD_WR_REG(0xE0);   /* 设置正伽马控制 */
    LCD_WR_DATA8(0xD0); /* 设置正伽马控制参数 */
    LCD_WR_DATA8(0x04);
    LCD_WR_DATA8(0x0D);
    LCD_WR_DATA8(0x11);
    LCD_WR_DATA8(0x13);
    LCD_WR_DATA8(0x2B);
    LCD_WR_DATA8(0x3F);
    LCD_WR_DATA8(0x54);
    LCD_WR_DATA8(0x4C);
    LCD_WR_DATA8(0x18);
    LCD_WR_DATA8(0x0D);
    LCD_WR_DATA8(0x0B);
    LCD_WR_DATA8(0x1F);
    LCD_WR_DATA8(0x23);

    LCD_WR_REG(0xE1);   /* 设置负伽马控制 */
    LCD_WR_DATA8(0xD0); /* 设置负伽马控制参数 */
    LCD_WR_DATA8(0x04);
    LCD_WR_DATA8(0x0C);
    LCD_WR_DATA8(0x11);
    LCD_WR_DATA8(0x13);
    LCD_WR_DATA8(0x2C);
    LCD_WR_DATA8(0x3F);
    LCD_WR_DATA8(0x44);
    LCD_WR_DATA8(0x51);
    LCD_WR_DATA8(0x2F);
    LCD_WR_DATA8(0x1F);
    LCD_WR_DATA8(0x1F);
    LCD_WR_DATA8(0x20);
    LCD_WR_DATA8(0x23);

    LCD_WR_REG(0x21); /* 设置内存访问方向 */
    Delay_Ms(120);

    LCD_WR_DATA8(0x29);

    LCD_SetDirection(LCD_VERTICAL);                    /* 设置显示方向为垂直 */
    LCD_SetFontSize(LCD_FontSize16);
    LCD_Fill(0, 0, g_LCD.Width, g_LCD.Height, 0xFFFF); /* 清空多余显示 */
}
