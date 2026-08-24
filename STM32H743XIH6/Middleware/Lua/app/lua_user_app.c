#include "gui_user_lua.h"
#include "bsp_system.h"
#include "lua_user_lib.h"
#include "lua_task.h"
#include "cmd.h"

#include "simple_task.h"

volatile LuaGuiModeState_t g_LuaRunState; /* Lua运行状态 */
static uint8_t s_LuaModeKeyInterruptFlag = true;

/**
 * @brief 在Lua中实现延时功能
 * @param L Lua状态机指针
 * @return 返回值数量
 */
uint8_t Lua_KeyInterrupt(lua_State *LuaMachine)
{
    /* 按键事件导致程序强制退出 */
    if (!Lua_IsRunning() || !s_LuaModeKeyInterruptFlag) { return 0; }
    
    /* 此时检测MODE事件是否执行 */
    if (Key_HasEvent(KEY_MODE, KEY_EVENT_ALL))
    {
        Key_ClearAll();
        g_LuaRunState = LUA_MODE_STOP;
        lua_pushstring(LuaMachine, "由用户退出程序!!!");
        lua_error(LuaMachine);
        return 1;
    }
    return 0;
}

/**
 * @brief 在Lua中实现延时功能
 * @param L Lua状态机指针
 * @return 返回值数量
 */
static int Lua_Wait(lua_State *L)
{
    int delayMs = luaL_checkinteger(L, 1);

    /* 循环等待，可以被打断运行 */
    while (delayMs > 0)
    {
        Lua_KeyInterrupt(L);
        Task_DelayUntil(10, NULL);
        delayMs -= 10;
    }

    lua_pushboolean(L, 1);
    return 1;
}

/* 运行程序标志 */
static int Lua_RunOK(lua_State *L)
{
    if (Key_IsAction(KEY_MODE))
    {
        lua_pushboolean(L, 0);
        return 1;
    }
    
    /* 运行任务保障任务的实时性 */
    Task_DelayUntil(10, NULL);
    
    /* LED闪烁表示程序还在运行 */
    LED1_Turn();
    
    lua_pushboolean(L, 1);
    return 1;
}


/* 构建完整的文件路径 */
static void Lua_BuildModulePath(lua_State *L, const char *module_name, char *full_path, size_t path_size)
{
    /* 将模块名中的点替换为路径分隔符 */
    char temp_path[256];
    strncpy(temp_path, module_name, sizeof(temp_path) - 1);
    temp_path[sizeof(temp_path) - 1] = '\0';

    /* 替换 . 为 / */
    for (char *p = temp_path; *p; p++)
    {
        if (*p == '.')
        {
            *p = '/';
        }
    }

    /* 更新程序库 */
    FatFS_CreateDirectory("0:/library");
    
    /* 构建完整路径: 0:/library/module_name.lua */
    snprintf(full_path, path_size, "0:/library/%s.lua", temp_path);
}

/* 简化的import_module函数 - 返回模块表 */
int Lua_AddModule(lua_State *L)
{
    const char *module_name = luaL_checkstring(L, 1);

    char file_path[256];
    Lua_BuildModulePath(L, module_name, file_path, sizeof(file_path));

    /* 检查文件是否存在 */
    uint32_t file_size = FatFS_GetFileSize(file_path);
    if (file_size == 0)
    {
        lua_pushnil(L);
        lua_pushfstring(L, "module '%s' not found at '%s'", module_name, file_path);
        return 2;
    }

    /* 创建模块表 */
    lua_newtable(L);
    int module_table = lua_gettop(L);

    /* 读取整个文件内容 */
    uint8_t *buffer = NULL;
    uint32_t bytes_read = FatFS_ReadFileAll(MP_RAM_EX, file_path, &buffer);
    if (bytes_read == 0 || buffer == NULL)
    {
        lua_pushnil(L);
        lua_pushfstring(L, "failed to read module '%s'", module_name);
        return 2;
    }

    /* 加载代码 */
    int result = luaL_loadbuffer(L, (const char *)buffer, bytes_read, file_path);
    Memory_Free(MP_RAM_EX, buffer);  /* 立即释放内存 */

    if (result != LUA_OK)
    {
        lua_pushnil(L);
        lua_pushvalue(L, -2);  /* 错误信息 */
        return 2;
    }

    /* 设置模块表作为环境 */
#if LUA_VERSION_NUM >= 502
    /* Lua 5.2+: 设置环境 */
    lua_pushvalue(L, module_table);  /* 模块表作为环境 */
    lua_setupvalue(L, -2, 1);        /* 设置第一个upvalue为_ENV */
#else
    /* Lua 5.1: 设置环境 */
    lua_pushvalue(L, module_table);  /* 模块表 */
    setfenv(L, -2);                  /* 设置函数环境 */
#endif

    /* 执行代码 */
    result = lua_pcall(L, 0, 0, 0);
    if (result != LUA_OK)
    {
        lua_pushnil(L);
        lua_pushvalue(L, -2);  /* 错误信息 */
        return 2;
    }

    /* 返回模块表 */
    lua_pushvalue(L, module_table);
    return 1;
}

/* 运行程序标志 */
static int Lua_SetModeKeyInterrupt(lua_State *L)
{
    uint32_t flag = luaL_checkinteger(L, 1);
    s_LuaModeKeyInterruptFlag = (flag != 0);
    lua_pushboolean(L, 1);
    return 0;
}

/**
 * @brief UART 模块函数映射表
 */
static const luaL_Reg app_functions[] = {
    {"OK", Lua_RunOK},
    {"Wait", Lua_Wait},
    {"Import", Lua_AddModule},
    {"SetModeKeyInterrupt", Lua_SetModeKeyInterrupt},
    {NULL, NULL}   /* 哨兵，表示结束 */
};

/**
 * @brief 创建 UART 模块
 * @param L Lua状态机指针
 * @return 返回 uart 表
 */
int luaopen_app(lua_State *L)
{
    /* 创建一个新的表 */
    lua_newtable(L);
    
    /* 使用 luaL_setfuncs 注册所有函数 */
    luaL_setfuncs(L, app_functions, 0);
    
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
void Lua_AddAppLib(lua_State *L)
{
    /* 注册 UART 模块 */
    luaL_requiref(L, "App", luaopen_app, 1);
    lua_pop(L, 1);  /* 弹出模块 */
    
    /* 默认程序可打断 */
    s_LuaModeKeyInterruptFlag = true;
}
