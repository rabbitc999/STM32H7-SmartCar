#include "gui_user_lua.h"
#include "bsp_system.h"
#include "gui.h"

#define LUA_LIMIT(x, min, max) ((x) > (max) ? (max) : ((x) < (min) ? (min) : (x)))

extern uint8_t g_RunFileFlag;

/**
 * @brief 在Lua中设置字体大小
 * @param L Lua状态机指针
 * @return 返回值数量
 */
int Lua_LCD_SetFontSize(lua_State *L)
{
    if (!g_RunFileFlag) { return 0; }
    int32_t size = luaL_checkinteger(L, 1);
    GUI_LCD_SetShowFont(size);
    return 0;
}

/**
 * @brief 在Lua中设置填充方式
 * @param L Lua状态机指针
 * @return 返回值数量
 */
int Lua_LCD_SetFillMode(lua_State *L)
{
    if (!g_RunFileFlag) { return 0; }
    int32_t fill = luaL_checkinteger(L, 1);
    GUI_LCD_SetFillMode(fill);
    return 0;
}

/* 绘制点 */
int Lua_LCD_DrawPoint(lua_State *L)
{
    if (!g_RunFileFlag) { return 0; }
    int32_t x = luaL_checkinteger(L, 1);
    int32_t y = luaL_checkinteger(L, 2);
    int32_t color = luaL_checkinteger(L, 3);

    /* 防止越界不绘制 */
    if (y >= LUA_LCD_AREA_HEIGHT)
    {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "Range Over!!!");
        return 2;
    }

    /* 绘制一个点，注意坐标转换 */
    GUI_LCD_DrawPoint(x, y + LUA_LCD_AREA_START_Y, color);
    lua_pushboolean(L, 1);
    return 1;
}

/* 显示字符串 */
int Lua_LCD_ShowString(lua_State *L)
{
    if (!g_RunFileFlag) { return 0; }
    int32_t x = luaL_checkinteger(L, 1);
    int32_t y = luaL_checkinteger(L, 2);
    const char *str = luaL_checkstring(L, 3);
    int32_t font_color = luaL_checkinteger(L, 4);
    int32_t bg_color = luaL_checkinteger(L, 5);

    /* 防止越界不绘制 */
    if (y >= LUA_LCD_AREA_HEIGHT)
    {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "Range Over!!!");
        return 2;
    }

    /* 显示字符串 */
    GUI_LCD_ShowString(x, y + LUA_LCD_AREA_START_Y, str, font_color, bg_color);
    lua_pushboolean(L, 1);
    return 1;
}

/* 显示数字 */
int Lua_LCD_ShowNumber(lua_State *L)
{
    if (!g_RunFileFlag) { return 0; }
    int32_t x = luaL_checkinteger(L, 1);
    int32_t y = luaL_checkinteger(L, 2);
    int32_t num = luaL_checkinteger(L, 3);
    int32_t len = luaL_checkinteger(L, 4);
    int32_t font_color = luaL_checkinteger(L, 5);
    int32_t bg_color = luaL_checkinteger(L, 6);

    /* 防止越界不绘制 */
    if (y >= LUA_LCD_AREA_HEIGHT)
    {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "Range Over!!!");
        return 2;
    }

    /* 显示数字 */
    GUI_LCD_ShowNumber(x, y + LUA_LCD_AREA_START_Y, num, len, font_color, bg_color, TRUE);
    lua_pushboolean(L, 1);
    return 1;
}

/* 显示浮点数 */
int Lua_LCD_ShowFloatNumber(lua_State *L)
{
    if (!g_RunFileFlag) { return 0; }
    int32_t x = luaL_checkinteger(L, 1);
    int32_t y = luaL_checkinteger(L, 2);
    double num = luaL_checknumber(L, 3);
    int32_t int_len = luaL_checkinteger(L, 4);
    int32_t frac_len = luaL_checkinteger(L, 5);
    int32_t font_color = luaL_checkinteger(L, 6);
    int32_t bg_color = luaL_checkinteger(L, 7);

    /* 防止越界不绘制 */
    if (y >= LUA_LCD_AREA_HEIGHT)
    {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "Range Over!!!");
        return 2;
    }

    GUI_LCD_ShowFloatNumber(x, y + LUA_LCD_AREA_START_Y, num, int_len, frac_len, font_color, bg_color, TRUE);
    lua_pushboolean(L, 1);
    return 1;
}

/* 区域填充 */
int Lua_LCD_Fill(lua_State *L)
{
    if (!g_RunFileFlag) { return 0; }
    int32_t start_x = luaL_checkinteger(L, 1);
    int32_t start_y = luaL_checkinteger(L, 2);
    int32_t end_x = luaL_checkinteger(L, 3);
    int32_t end_y = luaL_checkinteger(L, 4);
    int32_t color = luaL_checkinteger(L, 5);

    /* 防止越界不绘制 */
    start_y = LUA_LIMIT(start_y, 0, LUA_LCD_AREA_HEIGHT);
    end_y = LUA_LIMIT(end_y, 0, LUA_LCD_AREA_HEIGHT);

    LCD_Fill(start_x, start_y + LUA_LCD_AREA_START_Y, end_x, end_y + LUA_LCD_AREA_START_Y, color);
    lua_pushboolean(L, 1);
    return 1;
}

/* 清屏 */
int Lua_LCD_Clear(lua_State *L)
{
    if (!g_RunFileFlag) { return 0; }
    int32_t color = luaL_checkinteger(L, 1);
    LCD_Fill(0, LUA_LCD_AREA_START_Y, g_LCD.Width, LUA_LCD_AREA_END_Y, color);
    lua_pushboolean(L, 1);
    return 1;
}

/* 绘制直线 */
int Lua_LCD_DrawLine(lua_State *L)
{
    if (!g_RunFileFlag) { return 0; }
    int32_t x0 = luaL_checkinteger(L, 1);
    int32_t y0 = luaL_checkinteger(L, 2);
    int32_t x1 = luaL_checkinteger(L, 3);
    int32_t y1 = luaL_checkinteger(L, 4);
    int32_t color = luaL_checkinteger(L, 5);

    /* 防止越界不绘制（这里简化了判断） */
    if (y0 >= LUA_LCD_AREA_HEIGHT || y1 >= LUA_LCD_AREA_HEIGHT)
    {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "Range Over!!!");
        return 2;
    }

    GUI_LCD_DrawLine(x0, y0 + LUA_LCD_AREA_START_Y, x1, y1 + LUA_LCD_AREA_START_Y, color);
    lua_pushboolean(L, 1);
    return 1;
}

/* 绘制圆形 */
int Lua_LCD_DrawCircle(lua_State *L)
{
    if (!g_RunFileFlag) { return 0; }
    int32_t x = luaL_checkinteger(L, 1);
    int32_t y = luaL_checkinteger(L, 2);
    int32_t radius = luaL_checkinteger(L, 3);
    int32_t color = luaL_checkinteger(L, 4);

    /* 防止越界不绘制 */
    y = LUA_LIMIT(y, 0, LUA_LCD_AREA_HEIGHT);
    if (y + radius >= LUA_LCD_AREA_HEIGHT)
    {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "Range Over!!!");
        return 2;
    }

    GUI_LCD_DrawCircle(x, y, radius, color);
    lua_pushboolean(L, 1);
    return 1;
}

/* 绘制椭圆形 */
int Lua_LCD_DrawEllipse(lua_State *L)
{
    if (!g_RunFileFlag) { return 0; }
    int32_t x = luaL_checkinteger(L, 1);
    int32_t y = luaL_checkinteger(L, 2);
    int32_t a = luaL_checkinteger(L, 3);
    int32_t b = luaL_checkinteger(L, 4);
    int32_t color = luaL_checkinteger(L, 5);

    /* 防止越界不绘制 */
    y = LUA_LIMIT(y, 0, LUA_LCD_AREA_HEIGHT);
    if (y + b >= LUA_LCD_AREA_HEIGHT)
    {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "Range Over!!!");
        return 2;
    }

    GUI_LCD_DrawEllipse(x, y, a, b, color);
    lua_pushboolean(L, 1);
    return 1;
}

/**
 * @brief GUI 模块函数映射表
 */
static const luaL_Reg gui_functions[] = {
    {"SetFontSize", Lua_LCD_SetFontSize},
    {"SetFillMode", Lua_LCD_SetFillMode},
    {"DrawPoint", Lua_LCD_DrawPoint},
    {"ShowString", Lua_LCD_ShowString},
    {"ShowNumber", Lua_LCD_ShowNumber},
    {"ShowFloatNumber", Lua_LCD_ShowFloatNumber},
    {"Fill", Lua_LCD_Fill},
    {"Clear", Lua_LCD_Clear},
    {"DrawLine", Lua_LCD_DrawLine},
    {"DrawCircle", Lua_LCD_DrawCircle},
    {"DrawEllipse", Lua_LCD_DrawEllipse},
    {NULL, NULL}  /* 哨兵，表示结束 */
};

/**
 * @brief 创建 GUI 模块
 * @param L Lua状态机指针
 * @return 返回 gui 表
 */
int luaopen_gui(lua_State *L)
{
    /* 创建一个新的表 */
    lua_newtable(L);
    
    /* 使用 luaL_setfuncs 注册所有函数 */
    luaL_setfuncs(L, gui_functions, 0);
    
    /* 字体大小常量 */
    lua_pushinteger(L, GUI_FONT_TYPE_GB2312_16);
    lua_setfield(L, -2, "FONT_SIZE_16");
    
    lua_pushinteger(L, GUI_FONT_TYPE_ASCII_16);
    lua_setfield(L, -2, "FONT_SIZE_16_EN");
    
    /* 背景模式常量 */
    lua_pushinteger(L, GUI_PAINTER_FILL_COLOR);
    lua_setfield(L, -2, "FILL_COVER");
    
    lua_pushinteger(L, GUI_PAINTER_FILL_NONE);
    lua_setfield(L, -2, "FILL_TRANSPARENT");
    
    /* 颜色常量 */
    lua_pushinteger(L, GUI_WHITE);
    lua_setfield(L, -2, "COLOR_WHITE");
    
    lua_pushinteger(L, GUI_BLACK);
    lua_setfield(L, -2, "COLOR_BLACK");
    
    lua_pushinteger(L, GUI_BLUE);
    lua_setfield(L, -2, "COLOR_BLUE");
    
    lua_pushinteger(L, GUI_RED);
    lua_setfield(L, -2, "COLOR_RED");
    
    lua_pushinteger(L, GUI_GREEN);
    lua_setfield(L, -2, "COLOR_GREEN");
    
    lua_pushinteger(L, GUI_CYAN);
    lua_setfield(L, -2, "COLOR_CYAN");
    
    lua_pushinteger(L, GUI_YELLOW);
    lua_setfield(L, -2, "COLOR_YELLOW");
    
    lua_pushinteger(L, GUI_GRAY);
    lua_setfield(L, -2, "COLOR_GRAY");
    
    /* LCD尺寸常量 */
    lua_pushinteger(L, 360);
    lua_setfield(L, -2, "WIDTH");
    
    lua_pushinteger(L, LUA_LCD_AREA_HEIGHT);
    lua_setfield(L, -2, "HEIGHT");
    
    /* 添加版本信息 */
    lua_pushstring(L, "1.0.0");
    lua_setfield(L, -2, "VERSION");
    
    /* 返回 gui 表 */
    return 1;
}

/**
 * @brief 向Lua状态机注册GUI模块
 * @param L Lua状态机指针
 */
void Lua_AddGuiLib(lua_State *L)
{
    /* 注册 GUI 模块 */
    luaL_requiref(L, "GUI", luaopen_gui, 1);
    lua_pop(L, 1);  /* 弹出模块 */
}
