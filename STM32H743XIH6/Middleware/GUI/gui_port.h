#ifndef __GUI_PORT_H
#define __GUI_PORT_H

#include <math.h>
#include <string.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdarg.h>

#include "bsp_uart.h"

#ifndef __STATIC_INLINE
#define __STATIC_INLINE static inline
#endif

/* 布尔标志 */
#ifndef TRUE
#define TRUE  1 /* 成功/置位 */
#define FALSE 0 /* 失败/复位 */
#endif

/* 菜单项目上的显示字符串 */
#define GUI_MENU_EXIT_ITEM_TITLE_STRING          "返回上一级.." /* 退出项目标题字符串 */
#define GUI_MENU_DEFALUT_VALUE_ITEM_TITLE_STRING "设置默认值.." /* 默认值项目标题字符串 */

/* 删除功能相关的宏定义 */
#define GUI_MENU_REMOVE_ITEM_SUCCESS             0 /* 删除菜单项成功 */
#define GUI_MENU_REMOVE_ITEM_FAIL                1 /* 删除菜单项失败 */
#define GUI_MENU_REMOVE_GUI_MENU_SUCCESS         0 /* 删除菜单成功 */
#define GUI_MENU_REMOVE_GUI_MENU_FAIL            1 /* 删除菜单失败 */

/* 用户开放的宏定义 */
#define GUI_MENU_CHECK_BIT(x)                    (0x01 << (x))                                             /* 多选菜单对应的位 */
#define GUI_MENU_IS_CHECKED(x, bit)              (((x) & GUI_MENU_CHECK_BIT(bit)) != 0)                    /* 多选菜单某一项是否被选中 */
#define GUI_MENU_LIMIT(x, Min, Max)              ((x) < (Min) ? (Min) : ((x) > (Max) ? (Max) : (x)))       /* 限幅 */
#define GUI_MENU_IS_OVERFLOW(x, Min, Max)        ((x) < (Min) ? (TRUE) : ((x) > (Max) ? (TRUE) : (FALSE))) /* 判断是否越界 */
#define GUI_MENU_ASSERT_TYPE(x, mask, type)      (((x) & (mask)) == (type))                                /* 判断某一位 */
#define GUI_MAX(x, y)                            ((x) > (y) ? (x) : (y))                                   /* 求最大值 */
#define GUI_MIN(x, y)                            ((x) < (y) ? (x) : (y))                                   /* 求最大值 */
#define GUI_GET_ARRAY_COUNT(x)                   (sizeof(x) / sizeof(x[0]))
#define GUI_DEBUG_PRINTF(format, ...)            DEBUG_PRINTF("File %s(%d): " format "\r\n", __FILE__, __LINE__, __VA_ARGS__)
#define GUI_ASSERT_WITH_RETURN(test, ret_val)            \
    if (!(test))                                         \
    {                                                    \
        GUI_DEBUG_PRINTF("Assertion failed: %s", #test); \
        return (ret_val);                                \
    }
#define GUI_ASSERT(test)                                 \
    if (!(test))                                         \
    {                                                    \
        GUI_DEBUG_PRINTF("Assertion failed: %s", #test); \
        return;                                          \
    }

#ifdef __cplusplus
extern "C" {
#endif

void GUI_DrawString(uint16_t x, uint16_t y, const char *string, uint16_t fontSize, uint16_t fontColor, uint16_t BlackColor);
void GUI_DrawPoint(uint16_t x, uint16_t y, uint16_t color);
void GUI_DrawLine(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color);
void GUI_DrawCircle(uint16_t x, uint16_t y, uint16_t radius, uint16_t color);
void GUI_DrawBuffer(uint16_t x, uint16_t y, uint16_t Width, uint16_t Height, uint16_t *buffer);

typedef struct tagGUI_Device_T GUI_Device_T;

void GUI_MenuDrawRectangle(GUI_Device_T *baseUi, uint16_t line, uint16_t color);
void GUI_MenuShowInt(GUI_Device_T *baseUi, uint16_t x, uint16_t y, int32_t number, uint16_t fontColor, uint16_t BlackColor);
void GUI_MenuShowFloat(GUI_Device_T *baseUi, uint16_t x, uint16_t y, float number, uint16_t fontColor, uint16_t BlackColor);
void GUI_MenuShowString(GUI_Device_T *baseUi, uint16_t x, uint16_t y, const char *string, uint16_t fontColor, uint16_t BlackColor);
void GUI_MenuClearShow(GUI_Device_T *baseUi);
void GUI_MenuKeyBasicOperator(GUI_Device_T *baseUi);

void *GUI_MenuMalloc(size_t size);
void GUI_MenuFree(void *block);
uint32_t GUI_MenuGetMallocUsed(void);
uint32_t GUI_MenuGetMallocTotal(void);

void GUI_SaveData(void);
void GUI_ReadData(void);
uint32_t GUI_GetTick(void);
uint32_t GUI_GetDiffMs(uint32_t current);

void GUI_Init(void);
void GUI_Loop(void);

/**
 * @brief 大小端模式的变换
 * @param num 原数
 * @return 交换后的数字
 */
__STATIC_INLINE uint16_t GUI_SwapBytes(uint16_t num)
{
    /* 将高8位右移，低8位左移，然后组合 */
    return (num << 8) | (num >> 8);
}

#ifdef __cplusplus
}
#endif

#endif
