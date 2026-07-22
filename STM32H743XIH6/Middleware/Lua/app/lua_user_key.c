#include "gui_user_lua.h"
#include "lua_user_lib.h"

/* 获取按键信息 */
int Lua_GetKey(lua_State *L)
{
    int32_t key = luaL_checkinteger(L, 1);
    int32_t mode = luaL_checkinteger(L, 2);

    /* 检查特定按键 */
    if (Key_HasEvent(key, mode))
    {
        Key_ClearEvent(key, mode);
        lua_pushboolean(L, 1);  /* 按键按下 */
        return 1;
    }
    lua_pushboolean(L, 0);  /* 按键未按 */
    return 1;
}

/* 检测按键单击事件 */
int Lua_KeyIsClicked(lua_State *L)
{
    int32_t key = luaL_checkinteger(L, 1);
    uint8_t result = Key_IsClicked(key);
    lua_pushboolean(L, result);
    return 1;
}

/* 检测按键双击事件 */
int Lua_KeyIsDoubleClicked(lua_State *L)
{
    int32_t key = luaL_checkinteger(L, 1);
    uint8_t result = Key_IsDoubleClicked(key);
    lua_pushboolean(L, result);
    return 1;
}

/* 检测按键长按事件 */
int Lua_KeyIsLongClicked(lua_State *L)
{
    int32_t key = luaL_checkinteger(L, 1);
    uint8_t result = Key_IsLongPressed(key);
    lua_pushboolean(L, result);
    return 1;
}

/* 检测按键连击事件 */
int Lua_KeyIsRepeated(lua_State *L)
{
    int32_t key = luaL_checkinteger(L, 1);
    uint8_t result = Key_IsRepeated(key);
    lua_pushboolean(L, result);
    return 1;
}

/* 检测按键特定事件 */
int Lua_KeyHasEvent(lua_State *L)
{
    int32_t key = luaL_checkinteger(L, 1);
    int32_t event = luaL_checkinteger(L, 2);
    uint8_t result = Key_HasEvent(key, event);
    lua_pushboolean(L, result);
    return 1;
}

/* 检测按键是否具有事件 */
int Lua_KeyIsAction(lua_State *L)
{
    int32_t key = luaL_checkinteger(L, 1);
    uint8_t result = Key_IsAction(key);
    lua_pushboolean(L, result);
    return 1;
}

/* 清除按键特定事件 */
int Lua_KeyClearEvent(lua_State *L)
{
    int32_t key = luaL_checkinteger(L, 1);
    int32_t event = luaL_checkinteger(L, 2);
    Key_ClearEvent(key, event);
    lua_pushboolean(L, 1);
    return 1;
}

/* 重置按键状态机状态 */
int Lua_KeyResetState(lua_State *L)
{
    int32_t key = luaL_checkinteger(L, 1);
    Key_ResetState(key);
    lua_pushboolean(L, 1);
    return 1;
}

/* 设置按键特定事件 */
int Lua_KeySetEvent(lua_State *L)
{
    int32_t key = luaL_checkinteger(L, 1);
    int32_t event = luaL_checkinteger(L, 2);
    Key_SetEvent(key, event);
    lua_pushboolean(L, 1);
    return 1;
}

/**
 * @brief KEY 模块函数映射表
 */
static const luaL_Reg key_functions[] = {
    {"Get", Lua_GetKey},
    {"IsClicked", Lua_KeyIsClicked},
    {"IsDoubleClicked", Lua_KeyIsDoubleClicked},
    {"IsLongPressed", Lua_KeyIsLongClicked},
    {"IsRepeated", Lua_KeyIsRepeated},
    {"HasEvent", Lua_KeyHasEvent},
    {"IsAction", Lua_KeyIsAction},
    {"ClearEvent", Lua_KeyClearEvent},
    {"ResetState", Lua_KeyResetState},
    {"SetEvent", Lua_KeySetEvent},
    {NULL, NULL}  /* 哨兵，表示结束 */
};

/**
 * @brief 创建 KEY 模块
 * @param L Lua状态机指针
 * @return 返回 key 表
 */
int luaopen_key(lua_State *L)
{
    /* 创建一个新的表 */
    lua_newtable(L);
    
    /* 使用 luaL_setfuncs 注册所有函数 */
    luaL_setfuncs(L, key_functions, 0);
    
    /* 按键常量 */
    lua_pushinteger(L, KEY_ENTER);
    lua_setfield(L, -2, "ENTER");
    
    lua_pushinteger(L, KEY_UP);
    lua_setfield(L, -2, "UP");
    
    lua_pushinteger(L, KEY_DOWN);
    lua_setfield(L, -2, "DOWN");
    
    lua_pushinteger(L, KEY_MODE);
    lua_setfield(L, -2, "MODE");
    
    /* 按键事件常量 */
    lua_pushinteger(L, KEY_EVENT_CLICK);
    lua_setfield(L, -2, "CLICK");
    
    lua_pushinteger(L, KEY_EVENT_LONG_PRESS);
    lua_setfield(L, -2, "LONG_PRESS");
    
    lua_pushinteger(L, KEY_EVENT_DOUBLE_CLICK);
    lua_setfield(L, -2, "DOUBLE_CLICK");
    
    lua_pushinteger(L, KEY_EVENT_NONE);
    lua_setfield(L, -2, "NONE");
    
    lua_pushinteger(L, KEY_EVENT_REPEAT);
    lua_setfield(L, -2, "REPEAT");
    
    /* 添加版本信息 */
    lua_pushstring(L, "1.0.0");
    lua_setfield(L, -2, "VERSION");
    
    /* 返回 key 表 */
    return 1;
}

/**
 * @brief 向Lua状态机注册KEY模块
 * @param L Lua状态机指针
 */
void Lua_AddKeyLib(lua_State *L)
{
    /* 注册 KEY 模块 */
    luaL_requiref(L, "Key", luaopen_key, 1);
    lua_pop(L, 1);  /* 弹出模块 */
}
