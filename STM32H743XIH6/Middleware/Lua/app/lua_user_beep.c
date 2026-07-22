#include "gui_user_lua.h"
#include "lua_user_lib.h"

/**
 * @brief 开启蜂鸣器 (立即停止)
 * @param L Lua状态机指针
 */
int Lua_BeepOn(lua_State *L)
{
    int32_t on_time = luaL_checkinteger(L, 1);
    int32_t off_time = luaL_checkinteger(L, 2);
    int32_t cycle = luaL_checkinteger(L, 3);

    Beep_Play(on_time, off_time, cycle);
    lua_pushboolean(L, 1);
    return 1;
}

/**
 * @brief 关闭蜂鸣器 (立即停止)
 * @param L Lua状态机指针
 */
int Lua_BeepOff(lua_State *L)
{
    Beep_Stop();
    lua_pushboolean(L, 1);
    return 1;
}

/**
 * @brief 蜂鸣器响一声 (持续500ms)
 * @param L Lua状态机指针
 */
int Lua_BeepOnce(lua_State *L)
{
    Beep_Play(500, 10, 1);
    lua_pushboolean(L, 1);
    return 1;
}

/**
 * @brief BEEP 模块函数映射表
 */
static const luaL_Reg beep_functions[] = {
    {"On", Lua_BeepOn},
    {"Once", Lua_BeepOnce},
    {"Off", Lua_BeepOff},
    {NULL, NULL}  /* 哨兵，表示结束 */
};

/**
 * @brief 创建 BEEP 模块
 * @param L Lua状态机指针
 * @return 返回 beep 表
 */
int luaopen_beep(lua_State *L)
{
    /* 创建一个新的表 */
    lua_newtable(L);
    
    /* 使用 luaL_setfuncs 注册所有函数 */
    luaL_setfuncs(L, beep_functions, 0);
    
    /* 添加版本信息 */
    lua_pushstring(L, "1.0.0");
    lua_setfield(L, -2, "VERSION");
    
    /* 返回 beep 表 */
    return 1;
}

/**
 * @brief 向Lua状态机注册BEEP模块
 * @param L Lua状态机指针
 */
void Lua_AddBeepLib(lua_State *L)
{
    /* 注册 BEEP 模块 */
    luaL_requiref(L, "Beep", luaopen_beep, 1);
    lua_pop(L, 1);  /* 弹出模块 */
}
