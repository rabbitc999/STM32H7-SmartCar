#include "gui.h"

/**
 * @brief LCD设备信息结构体实例
 * @details 初始化LCD设备的所有回调函数和参数，适配240x320分辨率的LCD屏幕
 */
extern GUI_DeviceInfo_T g_LCD_DeviceInfo;

uint16_t GUI_MenuGetStringLineUp(GUI_Device_T *baseUi, uint16_t line);
uint16_t GUI_MenuGetCharOffset(GUI_Device_T *baseUi);
uint16_t GUI_MenuGetScrollBarWidth(GUI_Device_T *baseUi);

/* ==================== 基础绘图函数实现 ==================== */

/**
 * @brief 绘制小字体
 * @param x X坐标
 * @param y Y坐标
 * @param string 字符串内容
 * @param fontColor 字体颜色
 * @param BlackColor 背景颜色
 * @return None
 */
void GUI_DrawString(uint16_t x, uint16_t y, const char *string, uint16_t fontSize, uint16_t fontColor, uint16_t BlackColor)
{
    GUI_LCD_SetShowFont(fontSize);
    GUI_LCD_ShowString(x, y, string, fontColor, BlackColor);
    GUI_LCD_SetShowFont(GUI_FONT_TYPE_GB2312_16);  /* 恢复默认大小 */
}

/**
 * @brief 在LCD上绘制一个点
 * @details 通过适配器函数调用底层LCD驱动
 *
 * @param x 点的X坐标
 * @param y 点的Y坐标
 * @param color 点的颜色（16位RGB565格式）
 */
void GUI_LCD_DrawPoint(uint16_t x, uint16_t y, uint16_t color)
{
    GUI_LCD_DrawPointAdapter(&g_LCD_DeviceInfo, x, y, color);
}

/**
 * @brief 在LCD上绘制一条直线
 * @details 使用gui_painter的直线绘制算法
 *
 * @param x1 起点X坐标
 * @param y1 起点Y坐标
 * @param x2 终点X坐标
 * @param y2 终点Y坐标
 * @param color 线条颜色（16位RGB565格式）
 */
void GUI_LCD_DrawLine(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color)
{
    GUI_BasePainter_DrawLine(&g_LCD_DeviceInfo, x1, y1, x2, y2, color);
}

/**
 * @brief 在LCD上绘制一个圆
 * @details 使用gui_painter的圆形绘制算法，仅绘制边框
 *
 * @param x 圆心X坐标
 * @param y 圆心Y坐标
 * @param radius 圆半径
 * @param color 圆形颜色（16位RGB565格式）
 */
void GUI_LCD_DrawCircle(uint16_t x, uint16_t y, uint16_t radius, uint16_t color)
{
    GUI_BasePainter_DrawCircle(&g_LCD_DeviceInfo, x, y, radius, color);
}

/**
 * @brief 在LCD上显示图像缓冲区
 * @details 通过适配器函数调用底层LCD驱动
 *
 * @param x 图像左上角X坐标
 * @param y 图像左上角Y坐标
 * @param Width 图像宽度
 * @param Height 图像高度
 * @param buffer 图像数据缓冲区（16位RGB565格式）
 */
void GUI_LCD_DrawBuffer(uint16_t x, uint16_t y, uint16_t Width, uint16_t Height, uint16_t *buffer)
{
    GUI_LCD_DrawBufferAdapter(&g_LCD_DeviceInfo, x, y, (uint8_t *)buffer, Width, Height);
}

/* ==================== 菜单相关绘图函数实现 ==================== */

/**
 * @brief 在指定位置显示字符串
 * @param baseUi 指向菜单设备的指针
 * @param x X坐标
 * @param line 行号
 * @param string 字符串内容
 * @param fontColor 字体颜色
 * @param BlackColor 背景颜色
 * @return None
 */
void GUI_MenuShowString(GUI_Device_T *baseUi, uint16_t x, uint16_t line, const char *string, uint16_t fontColor, uint16_t BlackColor)
{
    GUI_LCD_SetShowFont(GUI_FONT_TYPE_GB2312_24);
    uint16_t StartX, StartY, Width, Height;
    StartX = baseUi->menuPainter.StartX + x;
    StartY = baseUi->menuPainter.StartY + GUI_MenuGetStringLineUp(baseUi, line) + GUI_MenuGetCharOffset(baseUi);
    Width = String_GetLength(string, baseUi->menuPainter.Width / baseUi->menuPainter.charWidth) * baseUi->menuPainter.charWidth;
    Height = baseUi->menuPainter.charHeight;
    GUI_LCD_FillColor(StartX, StartY + Height - 1, Width, 1, BlackColor);
    GUI_LCD_ShowString(StartX, StartY, string, fontColor, BlackColor);
}

/**
 * @brief 在指定位置显示整数
 * @param baseUi 指向菜单设备的指针
 * @param x X坐标
 * @param line 行号
 * @param number 整数值
 * @param fontColor 字体颜色
 * @param BlackColor 背景颜色
 * @return None
 */
void GUI_MenuShowInt(GUI_Device_T *baseUi, uint16_t x, uint16_t line, int32_t number, uint16_t fontColor, uint16_t BlackColor)
{
    /* 定义一个字符数组，用于存储转换后的字符串 */
    static char temp[9];

    /* 将整数转换为字符串 */
    sprintf(temp, "%8d", number);

    /* 在指定位置显示字符串 */
    GUI_MenuShowString(baseUi, baseUi->menuPainter.StartX + x, line, temp, fontColor, BlackColor);
}

/**
 * @brief 在指定位置显示单精度浮点数
 * @param baseUi 指向菜单设备的指针
 * @param x X坐标
 * @param line 行号
 * @param number 单精度浮点数值
 * @param fontColor 字体颜色
 * @param BlackColor 背景颜色
 * @return None
 */
void GUI_MenuShowFloat(GUI_Device_T *baseUi, uint16_t x, uint16_t line, float number, uint16_t fontColor, uint16_t BlackColor)
{
    /* 定义一个字符数组，用于存储转换后的字符串 */
    static char temp[9];

    /* 将单精度浮点数转换为字符串 */
    sprintf(temp, "%8.2f", number);

    /* 在指定位置显示字符串 */
    GUI_MenuShowString(baseUi, baseUi->menuPainter.StartX + x, line, temp, fontColor, BlackColor);
}

/**
 * @brief 绘制菜单项的背景矩形
 * @details 根据菜单设备的配置计算矩形位置和大小，然后填充颜色
 *
 * @param baseUi 菜单设备结构体指针
 * @param line 菜单项行号
 * @param color 背景颜色（16位RGB565格式）
 */
void GUI_LCD_MenuDrawRectangle(GUI_Device_T *baseUi, uint16_t line, uint16_t color)
{
    uint16_t x = baseUi->menuPainter.StartX;
    uint16_t y = baseUi->menuPainter.StartY + GUI_MenuGetStringLineUp(baseUi, line);
    uint16_t Width = baseUi->menuPainter.Width;
    if (line >= 1) { Width -= GUI_MenuGetScrollBarWidth(baseUi); }
    uint16_t Height = baseUi->menuPainter.lineInterval;
    GUI_LCD_FillAdapter(&g_LCD_DeviceInfo, x, y, Width, Height, color);

}

/**
 * @brief 清除菜单显示区域
 * @details 用黑色填充整个菜单显示区域
 *
 * @param baseUi 菜单设备结构体指针
 */
void GUI_LCD_MenuClearShow(GUI_Device_T *baseUi)
{
    GUI_LCD_FillAdapter(&g_LCD_DeviceInfo, baseUi->menuPainter.StartX, baseUi->menuPainter.StartY,
                       baseUi->menuPainter.Width, baseUi->menuPainter.Height, GUI_BLACK);
}

/* ==================== 扩展绘图函数实现 ==================== */

/**
 * @brief 在LCD上绘制粗直线
 * @details 使用gui_painter的粗线绘制算法
 *
 * @param x0 起点X坐标
 * @param y0 起点Y坐标
 * @param x1 终点X坐标
 * @param y1 终点Y坐标
 * @param thickness 线条粗细（像素）
 * @param color 线条颜色（16位RGB565格式）
 */
void GUI_LCD_DrawThickLine(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint8_t thickness, uint16_t color)
{
    GUI_BasePainter_DrawThickLine(&g_LCD_DeviceInfo, x0, y0, x1, y1, thickness, color);
}

/**
 * @brief 在LCD上绘制填充矩形
 * @details 使用gui_painter的矩形绘制算法，填充整个矩形区域
 *
 * @param x 矩形左上角X坐标
 * @param y 矩形左上角Y坐标
 * @param Width 矩形宽度
 * @param Height 矩形高度
 * @param color 填充颜色（16位RGB565格式）
 */
void GUI_LCD_FillColor(uint16_t x, uint16_t y, uint16_t Width, uint16_t Height, uint16_t color)
{
    GUI_BasePainter_Fill(&g_LCD_DeviceInfo, x, y, Width, Height, color);
}

/**
 * @brief 在LCD上绘制填充圆
 * @details 使用gui_painter的圆形绘制算法，填充整个圆形区域
 *
 * @param x 圆心X坐标
 * @param y 圆心Y坐标
 * @param radius 圆半径
 * @param color 填充颜色（16位RGB565格式）
 */
void GUI_LCD_DrawFilledCircle(uint16_t x, uint16_t y, uint8_t radius, uint16_t color)
{
    GUI_BasePainter_DrawCircle(&g_LCD_DeviceInfo, x, y, radius, color);
}

/**
 * @brief 在LCD上绘制椭圆
 * @details 使用gui_painter的椭圆绘制算法
 *
 * @param x 椭圆中心X坐标
 * @param y 椭圆中心Y坐标
 * @param a 椭圆长半轴
 * @param b 椭圆短半轴
 * @param color 椭圆颜色（16位RGB565格式）
 * @param fill 填充标志：0=仅边框，1=填充
 */
void GUI_LCD_DrawEllipse(uint16_t x, uint16_t y, uint8_t a, uint8_t b, uint16_t color)
{
    GUI_BasePainter_DrawEllipse(&g_LCD_DeviceInfo, x, y, a, b, color);
}

/**
 * @brief 在LCD上绘制三角形
 * @details 使用gui_painter的三角形绘制算法
 *
 * @param x0 第一个顶点X坐标
 * @param y0 第一个顶点Y坐标
 * @param x1 第二个顶点X坐标
 * @param y1 第二个顶点Y坐标
 * @param x2 第三个顶点X坐标
 * @param y2 第三个顶点Y坐标
 * @param color 三角形颜色（16位RGB565格式）
 * @param fill 填充标志：0=仅边框，1=填充
 */
void GUI_LCD_DrawTriangle(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color)
{
    GUI_BasePainter_DrawTriangle(&g_LCD_DeviceInfo, x0, y0, x1, y1, x2, y2, color);
}

/* ==================== 兼容性函数实现 ==================== */

/**
 * @brief 清除菜单显示区域（兼容性函数）
 * @details 调用GUI_LCD_MenuClearShow，保持与旧版本接口的兼容性
 *
 * @param baseUi 菜单设备结构体指针
 */
void GUI_MenuClearShow(GUI_Device_T *baseUi)
{
    GUI_LCD_MenuClearShow(baseUi);
}

/**
 * @brief 绘制菜单项背景矩形（兼容性函数）
 * @details 调用GUI_LCD_MenuDrawRectangle，保持与旧版本接口的兼容性
 *
 * @param baseUi 菜单设备结构体指针
 * @param line 菜单项行号
 * @param color 背景颜色（16位RGB565格式）
 */
void GUI_MenuDrawRectangle(GUI_Device_T *baseUi, uint16_t line, uint16_t color)
{
    GUI_LCD_MenuDrawRectangle(baseUi, line, color);
}

/**
 * @brief 绘制菜单项的扩展背景矩形
 * @details 调用GUI_LCD_MenuDrawRectangleEx，保持与旧版本接口的兼容性
 *
 * @param baseUi 菜单设备结构体指针
 * @param x 矩形左上角X坐标
 * @param y 矩形左上角Y坐标
 * @param Width 矩形宽度
 * @param Height 矩形高度
 * @param color 填充颜色（16位RGB565格式）
 */
void GUI_MenuDrawRectangleEx(GUI_Device_T *baseUi, uint16_t x, uint16_t y, uint16_t Width, uint16_t Height, uint16_t color)
{
    if (baseUi == NULL) {
        return;
    }
    
    /* 调用底层填充函数 */
    GUI_LCD_FillAdapter(&g_LCD_DeviceInfo, x, y, Width, Height, color);
}


/**
 * @brief 绘制一个点（兼容性函数）
 * @details 调用GUI_LCD_DrawPoint，保持与旧版本接口的兼容性
 *
 * @param x 点的X坐标
 * @param y 点的Y坐标
 * @param color 点的颜色（16位RGB565格式）
 */
void GUI_DrawPoint(uint16_t x, uint16_t y, uint16_t color)
{
    GUI_LCD_DrawPoint(x, y, color);
}

/**
 * @brief 绘制一条线段（兼容性函数）
 * @details 调用GUI_LCD_DrawLine，保持与旧版本接口的兼容性
 *
 * @param x1 起点X坐标
 * @param y1 起点Y坐标
 * @param x2 终点X坐标
 * @param y2 终点Y坐标
 * @param color 线条颜色（16位RGB565格式）
 */
void GUI_DrawLine(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color)
{
    GUI_LCD_DrawLine(x1, y1, x2, y2, color);
}

/**
 * @brief 绘制一个圆（兼容性函数）
 * @details 调用GUI_LCD_DrawCircle，保持与旧版本接口的兼容性
 *
 * @param x 圆心X坐标
 * @param y 圆心Y坐标
 * @param radius 圆半径
 * @param color 圆形颜色（16位RGB565格式）
 */
void GUI_DrawCircle(uint16_t x, uint16_t y, uint16_t radius, uint16_t color)
{
    GUI_LCD_DrawCircle(x, y, radius, color);
}

/**
 * @brief 更新指定区域（兼容性函数）
 * @details 调用GUI_LCD_DrawBuffer，保持与旧版本接口的兼容性
 *
 * @param x 区域左上角X坐标
 * @param y 区域左上角Y坐标
 * @param Width 区域宽度
 * @param Height 区域高度
 * @param buffer 图像数据缓冲区（16位RGB565格式）
 */
void GUI_DrawBuffer(uint16_t x, uint16_t y, uint16_t Width, uint16_t Height, uint16_t *buffer)
{
    GUI_LCD_DrawBuffer(x, y, Width, Height, buffer);
}

/* ==================== 基础字体显示函数实现 ==================== */

/**
 * @brief LCD显示字符串
 */
void GUI_LCD_ShowString(uint16_t x, uint16_t y, const char *str, uint16_t foreColor, uint16_t backColor)
{
    GUI_BasePainter_ShowString(&g_LCD_DeviceInfo, x, y, str, foreColor, backColor);
}

/**
 * @brief LCD在指定区域内显示字符串（支持自动换行）
 */
void GUI_LCD_ShowStringBlock(uint16_t x, uint16_t y, uint16_t Width, uint16_t Height, const char *str, uint16_t foreColor, uint16_t backColor)
{
    GUI_BasePainter_ShowStringBlock(&g_LCD_DeviceInfo, x, y, Width, Height, str, foreColor, backColor);
}

/**
 * @brief LCD显示整数
 */
void GUI_LCD_ShowNumber(uint16_t x, uint16_t y, int32_t number, uint8_t length, uint16_t foreColor, uint16_t backColor, uint8_t showSign)
{
    GUI_BasePainter_ShowNumber(&g_LCD_DeviceInfo, x, y, number, length, foreColor, backColor, showSign);
}

/**
 * @brief LCD显示十六进制数字
 */
void GUI_LCD_ShowHexNumber(uint16_t x, uint16_t y, uint32_t number, uint8_t length, uint16_t foreColor, uint16_t backColor)
{
    GUI_BasePainter_ShowHexNumber(&g_LCD_DeviceInfo, x, y, number, length, foreColor, backColor);
}

/**
 * @brief LCD显示二进制数字
 */
void GUI_LCD_ShowBinNumber(uint16_t x, uint16_t y, uint32_t number, uint8_t length, uint16_t foreColor, uint16_t backColor)
{
    GUI_BasePainter_ShowBinNumber(&g_LCD_DeviceInfo, x, y, number, length, foreColor, backColor);
}

/**
 * @brief LCD显示浮点数
 */
void GUI_LCD_ShowFloatNumber(uint16_t x, uint16_t y, double number, uint8_t intLength, uint8_t fraLength, uint16_t foreColor, uint16_t backColor, uint8_t showSign)
{
    GUI_BasePainter_ShowFloatNumber(&g_LCD_DeviceInfo, x, y, number, intLength, fraLength, foreColor, backColor, showSign);
}

/**
 * @brief LCD格式化字符串打印
 */
void GUI_LCD_Printf(uint16_t x, uint16_t y, uint16_t foreColor, uint16_t backColor, const char *format, ...)
{
    va_list args;

    va_start(args, format);

    static char buffer[256];
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    GUI_BasePainter_ShowString(&g_LCD_DeviceInfo, x, y, buffer, foreColor, backColor);
}

/**
 * @brief LCD格式化字符串打印（带区域）
 */
void GUI_LCD_PrintfBlock(uint16_t x, uint16_t y, uint16_t Width, uint16_t Height, uint16_t foreColor, uint16_t backColor, const char *format, ...)
{
    va_list args;
    va_start(args, format);

    static char buffer[256];
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    GUI_BasePainter_ShowStringBlock(&g_LCD_DeviceInfo, x, y, Width, Height, buffer, foreColor, backColor);
}

/**
 * @brief LCD显示进度条
 */
void GUI_LCD_ShowProgress(uint16_t x, uint16_t y, uint16_t Width, uint16_t Height, uint8_t progress, uint16_t foreColor, uint16_t backColor, uint8_t showPercent)
{
    GUI_BasePainter_ShowProgress(&g_LCD_DeviceInfo, x, y, Width, Height, progress, foreColor, backColor, showPercent);
}

/**
 * @brief 设置显示字体(使用指针)
 * @param deviceInfo 设备信息结构体
 * @param pFont 字体信息结构体
 */
void GUI_LCD_SetShowFontInfoPtr(GUI_FontInfo_T *pFont)
{
    g_LCD_DeviceInfo.showFont = pFont;
}

/**
 * @brief 设置显示字体(使用指针)
 * @param deviceInfo 设备信息结构体
 * @param pFont 字体信息结构体
 */
void GUI_LCD_SetShowFont(GUI_FontType_T pFont)
{
    GUI_FontInfo_T *fontPtr = GUI_FontGetInfo(pFont);
    g_LCD_DeviceInfo.showFont = fontPtr;
}

/**
 * @brief 设置填充模式
 * @param deviceInfo 设备信息结构体
 * @param mode 填充模式
 */
void GUI_LCD_SetFillMode(GUI_PainterFillMode_T mode)
{
    g_LCD_DeviceInfo.fillMode = mode;
}
