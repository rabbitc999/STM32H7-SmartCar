#include "gui_user_lua.h"
#include "bsp_system.h"
#include "lua_user_lib.h"
#include "cmd.h"
extern uint8_t g_RunFileFlag;

/* 获取串口数据(字符串) */
int Lua_UartReadStringData(lua_State *L)
{
    if (!g_RunFileFlag) { return 0; }
    uint8_t comx = luaL_checknumber(L, 1);
    
    if (comx < COM_COUNT)
    {
        lua_pushnil(L); /* 缓冲区无效，返回nil */
        return 1;
    }
    
    char *data = g_CMD.receiveData[comx];
    lua_pushstring(L, data);
    return 1;
}

/* 发送串口数据(字符串) */
int Lua_UartSendStringData(lua_State *L)
{
    if (!g_RunFileFlag) { return 0; }
    uint8_t comx = luaL_checknumber(L, 1);
    
    if (comx < COM_COUNT)
    {
        lua_pushnil(L); /* 缓冲区无效，返回nil */
        return 1;
    }
    
    const char *data = luaL_checkstring(L, 2);
    UART_SendString(comx, (char *)data);
    lua_pushboolean(L, 1);
    return 1;
}

/* 获取串口数据(HEX) */
int Lua_UartReadHexData(lua_State *L)
{
    if (!g_RunFileFlag) { return 0; }
    uint8_t comx = luaL_checknumber(L, 1);
    
    if (comx < COM_COUNT)
    {
        lua_pushnil(L); /* 缓冲区无效，返回nil */
        return 1;
    }
    
    char *data = g_CMD.receiveData[comx];
    size_t len = strlen(data);
    lua_newtable(L);
    for (size_t i = 0; i < len; i += 2)
    {
        char byte_str[3] = { 0 };
        byte_str[0] = data[i];
        if (i + 1 < len)
            byte_str[1] = data[i + 1];
        uint8_t byte_value = (uint8_t)strtol(byte_str, NULL, 16);
        lua_pushinteger(L, byte_value);
        lua_rawseti(L, -2, (i / 2) + 1);
    }
    return 1;
}

/* 发送串口数据(HEX) */
int Lua_UartSendHexData(lua_State *L)
{
    if (!g_RunFileFlag) { return 0; }
    uint8_t comx = luaL_checknumber(L, 1);
    
    if (comx < COM_COUNT)
    {
        lua_pushnil(L); /* 缓冲区无效，返回nil */
        return 1;
    }
    
    size_t dataLength;
    const char *data_str = luaL_checklstring(L, 2, &dataLength);
    uint8_t hex_data[dataLength / 2];
    for (size_t i = 0; i < dataLength; i += 2)
    {
        char byte_str[3] = { 0 };
        byte_str[0] = data_str[i];
        if (i + 1 < dataLength)
            byte_str[1] = data_str[i + 1];
        hex_data[i / 2] = (uint8_t)strtol(byte_str, NULL, 16);
    }
    UART_SendArray(comx, hex_data, dataLength / 2);
    lua_pushboolean(L, 1);
    return 1;
}

/* 清空串口数据 */
int Lua_UartClearData(lua_State *L)
{
    if (!g_RunFileFlag) { return 0; }
    uint8_t comx = luaL_checknumber(L, 1);
    
    if (comx < COM_COUNT)
    {
        lua_pushnil(L); /* 缓冲区无效，返回nil */
        return 1;
    }
    
    Memory_Set(g_CMD.receiveData[comx], 0, CMD_RECEIVE_DATA_BUFFER_SIZE);
    lua_pushboolean(L, 1);
    return 1;
}

/**
 * @brief UART 模块函数映射表
 */
static const luaL_Reg uart_functions[] = {
    {"GetString", Lua_UartReadStringData},
    {"SendString", Lua_UartSendStringData},
    {"GetHex", Lua_UartReadHexData},
    {"SendHex", Lua_UartSendHexData},
    {"Clear", Lua_UartClearData},
    {NULL, NULL}  /* 哨兵，表示结束 */
};

/**
 * @brief 创建 UART 模块
 * @param L Lua状态机指针
 * @return 返回 uart 表
 */
int luaopen_uart(lua_State *L)
{
    /* 创建一个新的表 */
    lua_newtable(L);
    
    /* 使用 luaL_setfuncs 注册所有函数 */
    luaL_setfuncs(L, uart_functions, 0);
    
    /* 串口常量 */
    lua_pushinteger(L, COM1);
    lua_setfield(L, -2, "COM1");
    
    lua_pushinteger(L, COM2);
    lua_setfield(L, -2, "COM2");
    
    lua_pushinteger(L, COM3);
    lua_setfield(L, -2, "COM3");
    
    lua_pushinteger(L, COM4);
    lua_setfield(L, -2, "COM4");
    
    /* 添加版本信息 */
    lua_pushstring(L, "1.0.0");
    lua_setfield(L, -2, "VERSION");
    
    /* 返回 uart 表 */
    return 1;
}

/**
 * @brief 向Lua状态机注册UART模块
 * @param L Lua状态机指针
 */
void Lua_AddUartLib(lua_State *L)
{
    /* 注册 UART 模块 */
    luaL_requiref(L, "UART", luaopen_uart, 1);
    lua_pop(L, 1);  /* 弹出模块 */
}
