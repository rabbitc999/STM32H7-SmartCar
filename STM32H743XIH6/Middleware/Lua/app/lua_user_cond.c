#include "lua_user_cond.h"
#include "lua_user_lib.h" // 假设有，用于通用辅助函数
#include "condition_task.h" // 必须包含，以使用条件域函数
#include "expression.h"     // 可能用于表达式计算
#include "bsp_system.h"

/* 条件域Lua模块：函数映射表与模块注册 */
/**
 * @brief 配置一个条件域
 * Lua调用示例: Condition.Configure(domainId, condExpr, triggerExpr [, durationMs])
 */
static int Lua_CondConfigure(lua_State *L)
{
    int n = lua_gettop(L);
    if (n < 3) {
        lua_pushboolean(L, FALSE);
        lua_pushstring(L, "错误: 需要参数 domainId, condExpr, triggerExpr [, durationMs]");
        return 2;
    }

    uint8_t domainId = luaL_checkinteger(L, 1);
    const char *condExpr = luaL_checkstring(L, 2);
    const char *triggerExpr = luaL_checkstring(L, 3);
    uint32_t durationMs = CONDITION_DOMAIN_INFINITE; // 默认无限

    if (n >= 4) {
        durationMs = luaL_checkinteger(L, 4);
    }

    uint8_t result = Condition_Configure(domainId, condExpr, triggerExpr, durationMs);
    lua_pushboolean(L, result);
    return 1;
}

/**
 * @brief 启用一个条件域
 * Lua调用示例: Condition.Enable(domainId)
 */
static int Lua_CondEnable(lua_State *L)
{
    uint8_t domainId = luaL_checkinteger(L, 1);
    uint8_t result = Condition_Enable(domainId);
    lua_pushboolean(L, result);
    return 1;
}

/**
 * @brief 禁用一个条件域
 * Lua调用示例: Condition.Disable(domainId)
 */
static int Lua_CondDisable(lua_State *L)
{
    uint8_t domainId = luaL_checkinteger(L, 1);
    uint8_t result = Condition_Disable(domainId);
    lua_pushboolean(L, result);
    return 1;
}

/**
 * @brief 重置一个条件域
 * Lua调用示例: Condition.Reset(domainId)
 */
static int Lua_CondReset(lua_State *L)
{
    uint8_t domainId = luaL_checkinteger(L, 1);
    uint8_t result = Condition_Reset(domainId);
    lua_pushboolean(L, result);
    return 1;
}

/**
 * @brief 检查条件域是否被触发
 * Lua调用示例: Condition.IsTriggered(domainId)
 */
static int Lua_CondIsTriggered(lua_State *L)
{
    uint8_t domainId = luaL_checkinteger(L, 1);
    uint8_t result = Condition_IsTriggered(domainId);
    lua_pushboolean(L, result);
    return 1;
}

/**
 * @brief 获取条件域的触发信息
 * Lua调用示例: dx, dy, dyaw, dt = Condition.GetTriggerInfo(domainId)
 */
static int Lua_CondGetTriggerInfo(lua_State *L)
{
    uint8_t domainId = luaL_checkinteger(L, 1);
    float dx, dy, dz, dyaw, dt;

    uint8_t result = Condition_GetTriggerInfo(domainId, &dx, &dy, &dz, &dyaw, &dt);
    if (!result) {
        lua_pushnil(L);
        return 1;
    }

    lua_pushnumber(L, dx);
    lua_pushnumber(L, dy);
    lua_pushnumber(L, dyaw);
    lua_pushnumber(L, dt);
    return 4;
}

/**
 * @brief 更新所有条件域（通常由系统循环调用，Lua端可手动触发评估）
 * Lua调用示例: Condition.UpdateAll()
 */
static int Lua_CondUpdateAll(lua_State *L)
{
    Condition_UpdateAllDomains();
    lua_pushboolean(L, TRUE);
    return 1;
}

/**
 * @brief 获取条件域状态字符串
 * Lua调用示例: statusStr = Condition.ShowStatus()
 */
static int Lua_CondShowStatus(lua_State *L)
{
    const uint32_t BUFFER_SIZE = 2048;
    char* buffer = Memory_Malloc(MP_RAM_EX, BUFFER_SIZE);
    if (buffer == NULL) {
        lua_pushstring(L, "错误: 内存不足，无法获取状态");
        return 1;
    }

    Condition_PrintStatus(buffer, BUFFER_SIZE);
    lua_pushstring(L, buffer);
    Memory_Free(MP_RAM_EX, buffer);
    return 1;
}

/**
 * @brief 计算并应用触发表达式（用于避障等模式下的动态控制）
 * Lua调用示例: Condition.CalcTriggerExpr(domainId)
 */
static int Lua_CondCalcTriggerExpr(lua_State *L)
{
    uint8_t domainId = luaL_checkinteger(L, 1);
    uint8_t result = Condition_CalcTriggerExpr(domainId);
    lua_pushboolean(L, result);
    return 1;
}

/**
 * @brief Condition 模块的函数映射表
 * 格式完全参照 lua_user_cmd.c 中的 StringCMD_functions
 */
static const luaL_Reg Condition_functions[] = {
    {"Configure",        Lua_CondConfigure},
    {"Enable",           Lua_CondEnable},
    {"Disable",          Lua_CondDisable},
    {"Reset",            Lua_CondReset},
    {"IsTriggered",      Lua_CondIsTriggered},
    {"GetTriggerInfo",   Lua_CondGetTriggerInfo},
    {"UpdateAll",        Lua_CondUpdateAll},
    {"ShowStatus",       Lua_CondShowStatus},
    {"CalcTriggerExpr",  Lua_CondCalcTriggerExpr},
    {NULL, NULL}  /* 哨兵，表示结束 */
};

/**
 * @brief 创建并注册 Condition 模块（luaopen 函数）
 * 格式完全参照 luaopen_StringCmd
 */
int luaopen_Condition(lua_State *L)
{
    /* 创建一个新的模块表 */
    lua_newtable(L);
    
    /* 使用 luaL_setfuncs 注册所有函数 */
    luaL_setfuncs(L, Condition_functions, 0);
    
    /* 注册常量，方便Lua脚本使用 */
    lua_pushinteger(L, CONDITION_DOMAIN_COUNT);
    lua_setfield(L, -2, "DOMAIN_COUNT");
    
    lua_pushinteger(L, CONDITION_DOMAIN_INFINITE);
    lua_setfield(L, -2, "DURATION_INFINITE");
    
    /* 状态枚举常量 */
    lua_pushinteger(L, CONDITION_DOMAIN_STATE_DISABLED);
    lua_setfield(L, -2, "STATE_DISABLED");
    lua_pushinteger(L, CONDITION_DOMAIN_STATE_ENABLED);
    lua_setfield(L, -2, "STATE_ENABLED");
    lua_pushinteger(L, CONDITION_DOMAIN_STATE_TRIGGERED);
    lua_setfield(L, -2, "STATE_TRIGGERED");
    lua_pushinteger(L, CONDITION_DOMAIN_STATE_EXPIRED);
    lua_setfield(L, -2, "STATE_EXPIRED");
    
    /* 添加版本信息 */
    lua_pushstring(L, "1.0.0");
    lua_setfield(L, -2, "VERSION");
    
    /* 栈顶的table就是 'Condition' 模块 */
    return 1;
}

/**
 * @brief 向Lua状态注册命令库
 * 格式完全参照 Lua_AddCmdLib
 */
void Lua_AddCondLib(lua_State *L)
{
    /* 注册 Condition 模块 */
    luaL_requiref(L, "Condition", luaopen_Condition, 1);
    lua_pop(L, 1);  /* 移除由 requiref 留在栈上的模块副本 */
}