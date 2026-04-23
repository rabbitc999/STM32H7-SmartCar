#include "lua_user_program_info.h"
#include <string.h>

/**
 * @brief 获取程序集信息值
 * @param L Lua状态机指针
 */
int Lua_ProgramInfoGet(lua_State *L)
{
    const char *key = luaL_checkstring(L, 1);
    
    if (key == NULL)
    {
        lua_pushnil(L);
        return 1;
    }
    
    const char *value = ProgramInfo_GetInfo(key);
    
    if (strcmp(value, "NULL") == 0)
    {
        lua_pushnil(L);
    }
    else
    {
        lua_pushstring(L, value);
    }
    
    return 1;
}

/**
 * @brief 设置程序集信息值
 * @param L Lua状态机指针
 */
int Lua_ProgramInfoSet(lua_State *L)
{
    const char *key = luaL_checkstring(L, 1);
    const char *value = luaL_checkstring(L, 2);
    
    if (key == NULL || value == NULL)
    {
        lua_pushboolean(L, 0);
        return 1;
    }
    
    uint8_t success = ProgramInfo_SetInfo(key, value);
    lua_pushboolean(L, success ? 1 : 0);
    
    return 1;
}

/**
 * @brief 删除程序集信息项
 * @param L Lua状态机指针
 */
int Lua_ProgramInfoRemove(lua_State *L)
{
    const char *key = luaL_checkstring(L, 1);
    
    if (key == NULL)
    {
        lua_pushboolean(L, 0);
        return 1;
    }
    
    uint8_t success = ProgramInfo_RemoveInfo(key);
    lua_pushboolean(L, success ? 1 : 0);
    
    return 1;
}

/**
 * @brief 获取程序集信息值（带默认值）
 * @param L Lua状态机指针
 */
int Lua_ProgramInfoGetWithDefault(lua_State *L)
{
    const char *key = luaL_checkstring(L, 1);
    const char *defaultValue = luaL_checkstring(L, 2);
    
    if (key == NULL)
    {
        lua_pushstring(L, defaultValue);
        return 1;
    }
    
    const char *value = ProgramInfo_GetInfoWithDefault(key, defaultValue);
    lua_pushstring(L, value);
    
    return 1;
}

/**
 * @brief 检查程序集信息键是否存在
 * @param L Lua状态机指针
 */
int Lua_ProgramInfoHasKey(lua_State *L)
{
    const char *key = luaL_checkstring(L, 1);
    
    if (key == NULL)
    {
        lua_pushboolean(L, 0);
        return 1;
    }
    
    uint8_t exists = ProgramInfo_HasKey(key);
    lua_pushboolean(L, exists ? 1 : 0);
    
    return 1;
}

/**
 * @brief 获取程序集信息数量
 * @param L Lua状态机指针
 */
int Lua_ProgramInfoGetCount(lua_State *L)
{
    uint8_t count = ProgramInfo_GetCount();
    lua_pushinteger(L, count);
    
    return 1;
}

/**
 * @brief 获取所有程序集信息字符串
 * @param L Lua状态机指针
 */
int Lua_ProgramInfoGetAllString(lua_State *L)
{
    const uint32_t BUFFER_SIZE = 2048;
    char *buffer = (char *)lua_newuserdata(L, BUFFER_SIZE);
    
    if (buffer == NULL)
    {
        lua_pushstring(L, "错误: 无法分配缓冲区");
        return 1;
    }
    
    ProgramInfo_GetInfoString(buffer, BUFFER_SIZE);
    lua_pushstring(L, buffer);
    
    return 1;
}

/**
 * @brief 重新加载程序集信息
 * @param L Lua状态机指针
 */
int Lua_ProgramInfoReload(lua_State *L)
{
    const char *filename = luaL_optstring(L, 1, "0:/program_info.txt");
    
    uint8_t success = ProgramInfo_LoadFromFile(filename);
    lua_pushboolean(L, success ? 1 : 0);
    
    return 1;
}

/**
 * @brief 保存程序集信息到文件
 * @param L Lua状态机指针
 */
int Lua_ProgramInfoSave(lua_State *L)
{
    const char *filename = luaL_optstring(L, 1, "0:/program_info.txt");
    
    uint8_t success = ProgramInfo_SaveToFile(filename);
    lua_pushboolean(L, success ? 1 : 0);
    
    return 1;
}

/**
 * @brief 获取程序集信息表
 * @param L Lua状态机指针
 */
int Lua_ProgramInfoGetTable(lua_State *L)
{
    /* 创建新的Lua表 */
    lua_newtable(L);
    
    /* 如果程序集信息管理器未初始化，返回空表 */
    if (!g_ProgramInfoManager.initialized || g_ProgramInfoManager.itemCount == 0)
    {
        return 1;
    }
    
    /* 将所有程序集信息添加到表中 */
    for (uint8_t i = 0; i < g_ProgramInfoManager.itemCount; i++)
    {
        ProgramInfoItem_T *item = &g_ProgramInfoManager.items[i];
        
        /* 设置表项: table[key] = value */
        lua_pushstring(L, item->key);
        lua_pushstring(L, item->value);
        lua_settable(L, -3);
    }
    
    return 1;
}

/**
 * @brief 获取程序集信息管理器状态
 * @param L Lua状态机指针
 */
int Lua_ProgramInfoGetStatus(lua_State *L)
{
    /* 创建状态表 */
    lua_newtable(L);
    
    /* 添加初始化状态 */
    lua_pushstring(L, "initialized");
    lua_pushboolean(L, g_ProgramInfoManager.initialized ? 1 : 0);
    lua_settable(L, -3);
    
    /* 添加项目数量 */
    lua_pushstring(L, "item_count");
    lua_pushinteger(L, g_ProgramInfoManager.itemCount);
    lua_settable(L, -3);
    
    /* 添加最大容量 */
    lua_pushstring(L, "max_capacity");
    lua_pushinteger(L, PROGRAM_INFO_MAX);
    lua_settable(L, -3);
    
    /* 添加修改状态 */
    lua_pushstring(L, "modified");
    lua_pushboolean(L, ProgramInfo_IsModified() ? 1 : 0);
    lua_settable(L, -3);
    
    return 1;
}

/**
 * @brief 清除修改标志
 * @param L Lua状态机指针
 */
int Lua_ProgramInfoClearModified(lua_State *L)
{
    ProgramInfo_ClearModified();
    lua_pushboolean(L, 1);
    return 1;
}

/**
 * @brief 从默认文件加载程序集信息
 * @param L Lua状态机指针
 */
int Lua_ProgramInfoLoadDefault(lua_State *L)
{
    uint8_t success = ProgramInfo_LoadDefault();
    lua_pushboolean(L, success ? 1 : 0);
    return 1;
}

/**
 * @brief 保存程序集信息到默认文件
 * @param L Lua状态机指针
 */
int Lua_ProgramInfoSaveDefault(lua_State *L)
{
    uint8_t success = ProgramInfo_SaveDefault();
    lua_pushboolean(L, success ? 1 : 0);
    return 1;
}

/**
 * @brief ProgramInfo 模块函数映射表
 */
static const luaL_Reg ProgramInfo_functions[] = {
    {"Get", Lua_ProgramInfoGet},
    {"Set", Lua_ProgramInfoSet},
    {"Remove", Lua_ProgramInfoRemove},
    {"GetDefault", Lua_ProgramInfoGetWithDefault},
    {"HasKey", Lua_ProgramInfoHasKey},
    {"GetCount", Lua_ProgramInfoGetCount},
    {"GetAllString", Lua_ProgramInfoGetAllString},
    {"Reload", Lua_ProgramInfoReload},
    {"Save", Lua_ProgramInfoSave},
    {"GetTable", Lua_ProgramInfoGetTable},
    {"GetStatus", Lua_ProgramInfoGetStatus},
    {"ClearModified", Lua_ProgramInfoClearModified},
    {"LoadDefault", Lua_ProgramInfoLoadDefault},
    {"SaveDefault", Lua_ProgramInfoSaveDefault},
    {NULL, NULL}  /* 哨兵，表示结束 */
};

/**
 * @brief 创建 ProgramInfo 模块
 * @param L Lua状态机指针
 * @return 返回 ProgramInfo 表
 */
int luaopen_ProgramInfo(lua_State *L)
{
    /* 创建一个新的表 */
    lua_newtable(L);
    
    /* 使用 luaL_setfuncs 注册所有函数 */
    luaL_setfuncs(L, ProgramInfo_functions, 0);
    
    /* 添加版本信息 */
    lua_pushstring(L, "1.0.0");
    lua_setfield(L, -2, "VERSION");
    
    /* 返回 ProgramInfo 表 */
    return 1;
}

/**
 * @brief 向Lua状态机注册ProgramInfo模块
 * @param L Lua状态机指针
 */
void Lua_AddProgramInfoLib(lua_State *L)
{
    /* 注册 ProgramInfo 模块 */
    luaL_requiref(L, "ProgramInfo", luaopen_ProgramInfo, 1);
    lua_pop(L, 1);  /* 弹出模块 */
}
