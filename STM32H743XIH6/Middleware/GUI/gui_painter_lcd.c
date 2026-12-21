#include "gui.h"

extern GUI_DeviceInfo_T g_LCD_DeviceInfo;

uint16_t GUI_MenuGetStringLineUp(GUI_Device_T *baseUi, uint16_t line);
uint16_t GUI_MenuGetCharOffset(GUI_Device_T *baseUi);
uint16_t GUI_MenuGetScrollBarWidth(GUI_Device_T *baseUi);

/* ========== 基础绘图函数 ========== */

/**
 * @brief  在 LCD 指定坐标绘制一个点
 * @param  x X 坐标
 * @param  y Y 坐标
 * @param  color 颜色（RGB565）
 * @retval 无
 */
void GUI_LCD_DrawPoint(uint16_t x, uint16_t y, uint16_t color)
{
    GUI_LCD_DrawPointAdapter(&g_LCD_DeviceInfo, x, y, color);
}

/**
 * @brief  在 LCD 上绘制一条直线
 * @param  x1,y1 起点坐标
 * @param  x2,y2 终点坐标
 * @param  color 颜色
 * @retval 无
 */
void GUI_LCD_DrawLine(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color)
{
    GUI_BasePainter_DrawLine(&g_LCD_DeviceInfo, x1, y1, x2, y2, color);
}

/**
 * @brief  在 LCD 上绘制一个空心圆
 * @param  x,y 圆心坐标
 * @param  radius 半径
 * @param  color 颜色
 * @retval 无
 */
void GUI_LCD_DrawCircle(uint16_t x, uint16_t y, uint16_t radius, uint16_t color)
{
    GUI_BasePainter_DrawCircle(&g_LCD_DeviceInfo, x, y, radius, color);
}

/**
 * @brief  在 LCD 指定矩形区域绘制像素缓冲区
 * @param  x,y 起始坐标
 * @param  Width,Height 宽高
 * @param  buffer RGB565 像素数据
 * @retval 无
 */
void GUI_LCD_DrawBuffer(uint16_t x, uint16_t y, uint16_t Width, uint16_t Height, uint16_t *buffer)
{
    GUI_LCD_DrawBufferAdapter(&g_LCD_DeviceInfo, x, y, (uint8_t *)buffer, Width, Height);
}

/* ========== 菜单相关绘图函数 ========== */

/**
 * @brief  在菜单指定行列显示字符串，并绘制下划线背景
 * @param  baseUi 菜单设备
 * @param  x 列偏移
 * @param  line 行号
 * @param  string 待显示字符串
 * @param  fontColor 前景色
 * @param  BlackColor 背景色
 * @retval 无
 */
void GUI_MenuShowString(GUI_Device_T *baseUi, uint16_t x, uint16_t line, const char *string, uint16_t fontColor, uint16_t BlackColor)
{
    GUI_LCD_SetShowFont(GUI_FONT_TYPE_GB2312);
    uint16_t StartX, StartY, Width, Height;
    StartX = baseUi->menuPainter.StartX + x;
    StartY = baseUi->menuPainter.StartY + GUI_MenuGetStringLineUp(baseUi, line) + GUI_MenuGetCharOffset(baseUi);
    Width = String_GetLength(string, baseUi->menuPainter.Width / baseUi->menuPainter.charWidth) * baseUi->menuPainter.charWidth;
    Height = baseUi->menuPainter.charHeight;
    GUI_LCD_FillColor(StartX, StartY + Height - 1, Width, 1, BlackColor);
    GUI_LCD_ShowString(StartX, StartY, string, fontColor, BlackColor);
}

/**
 * @brief  在菜单指定行列显示有符号整数（右对齐 8 位）
 * @param  baseUi 菜单设备
 * @param  x 列偏移
 * @param  line 行号
 * @param  number 数值
 * @param  fontColor 前景色
 * @param  BlackColor 背景色
 * @retval 无
 */
void GUI_MenuShowInt(GUI_Device_T *baseUi, uint16_t x, uint16_t line, int32_t number, uint16_t fontColor, uint16_t BlackColor)
{
    static char temp[9];
    sprintf(temp, "%8d", number);
    GUI_MenuShowString(baseUi, baseUi->menuPainter.StartX + x, line, temp, fontColor, BlackColor);
}

/**
 * @brief  在菜单指定行列显示浮点数（两位小数）
 * @param  baseUi 菜单设备
 * @param  x 列偏移
 * @param  line 行号
 * @param  number 数值
 * @param  fontColor 前景色
 * @param  BlackColor 背景色
 * @retval 无
 */
void GUI_MenuShowFloat(GUI_Device_T *baseUi, uint16_t x, uint16_t line, float number, uint16_t fontColor, uint16_t BlackColor)
{
    static char temp[9];
    sprintf(temp, "%8.2f", number);
    GUI_MenuShowString(baseUi, baseUi->menuPainter.StartX + x, line, temp, fontColor, BlackColor);
}

/**
 * @brief 绘制菜单项的背景矩形 — 关键修改，宽度使用 MENU_AREA_WIDTH
 */
void GUI_LCD_MenuDrawRectangle(GUI_Device_T *baseUi, uint16_t line, uint16_t color)
{
    uint16_t x = baseUi->menuPainter.StartX;
    uint16_t y = baseUi->menuPainter.StartY + GUI_MenuGetStringLineUp(baseUi, line);
    uint16_t Width = MENU_AREA_WIDTH;  // 改用宏，不再用 baseUi->menuPainter.Width
    if (line >= 1) {
        Width -= GUI_MenuGetScrollBarWidth(baseUi);
    }
    uint16_t Height = baseUi->menuPainter.lineInterval;
    GUI_LCD_FillAdapter(&g_LCD_DeviceInfo, x, y, Width, Height, color);
}

/**
 * @brief 清除菜单显示区域 — 关键修改，尺寸使用宏
 */
void GUI_LCD_MenuClearShow(GUI_Device_T *baseUi)
{
    GUI_LCD_FillAdapter(&g_LCD_DeviceInfo, 
                        baseUi->menuPainter.StartX, 
                        baseUi->menuPainter.StartY,
                        MENU_AREA_WIDTH, 
                        GUI_SCREEN_HEIGHT, 
                        GUI_BLACK);
}

/* ========== 扩展绘图函数 ========== */

/**
 * @brief  在 LCD 上绘制指定线宽的粗线
 * @param  x0,y0 起点
 * @param  x1,y1 终点
 * @param  thickness 线宽
 * @param  color 颜色
 * @retval 无
 */
void GUI_LCD_DrawThickLine(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint8_t thickness, uint16_t color)
{
    GUI_BasePainter_DrawThickLine(&g_LCD_DeviceInfo, x0, y0, x1, y1, thickness, color);
}

/**
 * @brief  用纯色填充 LCD 指定矩形区域
 * @param  x,y 起始坐标
 * @param  Width,Height 宽高
 * @param  color 颜色
 * @retval 无
 */
void GUI_LCD_FillColor(uint16_t x, uint16_t y, uint16_t Width, uint16_t Height, uint16_t color)
{
    GUI_BasePainter_Fill(&g_LCD_DeviceInfo, x, y, Width, Height, color);
}

/**
 * @brief  在 LCD 上绘制实心圆
 * @param  x,y 圆心
 * @param  radius 半径
 * @param  color 颜色
 * @retval 无
 */
void GUI_LCD_DrawFilledCircle(uint16_t x, uint16_t y, uint8_t radius, uint16_t color)
{
    GUI_BasePainter_DrawCircle(&g_LCD_DeviceInfo, x, y, radius, color);
}

/**
 * @brief  在 LCD 上绘制椭圆
 * @param  x,y 中心
 * @param  a,b 长短半轴
 * @param  color 颜色
 * @retval 无
 */
void GUI_LCD_DrawEllipse(uint16_t x, uint16_t y, uint8_t a, uint8_t b, uint16_t color)
{
    GUI_BasePainter_DrawEllipse(&g_LCD_DeviceInfo, x, y, a, b, color);
}

/**
 * @brief  在 LCD 上绘制三角形
 * @param  x0,y0,x1,y1,x2,y2 三个顶点
 * @param  color 颜色
 * @retval 无
 */
void GUI_LCD_DrawTriangle(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color)
{
    GUI_BasePainter_DrawTriangle(&g_LCD_DeviceInfo, x0, y0, x1, y1, x2, y2, color);
}

/* ========== 兼容性函数 ========== */

/**
 * @brief  清除菜单显示区域（兼容性封装）
 * @param  baseUi 菜单设备
 * @retval 无
 */
void GUI_MenuClearShow(GUI_Device_T *baseUi)
{
    GUI_LCD_MenuClearShow(baseUi);
}

/**
 * @brief  绘制菜单项背景矩形（兼容性封装）
 * @param  baseUi 菜单设备
 * @param  line 行号
 * @param  color 颜色
 * @retval 无
 */
void GUI_MenuDrawRectangle(GUI_Device_T *baseUi, uint16_t line, uint16_t color)
{
    GUI_LCD_MenuDrawRectangle(baseUi, line, color);
}

/**
 * @brief  以指定坐标和尺寸绘制矩形填充
 * @param  baseUi 菜单设备
 * @param  x,y 起始坐标
 * @param  Width,Height 宽高
 * @param  color 颜色
 * @retval 无
 */
void GUI_MenuDrawRectangleEx(GUI_Device_T *baseUi, uint16_t x, uint16_t y, uint16_t Width, uint16_t Height, uint16_t color)
{
    if (baseUi == NULL) return;
    GUI_LCD_FillAdapter(&g_LCD_DeviceInfo, x, y, Width, Height, color);
}

/**
 * @brief  绘制一个点（兼容性封装）
 * @param  x,y 坐标
 * @param  color 颜色
 * @retval 无
 */
void GUI_DrawPoint(uint16_t x, uint16_t y, uint16_t color)
{
    GUI_LCD_DrawPoint(x, y, color);
}

/**
 * @brief  绘制直线（兼容性封装）
 * @param  x1,y1,x2,y2 起止坐标
 * @param  color 颜色
 * @retval 无
 */
void GUI_DrawLine(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color)
{
    GUI_LCD_DrawLine(x1, y1, x2, y2, color);
}

/**
 * @brief  绘制空心圆（兼容性封装）
 * @param  x,y 圆心
 * @param  radius 半径
 * @param  color 颜色
 * @retval 无
 */
void GUI_DrawCircle(uint16_t x, uint16_t y, uint16_t radius, uint16_t color)
{
    GUI_LCD_DrawCircle(x, y, radius, color);
}

/**
 * @brief  绘制像素缓冲区（兼容性封装）
 * @param  x,y 起始坐标
 * @param  Width,Height 宽高
 * @param  buffer 像素数据
 * @retval 无
 */
void GUI_DrawBuffer(uint16_t x, uint16_t y, uint16_t Width, uint16_t Height, uint16_t *buffer)
{
    GUI_LCD_DrawBuffer(x, y, Width, Height, buffer);
}

/* ========== 字体显示函数 ========== */

/**
 * @brief  在 LCD 指定位置显示字符串
 * @param  x,y 起始坐标
 * @param  str 字符串
 * @param  foreColor 前景色
 * @param  backColor 背景色
 * @retval 无
 */
void GUI_LCD_ShowString(uint16_t x, uint16_t y, const char *str, uint16_t foreColor, uint16_t backColor)
{
    GUI_BasePainter_ShowString(&g_LCD_DeviceInfo, x, y, str, foreColor, backColor);
}

/**
 * @brief  在指定矩形块内显示字符串
 * @param  x,y 起始坐标
 * @param  Width,Height 块尺寸
 * @param  str 字符串
 * @param  foreColor 前景色
 * @param  backColor 背景色
 * @retval 无
 */
void GUI_LCD_ShowStringBlock(uint16_t x, uint16_t y, uint16_t Width, uint16_t Height, const char *str, uint16_t foreColor, uint16_t backColor)
{
    GUI_BasePainter_ShowStringBlock(&g_LCD_DeviceInfo, x, y, Width, Height, str, foreColor, backColor);
}

/**
 * @brief  在 LCD 显示整数
 * @param  x,y 起始坐标
 * @param  number 数值
 * @param  length 显示位数
 * @param  foreColor,backColor 前背景色
 * @param  showSign 是否显示符号位
 * @retval 无
 */
void GUI_LCD_ShowNumber(uint16_t x, uint16_t y, int32_t number, uint8_t length, uint16_t foreColor, uint16_t backColor, uint8_t showSign)
{
    GUI_BasePainter_ShowNumber(&g_LCD_DeviceInfo, x, y, number, length, foreColor, backColor, showSign);
}

/**
 * @brief  在 LCD 显示十六进制数
 * @param  x,y 起始坐标
 * @param  number 数值
 * @param  length 显示位数
 * @param  foreColor,backColor 前背景色
 * @retval 无
 */
void GUI_LCD_ShowHexNumber(uint16_t x, uint16_t y, uint32_t number, uint8_t length, uint16_t foreColor, uint16_t backColor)
{
    GUI_BasePainter_ShowHexNumber(&g_LCD_DeviceInfo, x, y, number, length, foreColor, backColor);
}

/**
 * @brief  在 LCD 显示二进制数
 * @param  x,y 起始坐标
 * @param  number 数值
 * @param  length 显示位数
 * @param  foreColor,backColor 前背景色
 * @retval 无
 */
void GUI_LCD_ShowBinNumber(uint16_t x, uint16_t y, uint32_t number, uint8_t length, uint16_t foreColor, uint16_t backColor)
{
    GUI_BasePainter_ShowBinNumber(&g_LCD_DeviceInfo, x, y, number, length, foreColor, backColor);
}

/**
 * @brief  在 LCD 显示浮点数
 * @param  x,y 起始坐标
 * @param  number 数值
 * @param  intLength 整数位数
 * @param  fraLength 小数位数
 * @param  foreColor,backColor 前背景色
 * @param  showSign 是否显示符号位
 * @retval 无
 */
void GUI_LCD_ShowFloatNumber(uint16_t x, uint16_t y, double number, uint8_t intLength, uint8_t fraLength, uint16_t foreColor, uint16_t backColor, uint8_t showSign)
{
    GUI_BasePainter_ShowFloatNumber(&g_LCD_DeviceInfo, x, y, number, intLength, fraLength, foreColor, backColor, showSign);
}

/**
 * @brief  格式化字符串并显示到 LCD
 * @param  x,y 起始坐标
 * @param  foreColor,backColor 前背景色
 * @param  format 格式串
 * @param  ... 可变参数
 * @retval 无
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
 * @brief  格式化字符串并显示到指定矩形块
 * @param  x,y 起始坐标
 * @param  Width,Height 块尺寸
 * @param  foreColor,backColor 前背景色
 * @param  format 格式串
 * @param  ... 可变参数
 * @retval 无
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
 * @brief  显示进度条
 * @param  x,y 起始坐标
 * @param  Width,Height 尺寸
 * @param  progress 进度百分比（0~100）
 * @param  foreColor,backColor 前背景色
 * @param  showPercent 是否显示百分比文字
 * @retval 无
 */
void GUI_LCD_ShowProgress(uint16_t x, uint16_t y, uint16_t Width, uint16_t Height, uint8_t progress, uint16_t foreColor, uint16_t backColor, uint8_t showPercent)
{
    GUI_BasePainter_ShowProgress(&g_LCD_DeviceInfo, x, y, Width, Height, progress, foreColor, backColor, showPercent);
}

/**
 * @brief  设置 LCD 当前显示字体（传入字体信息指针）
 * @param  pFont 字体信息指针
 * @retval 无
 */
void GUI_LCD_SetShowFontInfoPtr(GUI_FontInfo_T *pFont)
{
    g_LCD_DeviceInfo.showFont = pFont;
}

/**
 * @brief  按字体类型设置 LCD 当前显示字体
 * @param  pFont 字体类型枚举
 * @retval 无
 */
void GUI_LCD_SetShowFont(GUI_FontType_T pFont)
{
    GUI_FontInfo_T *fontPtr = GUI_FontGetInfo(pFont);
    g_LCD_DeviceInfo.showFont = fontPtr;
}

/**
 * @brief  设置 LCD 填充模式
 * @param  mode 填充模式枚举
 * @retval 无
 */
void GUI_LCD_SetFillMode(GUI_PainterFillMode_T mode)
{
    g_LCD_DeviceInfo.fillMode = mode;
}