/***************************************************************************************
  * 本程序由江协科技创建并免费开源共享
  * 你可以任意查看、使用和修改，并应用到自己的项目之中
  * 程序版权归江协科技所有，任何人或组织不得将其据为己有
  * 
  * 程序名称：				0.96寸OLED显示屏驱动程序（4针脚I2C接口）
  * 程序创建时间：			2023.10.24
  * 当前程序版本：			V2.0
  * 当前版本发布时间：		2024.10.20
  * 
  * 江协科技官方网站：		jiangxiekeji.com
  * 江协科技官方淘宝店：	jiangxiekeji.taobao.com
  * 程序介绍及更新动态：	jiangxiekeji.com/tutorial/oled.html
  * 
  * 如果你发现程序中的漏洞或者笔误，可通过邮件向我们反馈：feedback@jiangxiekeji.com
  * 发送邮件之前，你可以先到更新动态页面查看最新程序，如果此问题已经修改，则无需再发邮件
  ***************************************************************************************
  */

#include "bsp_system.h"
#include "bsp_oled.h"
#include "gui.h"
#include <string.h>
#include <math.h>
#include <stdio.h>
#include <stdarg.h>

/*工具函数*********************/

/*工具函数仅供内部部分函数使用*/

/**
  * 函    数：次方函数
  * 参    数：X 底数
  * 参    数：Y 指数
  * 返 回 值：等于X的Y次方
   * @brief  处理OLEDPow相关数据
   * @param  X X 坐标或输入值
   * @param  Y Y 坐标或输入值
   * @return 返回状态码，0 表示成功
  */
uint32_t OLED_Pow(uint32_t X, uint32_t Y)
{
	uint32_t Result = 1;	//结果默认为1
	while (Y --)			//累乘Y次
	{
		Result *= X;		//每次把X累乘到结果上
	}
	return Result;
}

/*********************工具函数*/

/*功能函数*********************/

extern GUI_DeviceInfo_T g_OLED_DeviceInfo;

/**
  * 函    数：将OLED显存数组全部清零
  * 参    数：无
  * 返 回 值：无
   * @brief  清空OLED
   * @return 无返回值
  */
void OLED_Clear(void)
{
    if (g_OLED_DeviceInfo.tagInfo == NULL) { return; }
    uint32_t *s_OLED_VRAM = (uint32_t*)g_OLED_DeviceInfo.tagInfo;
    Memory_Set(s_OLED_VRAM, 0, 32768);
}

/**
  * 函    数：将OLED显存数组部分清零
  * 参    数：X 指定区域左上角的横坐标，范围：-32768~32767，屏幕区域：0~127
  * 参    数：Y 指定区域左上角的纵坐标，范围：-32768~32767，屏幕区域：0~63
  * 参    数：Width 指定区域的宽度，范围：0~128
  * 参    数：Height 指定区域的高度，范围：0~64
  * 返 回 值：无
   * @brief  清空Area
   * @param  X X 坐标或输入值
   * @param  Y Y 坐标或输入值
   * @param  Width 宽度
   * @param  Height 高度
   * @return 无返回值
  */
void OLED_ClearArea(int16_t X, int16_t Y, uint8_t Width, uint8_t Height)
{
    GUI_BasePainter_Fill(&g_OLED_DeviceInfo, X, Y, Width, Height, GUI_BLACK);
}

/**
  * 函    数：将OLED显存数组全部取反
  * 参    数：无
  * 返 回 值：无
   * @brief  处理OLEDReverse相关数据
   * @return 无返回值
  */
void OLED_Reverse(void)
{
	OLED_ReverseArea(0, 0, 128, 64);
}
	
/**
  * 函    数：将OLED显存数组部分取反
  * 参    数：X 指定区域左上角的横坐标，范围：-32768~32767，屏幕区域：0~127
  * 参    数：Y 指定区域左上角的纵坐标，范围：-32768~32767，屏幕区域：0~63
  * 参    数：Width 指定区域的宽度，范围：0~128
  * 参    数：Height 指定区域的高度，范围：0~64
  * 返 回 值：无
   * @brief  处理OLEDReverseArea相关数据
   * @param  X X 坐标或输入值
   * @param  Y Y 坐标或输入值
   * @param  Width 宽度
   * @param  Height 高度
   * @return 无返回值
  */
void OLED_ReverseArea(int16_t X, int16_t Y, uint8_t Width, uint8_t Height)
{
	int16_t i, j;
	
    if (g_OLED_DeviceInfo.tagInfo == NULL) { return; }
    
	for (j = Y; j < Y + Height; j ++)		//遍历指定页
	{
		for (i = X; i < X + Width; i ++)	//遍历指定列
		{
            uint32_t index = j * g_OLED_DeviceInfo.Width + i;
            uint32_t *ptr = &((uint32_t*)g_OLED_DeviceInfo.tagInfo)[index];
            *ptr = ~(*ptr) & 0x00FFFFFF;
		}
	}
}

/**
  * 函    数：OLED显示字符串（支持ASCII码和中文混合写入）
  * 参    数：X 指定字符串左上角的横坐标，范围：-32768~32767，屏幕区域：0~127
  * 参    数：Y 指定字符串左上角的纵坐标，范围：-32768~32767，屏幕区域：0~63
  * 参    数：String 指定要显示的字符串，范围：ASCII码可见字符或中文字符组成的字符串
  * 参    数：FontSize 指定字体大小
  *           范围：OLED_8X16		宽8像素，高16像素
  *                 OLED_6X8		宽6像素，高8像素
  * 返 回 值：无
   * @brief  显示字符串
   * @param  X X 坐标或输入值
   * @param  Y Y 坐标或输入值
   * @param  String 输入字符串
   * @param  FontSize FontSize 整数参数
   * @return 无返回值
  */
void OLED_ShowString(int16_t X, int16_t Y, char *String, uint8_t FontSize)
{
	uint16_t i = 0;
	char SingleChar[5];
	uint8_t CharLength = 0;
	uint16_t XOffset = 0;
	uint16_t pIndex;
	
    /* FontSize = 16x8时，直接使用原来的绘图函数 */
    if (FontSize == OLED_8X16)
    {
        /* OLED反色之前，直接使用黑白绘制 */
        GUI_BasePainter_SetShowFont(&g_OLED_DeviceInfo, &g_GUI_FontGB2312_16);
        GUI_BasePainter_ShowString(&g_OLED_DeviceInfo, X, Y, String, GUI_WHITE, GUI_BLACK);
        return;
    }
    
	while (String[i] != '\0')	//遍历字符串
	{
        /*使用OLED_ShowChar显示此字符*/
        if (String[i] >= ' ' && String[i] <= '~')
        {
            OLED_ShowImage(X + XOffset, Y, 6, 8, OLED_F6x8[String[i] - ' ']);
        }
        XOffset += FontSize, i += 1;
	}
}

/**
  * 函    数：OLED显示字符
  * 参    数：X 指定字符串左上角的横坐标，范围：-32768~32767，屏幕区域：0~127
  * 参    数：Y 指定字符串左上角的纵坐标，范围：-32768~32767，屏幕区域：0~63
  * 参    数：ch 指定要显示的字符，范围：ASCII码可见字符的字符
  * 参    数：FontSize 指定字体大小
  *           范围：OLED_8X16		宽8像素，高16像素
  *                 OLED_6X8		宽6像素，高8像素
  * 返 回 值：无
   * @brief  显示Char
   * @param  X X 坐标或输入值
   * @param  Y Y 坐标或输入值
   * @param  ch ch 整数参数
   * @param  FontSize FontSize 整数参数
   * @return 无返回值
  */
void OLED_ShowChar(int16_t X, int16_t Y, char ch, uint8_t FontSize)
{
    char str[2] = { ch, '\0' };
    OLED_ShowString(X, Y, str, FontSize);
}

/**
  * 函    数：OLED显示数字（十进制，正整数）
  * 参    数：X 指定数字左上角的横坐标，范围：-32768~32767，屏幕区域：0~127
  * 参    数：Y 指定数字左上角的纵坐标，范围：-32768~32767，屏幕区域：0~63
  * 参    数：Number 指定要显示的数字，范围：0~4294967295
  * 参    数：Length 指定数字的长度，范围：0~10
  * 参    数：FontSize 指定字体大小
  *           范围：OLED_8X16		宽8像素，高16像素
  *                 OLED_6X8		宽6像素，高8像素
  * 返 回 值：无
   * @brief  显示Num
   * @param  X X 坐标或输入值
   * @param  Y Y 坐标或输入值
   * @param  Number Number 整数参数
   * @param  Length 缓冲区长度
   * @param  FontSize FontSize 整数参数
   * @return 无返回值
  */
void OLED_ShowNum(int16_t X, int16_t Y, uint32_t Number, uint8_t Length, uint8_t FontSize)
{
	uint8_t i;
	for (i = 0; i < Length; i++)		//遍历数字的每一位							
	{
		/*调用OLED_ShowChar函数，依次显示每个数字*/
		/*Number / OLED_Pow(10, Length - i - 1) % 10 可以十进制提取数字的每一位*/
		/*+ '0' 可将数字转换为字符格式*/
		OLED_ShowChar(X + i * FontSize, Y, Number / OLED_Pow(10, Length - i - 1) % 10 + '0', FontSize);
	}
}

/**
  * 函    数：OLED显示有符号数字（十进制，整数）
  * 参    数：X 指定数字左上角的横坐标，范围：-32768~32767，屏幕区域：0~127
  * 参    数：Y 指定数字左上角的纵坐标，范围：-32768~32767，屏幕区域：0~63
  * 参    数：Number 指定要显示的数字，范围：-2147483648~2147483647
  * 参    数：Length 指定数字的长度，范围：0~10
  * 参    数：FontSize 指定字体大小
  *           范围：OLED_8X16		宽8像素，高16像素
  *                 OLED_6X8		宽6像素，高8像素
  * 返 回 值：无
   * @brief  显示SignedNum
   * @param  X X 坐标或输入值
   * @param  Y Y 坐标或输入值
   * @param  Number Number 整数参数
   * @param  Length 缓冲区长度
   * @param  FontSize FontSize 整数参数
   * @return 无返回值
  */
void OLED_ShowSignedNum(int16_t X, int16_t Y, int32_t Number, uint8_t Length, uint8_t FontSize)
{
	uint8_t i;
	uint32_t Number1;
	
	if (Number >= 0)						//数字大于等于0
	{
		OLED_ShowChar(X, Y, '+', FontSize);	//显示+号
		Number1 = Number;					//Number1直接等于Number
	}
	else									//数字小于0
	{
		OLED_ShowChar(X, Y, '-', FontSize);	//显示-号
		Number1 = -Number;					//Number1等于Number取负
	}
	
	for (i = 0; i < Length; i++)			//遍历数字的每一位								
	{
		/*调用OLED_ShowChar函数，依次显示每个数字*/
		/*Number1 / OLED_Pow(10, Length - i - 1) % 10 可以十进制提取数字的每一位*/
		/*+ '0' 可将数字转换为字符格式*/
		OLED_ShowChar(X + (i + 1) * FontSize, Y, Number1 / OLED_Pow(10, Length - i - 1) % 10 + '0', FontSize);
	}
}

/**
  * 函    数：OLED显示十六进制数字（十六进制，正整数）
  * 参    数：X 指定数字左上角的横坐标，范围：-32768~32767，屏幕区域：0~127
  * 参    数：Y 指定数字左上角的纵坐标，范围：-32768~32767，屏幕区域：0~63
  * 参    数：Number 指定要显示的数字，范围：0x00000000~0xFFFFFFFF
  * 参    数：Length 指定数字的长度，范围：0~8
  * 参    数：FontSize 指定字体大小
  *           范围：OLED_8X16		宽8像素，高16像素
  *                 OLED_6X8		宽6像素，高8像素
  * 返 回 值：无
   * @brief  显示十六进制Num
   * @param  X X 坐标或输入值
   * @param  Y Y 坐标或输入值
   * @param  Number Number 整数参数
   * @param  Length 缓冲区长度
   * @param  FontSize FontSize 整数参数
   * @return 无返回值
  */
void OLED_ShowHexNum(int16_t X, int16_t Y, uint32_t Number, uint8_t Length, uint8_t FontSize)
{
	uint8_t i, SingleNumber;
	for (i = 0; i < Length; i++)		//遍历数字的每一位
	{
		/*以十六进制提取数字的每一位*/
		SingleNumber = Number / OLED_Pow(16, Length - i - 1) % 16;
		
		if (SingleNumber < 10)			//单个数字小于10
		{
			/*调用OLED_ShowChar函数，显示此数字*/
			/*+ '0' 可将数字转换为字符格式*/
			OLED_ShowChar(X + i * FontSize, Y, SingleNumber + '0', FontSize);
		}
		else							//单个数字大于10
		{
			/*调用OLED_ShowChar函数，显示此数字*/
			/*+ 'A' 可将数字转换为从A开始的十六进制字符*/
			OLED_ShowChar(X + i * FontSize, Y, SingleNumber - 10 + 'A', FontSize);
		}
	}
}

/**
  * 函    数：OLED显示二进制数字（二进制，正整数）
  * 参    数：X 指定数字左上角的横坐标，范围：-32768~32767，屏幕区域：0~127
  * 参    数：Y 指定数字左上角的纵坐标，范围：-32768~32767，屏幕区域：0~63
  * 参    数：Number 指定要显示的数字，范围：0x00000000~0xFFFFFFFF
  * 参    数：Length 指定数字的长度，范围：0~16
  * 参    数：FontSize 指定字体大小
  *           范围：OLED_8X16		宽8像素，高16像素
  *                 OLED_6X8		宽6像素，高8像素
  * 返 回 值：无
   * @brief  显示BinNum
   * @param  X X 坐标或输入值
   * @param  Y Y 坐标或输入值
   * @param  Number Number 整数参数
   * @param  Length 缓冲区长度
   * @param  FontSize FontSize 整数参数
   * @return 无返回值
  */
void OLED_ShowBinNum(int16_t X, int16_t Y, uint32_t Number, uint8_t Length, uint8_t FontSize)
{
	uint8_t i;
	for (i = 0; i < Length; i++)		//遍历数字的每一位	
	{
		/*调用OLED_ShowChar函数，依次显示每个数字*/
		/*Number / OLED_Pow(2, Length - i - 1) % 2 可以二进制提取数字的每一位*/
		/*+ '0' 可将数字转换为字符格式*/
		OLED_ShowChar(X + i * FontSize, Y, Number / OLED_Pow(2, Length - i - 1) % 2 + '0', FontSize);
	}
}

/**
  * 函    数：OLED显示浮点数字（十进制，小数）
  * 参    数：X 指定数字左上角的横坐标，范围：-32768~32767，屏幕区域：0~127
  * 参    数：Y 指定数字左上角的纵坐标，范围：-32768~32767，屏幕区域：0~63
  * 参    数：Number 指定要显示的数字，范围：-4294967295.0~4294967295.0
  * 参    数：IntLength 指定数字的整数位长度，范围：0~10
  * 参    数：FraLength 指定数字的小数位长度，范围：0~9，小数进行四舍五入显示
  * 参    数：FontSize 指定字体大小
  *           范围：OLED_8X16		宽8像素，高16像素
  *                 OLED_6X8		宽6像素，高8像素
  * 返 回 值：无
   * @brief  显示浮点数Num
   * @param  X X 坐标或输入值
   * @param  Y Y 坐标或输入值
   * @param  Number Number 浮点参数
   * @param  IntLength IntLength 整数参数
   * @param  FraLength FraLength 整数参数
   * @param  FontSize FontSize 整数参数
   * @return 无返回值
  */
void OLED_ShowFloatNum(int16_t X, int16_t Y, double Number, uint8_t IntLength, uint8_t FraLength, uint8_t FontSize)
{
	uint32_t PowNum, IntNum, FraNum;
	
	if (Number >= 0)						//数字大于等于0
	{
		OLED_ShowChar(X, Y, '+', FontSize);	//显示+号
	}
	else									//数字小于0
	{
		OLED_ShowChar(X, Y, '-', FontSize);	//显示-号
		Number = -Number;					//Number取负
	}
	
	/*提取整数部分和小数部分*/
	IntNum = Number;						//直接赋值给整型变量，提取整数
	Number -= IntNum;						//将Number的整数减掉，防止之后将小数乘到整数时因数过大造成错误
	PowNum = OLED_Pow(10, FraLength);		//根据指定小数的位数，确定乘数
	FraNum = round(Number * PowNum);		//将小数乘到整数，同时四舍五入，避免显示误差
	IntNum += FraNum / PowNum;				//若四舍五入造成了进位，则需要再加给整数
	
	/*显示整数部分*/
	OLED_ShowNum(X + FontSize, Y, IntNum, IntLength, FontSize);
	
	/*显示小数点*/
	OLED_ShowChar(X + (IntLength + 1) * FontSize, Y, '.', FontSize);
	
	/*显示小数部分*/
	OLED_ShowNum(X + (IntLength + 2) * FontSize, Y, FraNum, FraLength, FontSize);
}

/**
  * 函    数：OLED显示图像
  * 参    数：X 指定图像左上角的横坐标，范围：-32768~32767，屏幕区域：0~127
  * 参    数：Y 指定图像左上角的纵坐标，范围：-32768~32767，屏幕区域：0~63
  * 参    数：Width 指定图像的宽度，范围：0~128
  * 参    数：Height 指定图像的高度，范围：0~64
  * 参    数：Image 指定要显示的图像
  * 返 回 值：无
   * @brief  显示图像
   * @param  X X 坐标或输入值
   * @param  Y Y 坐标或输入值
   * @param  Width 宽度
   * @param  Height 高度
   * @param  Image Image 数据指针
   * @return 无返回值
  */
void OLED_ShowImage(int16_t X, int16_t Y, uint8_t Width, uint8_t Height, const uint8_t *Image)
{
    uint8_t byte_data;      // 当前字节数据
    int16_t draw_x, draw_y; // 实际绘制坐标
    int16_t row, col;       // 实际绘制坐标
    int16_t img_index = 0;  // 实际绘制坐标
    
    // 参数检查
    if (Width == 0 || Height == 0) return;
    OLED_ClearArea(X, Y, Width, Height);
    
    // 遍历图像的每一列（纵向取模，列优先）
    for (row = 0; row < (Height + 7) / 8; row++)
    {
        for (col = 0; col < Width; col++)
        {
            draw_x = X + col;
            draw_y = Y + row * 8;
            
            byte_data = Image[img_index++];
            
            // 遍历字节中的每一位（低位在上，bit0对应上边像素）
            if (byte_data & 0x01) { OLED_DrawPoint(draw_x, draw_y + 0); }
            if (byte_data & 0x02) { OLED_DrawPoint(draw_x, draw_y + 1); }
            if (byte_data & 0x04) { OLED_DrawPoint(draw_x, draw_y + 2); }
            if (byte_data & 0x08) { OLED_DrawPoint(draw_x, draw_y + 3); }
            if (byte_data & 0x10) { OLED_DrawPoint(draw_x, draw_y + 4); }
            if (byte_data & 0x20) { OLED_DrawPoint(draw_x, draw_y + 5); }
            if (byte_data & 0x40) { OLED_DrawPoint(draw_x, draw_y + 6); }
            if (byte_data & 0x80) { OLED_DrawPoint(draw_x, draw_y + 7); }
        }
        
    }
}

/**
  * 函    数：OLED使用printf函数打印格式化字符串
  * 参    数：X 指定格式化字符串左上角的横坐标，范围：-32768~32767，屏幕区域：0~127
  * 参    数：Y 指定格式化字符串左上角的纵坐标，范围：-32768~32767，屏幕区域：0~63
  * 参    数：FontSize 指定字体大小
  *           范围：OLED_8X16		宽8像素，高16像素
  *                 OLED_6X8		宽6像素，高8像素
  * 参    数：format 指定要显示的格式化字符串，范围：ASCII码可见字符或中文字符组成的字符串
  * 参    数：... 格式化字符串参数列表
  * 返 回 值：无
   * @brief  处理OLEDPrintf相关数据
   * @param  X X 坐标或输入值
   * @param  Y Y 坐标或输入值
   * @param  FontSize FontSize 整数参数
   * @param  format 格式化字符串
   * @return 无返回值
  */
void OLED_Printf(int16_t X, int16_t Y, uint8_t FontSize, char *format, ...)
{
	char *String = Memory_Malloc(MP_RAM_IN, 24);	// 定义字符数组
	va_list arg;						        	// 定义可变参数列表数据类型的变量arg
	va_start(arg, format);				        	// 从format开始，接收参数列表到arg变量
	vsnprintf(String, 24, format, arg);		        // 使用vsprintf打印格式化字符串和参数列表到字符数组中
	va_end(arg);						        	// 结束变量arg
	OLED_ShowString(X, Y, String, FontSize);        // OLED显示字符数组（字符串）
    Memory_Free(MP_RAM_IN, String);                 // 释放数组
}

/**
  * 函    数：OLED在指定位置画一个点
  * 参    数：X 指定点的横坐标，范围：-32768~32767，屏幕区域：0~127
  * 参    数：Y 指定点的纵坐标，范围：-32768~32767，屏幕区域：0~63
  * 返 回 值：无
   * @brief  绘制点
   * @param  X X 坐标或输入值
   * @param  Y Y 坐标或输入值
   * @return 无返回值
  */
void OLED_DrawPoint(int16_t X, int16_t Y)
{
    g_OLED_DeviceInfo.drawPointCallback(&g_OLED_DeviceInfo, X, Y, GUI_WHITE);
}

/**
  * 函    数：OLED获取指定位置点的值
  * 参    数：X 指定点的横坐标，范围：-32768~32767，屏幕区域：0~127
  * 参    数：Y 指定点的纵坐标，范围：-32768~32767，屏幕区域：0~63
  * 返 回 值：指定位置点是否处于点亮状态，1：点亮，0：熄灭
   * @brief  获取点
   * @param  X X 坐标或输入值
   * @param  Y Y 坐标或输入值
   * @return 返回状态码，0 表示成功
  */
uint8_t OLED_GetPoint(int16_t X, int16_t Y)
{
    if (g_OLED_DeviceInfo.tagInfo == NULL) { return 0; }
    
	if (X >= 0 && X <= 127 && Y >=0 && Y <= 63)		//超出屏幕的内容不读取
	{
		/*判断指定位置的数据*/
        uint32_t index = Y * g_OLED_DeviceInfo.Width + X;
        uint32_t *ptr = &((uint32_t*)g_OLED_DeviceInfo.tagInfo)[index];
		if (*ptr == GUI_WHITE)
		{
			return 1;	//为1，返回1
		}
	}
	
	return 0;		//否则，返回0
}

/**
  * 函    数：OLED画线
  * 参    数：X0 指定一个端点的横坐标，范围：-32768~32767，屏幕区域：0~127
  * 参    数：Y0 指定一个端点的纵坐标，范围：-32768~32767，屏幕区域：0~63
  * 参    数：X1 指定另一个端点的横坐标，范围：-32768~32767，屏幕区域：0~127
  * 参    数：Y1 指定另一个端点的纵坐标，范围：-32768~32767，屏幕区域：0~63
  * 返 回 值：无
   * @brief  绘制Line
   * @param  X0 X0 整数参数
   * @param  Y0 Y0 整数参数
   * @param  X1 左上角 X 坐标
   * @param  Y1 左上角 Y 坐标
   * @return 无返回值
  */
void OLED_DrawLine(int16_t X0, int16_t Y0, int16_t X1, int16_t Y1)
{
	GUI_BasePainter_DrawLine(&g_OLED_DeviceInfo, X0, Y0, X1, Y1, GUI_WHITE);
}

/**
  * 函    数：OLED矩形
  * 参    数：X 指定矩形左上角的横坐标，范围：-32768~32767，屏幕区域：0~127
  * 参    数：Y 指定矩形左上角的纵坐标，范围：-32768~32767，屏幕区域：0~63
  * 参    数：Width 指定矩形的宽度，范围：0~128
  * 参    数：Height 指定矩形的高度，范围：0~64
  * 参    数：IsFilled 指定矩形是否填充
  *           范围：OLED_UNFILLED		不填充
  *                 OLED_FILLED			填充
  * 返 回 值：无
   * @brief  绘制Rectangle
   * @param  X X 坐标或输入值
   * @param  Y Y 坐标或输入值
   * @param  Width 宽度
   * @param  Height 高度
   * @param  IsFilled IsFilled 整数参数
   * @return 无返回值
  */
void OLED_DrawRectangle(int16_t X, int16_t Y, uint8_t Width, uint8_t Height, uint8_t IsFilled)
{
    GUI_BasePainter_SetFillMode(&g_OLED_DeviceInfo, IsFilled == OLED_FILLED ? GUI_PAINTER_FILL_COLOR : GUI_PAINTER_FILL_NONE);
	GUI_BasePainter_DrawRectangle(&g_OLED_DeviceInfo, X, Y, Width, Height, GUI_WHITE);
}

/**
  * 函    数：OLED三角形
  * 参    数：X0 指定第一个端点的横坐标，范围：-32768~32767，屏幕区域：0~127
  * 参    数：Y0 指定第一个端点的纵坐标，范围：-32768~32767，屏幕区域：0~63
  * 参    数：X1 指定第二个端点的横坐标，范围：-32768~32767，屏幕区域：0~127
  * 参    数：Y1 指定第二个端点的纵坐标，范围：-32768~32767，屏幕区域：0~63
  * 参    数：X2 指定第三个端点的横坐标，范围：-32768~32767，屏幕区域：0~127
  * 参    数：Y2 指定第三个端点的纵坐标，范围：-32768~32767，屏幕区域：0~63
  * 参    数：IsFilled 指定三角形是否填充
  *           范围：OLED_UNFILLED		不填充
  *                 OLED_FILLED			填充
  * 返 回 值：无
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
void OLED_DrawTriangle(int16_t X0, int16_t Y0, int16_t X1, int16_t Y1, int16_t X2, int16_t Y2, uint8_t IsFilled)
{
    GUI_BasePainter_SetFillMode(&g_OLED_DeviceInfo, IsFilled == OLED_FILLED ? GUI_PAINTER_FILL_COLOR : GUI_PAINTER_FILL_NONE);
	GUI_BasePainter_DrawTriangle(&g_OLED_DeviceInfo, X0, Y0, X1, Y1, X2, Y2, GUI_WHITE);
}

/**
  * 函    数：OLED画圆
  * 参    数：X 指定圆的圆心横坐标，范围：-32768~32767，屏幕区域：0~127
  * 参    数：Y 指定圆的圆心纵坐标，范围：-32768~32767，屏幕区域：0~63
  * 参    数：Radius 指定圆的半径，范围：0~255
  * 参    数：IsFilled 指定圆是否填充
  *           范围：OLED_UNFILLED		不填充
  *                 OLED_FILLED			填充
  * 返 回 值：无
   * @brief  绘制Circle
   * @param  X X 坐标或输入值
   * @param  Y Y 坐标或输入值
   * @param  Radius Radius 整数参数
   * @param  IsFilled IsFilled 整数参数
   * @return 无返回值
  */
void OLED_DrawCircle(int16_t X, int16_t Y, uint8_t Radius, uint8_t IsFilled)
{
    GUI_BasePainter_SetFillMode(&g_OLED_DeviceInfo, IsFilled == OLED_FILLED ? GUI_PAINTER_FILL_COLOR : GUI_PAINTER_FILL_NONE);
	GUI_BasePainter_DrawCircle(&g_OLED_DeviceInfo, X, Y, Radius, GUI_WHITE);
}

/**
  * 函    数：OLED画椭圆
  * 参    数：X 指定椭圆的圆心横坐标，范围：-32768~32767，屏幕区域：0~127
  * 参    数：Y 指定椭圆的圆心纵坐标，范围：-32768~32767，屏幕区域：0~63
  * 参    数：A 指定椭圆的横向半轴长度，范围：0~255
  * 参    数：B 指定椭圆的纵向半轴长度，范围：0~255
  * 参    数：IsFilled 指定椭圆是否填充
  *           范围：OLED_UNFILLED		不填充
  *                 OLED_FILLED			填充
  * 返 回 值：无
   * @brief  绘制Ellipse
   * @param  X X 坐标或输入值
   * @param  Y Y 坐标或输入值
   * @param  A 第一个输入值
   * @param  B 第二个输入值
   * @param  IsFilled IsFilled 整数参数
   * @return 无返回值
  */
void OLED_DrawEllipse(int16_t X, int16_t Y, uint8_t A, uint8_t B, uint8_t IsFilled)
{
    GUI_BasePainter_SetFillMode(&g_OLED_DeviceInfo, IsFilled == OLED_FILLED ? GUI_PAINTER_FILL_COLOR : GUI_PAINTER_FILL_NONE);
	GUI_BasePainter_DrawEllipse(&g_OLED_DeviceInfo, X, Y, A, B, GUI_WHITE);
}

/**
  * 函    数：OLED画圆弧
  * 参    数：X 指定圆弧的圆心横坐标，范围：-32768~32767，屏幕区域：0~127
  * 参    数：Y 指定圆弧的圆心纵坐标，范围：-32768~32767，屏幕区域：0~63
  * 参    数：Radius 指定圆弧的半径，范围：0~255
  * 参    数：StartAngle 指定圆弧的起始角度，范围：-180~180
  *           水平向右为0度，水平向左为180度或-180度，下方为正数，上方为负数，顺时针旋转
  * 参    数：EndAngle 指定圆弧的终止角度，范围：-180~180
  *           水平向右为0度，水平向左为180度或-180度，下方为正数，上方为负数，顺时针旋转
  * 参    数：IsFilled 指定圆弧是否填充，填充后为扇形
  *           范围：OLED_UNFILLED		不填充
  *                 OLED_FILLED			填充
  * 返 回 值：无
   * @brief  绘制Arc
   * @param  X X 坐标或输入值
   * @param  Y Y 坐标或输入值
   * @param  Radius Radius 整数参数
   * @param  StartAngle StartAngle 整数参数
   * @param  EndAngle EndAngle 整数参数
   * @param  IsFilled IsFilled 整数参数
   * @return 无返回值
  */
void OLED_DrawArc(int16_t X, int16_t Y, uint8_t Radius, int16_t StartAngle, int16_t EndAngle, uint8_t IsFilled)
{
    GUI_BasePainter_SetFillMode(&g_OLED_DeviceInfo, IsFilled == OLED_FILLED ? GUI_PAINTER_FILL_COLOR : GUI_PAINTER_FILL_NONE);
	GUI_BasePainter_DrawArc(&g_OLED_DeviceInfo, X, Y, Radius, StartAngle, EndAngle, GUI_WHITE);
}

/*********************功能函数*/


/*****************江协科技|版权所有****************/
/*****************jiangxiekeji.com*****************/
