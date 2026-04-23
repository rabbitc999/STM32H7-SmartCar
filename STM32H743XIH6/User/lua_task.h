#ifndef __LUA_TASK_H
#define __LUA_TASK_H

#include "bsp_system.h"
#include <stdint.h>
#include <stdbool.h>

/* Lua相关头文件 */
#include "lua.h"
#include "lualib.h"
#include "lauxlib.h"

#ifdef __cplusplus
extern "C" {
#endif

/* 任务配置宏定义 */
#define LUA_QUEUE_SIZE        5
#define LUA_ERROR_BUFFER_SIZE 512

/* Lua执行模式 */
typedef enum
{
    LUA_RUN_STATE_IDLE,      /* 空闲状态 */
    LUA_RUN_STATE_RUNNING,   /* 临时模式运行中 */
} LuaRunState_t;

/**
 * @brief 统一的Lua任务控制结构体
 */
typedef struct tagLuaTaskCtrl
{
    lua_State *luaState;       /* Lua状态机 */
    LuaRunState_t runState;    /* 运行状态 */

    /* 错误处理 */
    char errorBuffer[LUA_ERROR_BUFFER_SIZE];
} LuaTaskCtrl_T;

void Lua_Init(void);
const char *Lua_GetLastError(void);
uint8_t Lua_IsRunning(void);

/* Lua任务消息类型枚举 */
typedef enum tagLuaMsgType_T
{
    LUA_MSG_RUN_CODE,   /* 运行字符串代码 */
    LUA_MSG_RUN_FILE    /* 运行文件中的代码 */
} LuaMsgType_T;

/* Lua任务消息结构体 (已存在，补充说明) */
typedef struct tagLuaMsg_T
{
    LuaMsgType_T msgType; /* 消息类型: 运行代码 或 运行文件 */
    char *data;           /* 指向代码字符串或文件路径的指针 */
    uint8_t readFileFlag; /* 文件读取标志 (可能在原结构体中已定义，用于其他用途，此处可整合或保留) */
} LuaMsg_T;

uint8_t Lua_ExcuteFile(const char *filePath);
uint8_t Lua_RunCode(const char *luaCode);

extern uint8_t g_RunFileFlag;

#ifdef __cplusplus
}
#endif

#endif /* __LUA_TASK_H */
