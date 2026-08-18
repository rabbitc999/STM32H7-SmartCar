#include "lua_task.h"
#include "lua_user_lib.h"
#include "gui_user_lua.h"
#include "car.h"
#include "file.h"
#include <string.h>

/* 全局控制实例 */
static LuaTaskCtrl_T g_LuaCtrl = { 0 };
uint8_t g_RunFileFlag = 0;
extern volatile LuaGuiModeState_t g_LuaRunState;
extern QueueHandle_t xLuaMsgQueue;
extern SemaphoreHandle_t xLuaSemaphore;

void CMD_InitCallbacks(void);
void CMD_DeInitCallbacks(void);

/**
  * @brief  初始化Lua环境
  */
void Lua_Init(void)
{
    /* 初始化Lua状态 */
    g_LuaCtrl.luaState = NULL;
    g_LuaCtrl.runState = LUA_RUN_STATE_IDLE; // 初始化运行状态为空闲
    g_LuaCtrl.errorBuffer[0] = '\0';         // 清空错误缓冲区

    /* 创建Lua状态机 */
    if ((g_LuaCtrl.luaState = luaL_newstate()) == NULL)
    {
        strcpy(g_LuaCtrl.errorBuffer, "Lua状态机创建失败");
        return;
    }

    /* 打开标准库 */
    luaL_openlibs(g_LuaCtrl.luaState);
    
    /* 注册用户自定义库 */
    Lua_AddUserLib(g_LuaCtrl.luaState);
}

/**
  * @brief  获取上一次操作的错误信息
  * @retval 错误信息字符串指针
  */
const char *Lua_GetLastError(void)
{
    return g_LuaCtrl.errorBuffer;
}

/**
  * @brief  处理Lua错误，格式化并存入错误缓冲区
  * @param  L Lua状态指针
  * @param  prefix 错误前缀描述
  */
static void Lua_HandleError(lua_State *L, const char *prefix)
{
    const char *errorMsg = lua_tostring(L, -1);

    if (errorMsg != NULL)
    {
        snprintf(g_LuaCtrl.errorBuffer, LUA_ERROR_BUFFER_SIZE, "%s: %s", prefix, errorMsg);
    }
    else
    {
        snprintf(g_LuaCtrl.errorBuffer, LUA_ERROR_BUFFER_SIZE, "未知错误: %s", prefix);
    }
    
    /* 设置错误信息 */
    if (g_LuaRunState != LUA_MODE_STOP)
    {
        g_LuaRunState = LUA_MODE_ERROR;
    }
    
    /* 清除栈上的错误信息 */
    lua_pop(L, 1);
}

/**
  * @brief  处理Lua系统错误，格式化并存入错误缓冲区
  * @param  prefix 错误前缀描述
  */
static void Lua_HandleSystemError(const char *prefix)
{
    snprintf(g_LuaCtrl.errorBuffer, LUA_ERROR_BUFFER_SIZE, "系统错误: %s", prefix);
    
    /* 设置错误信息 */
    if (g_LuaRunState != LUA_MODE_STOP)
    {
        g_LuaRunState = LUA_MODE_ERROR;
    }
}

/**
  * @brief  执行Lua字符串代码
  * @param  L Lua状态指针
  * @param  code 要执行的Lua代码字符串
  * @retval 0 执行成功
  * @retval 非零值 执行失败
  */
static int Lua_ExecuteString(lua_State *L, const char *code)
{
    int loadStatus = luaL_loadstring(L, code);
    if (loadStatus != LUA_OK)
    {
        Lua_HandleSystemError("加载Lua代码失败");
        return -1;
    }

    g_RunFileFlag = 0;
    int execStatus = lua_pcall(L, 0, LUA_MULTRET, 0);
    
    if (execStatus != LUA_OK)
    {
        Lua_HandleError(L, "执行Lua代码失败");
        return -2;
    }

    g_LuaCtrl.errorBuffer[0] = '\0'; // 执行成功，清空错误
    return 0;
}

/**
  * @brief  执行Lua脚本文件
  * @param  L Lua状态指针
  * @param  filePath 脚本文件路径
  * @retval 0 执行成功
  * @retval 非零值 执行失败
  */
static int Lua_ExecuteFile(lua_State *L, const char *filePath)
{
    char *code = NULL;
    int len = FatFS_ReadFileAll(MP_RAM_EX, filePath, (uint8_t**)&code);
    if (len == 0)
    {
        if (code != NULL) { Memory_Free(MP_RAM_EX, code); }
        Lua_HandleSystemError("加载Lua文件失败");
        return -1;
    }
    
    int loadStatus = luaL_loadstring(L, code);
    if (loadStatus != LUA_OK)
    {
        if (code != NULL) { Memory_Free(MP_RAM_EX, code); }
        Lua_HandleSystemError("加载Lua代码失败");
        return -2;
    }

    g_RunFileFlag = 1;
    CMD_InitCallbacks();
    int execStatus = lua_pcall(L, 0, LUA_MULTRET, 0);
    CMD_DeInitCallbacks();
    
    if (execStatus != LUA_OK)
    {
        if (code != NULL) { Memory_Free(MP_RAM_EX, code); }
        Lua_HandleError(L, "执行Lua文件失败");
        return -3;
    }

    if (code != NULL) { Memory_Free(MP_RAM_EX, code); }
    g_LuaCtrl.errorBuffer[0] = '\0'; // 执行成功，清空错误
    return 0;
}

/**
  * @brief  判断Lua代码是否运行
  * @retval 1 Lua代码正在运行
  * @retval 0 Lua代码没有运行
  */
uint8_t Lua_IsRunning(void)
{
    return g_LuaCtrl.runState == LUA_RUN_STATE_RUNNING;
}

/**
  * @brief  Lua任务主函数
  * @param  pvParameters FreeRTOS任务参数（未使用）
  */
void Lua_Task(void *pvParameters)
{
    LuaMsg_T receivedMsg = { 0 };
    BaseType_t xQueueStatus = 0;

    Lua_Init();
    
    while (1)
    {
        /* 等待消息队列，直到收到消息 */
        xQueueStatus = xQueueReceive(xLuaMsgQueue, &receivedMsg, portMAX_DELAY);

        if (xQueueStatus == pdPASS && g_LuaCtrl.luaState != NULL)
        {
            /* 成功收到消息 */
            g_LuaCtrl.runState = LUA_RUN_STATE_RUNNING; // 标记为运行中

            switch (receivedMsg.msgType)
            {
            case LUA_MSG_RUN_CODE:
            {
                /* 情况1: 执行字符串形式的Lua代码 */
                if (receivedMsg.data != NULL)
                {
                    /* 实际执行Lua代码 */
                    Lua_ExecuteString(g_LuaCtrl.luaState, receivedMsg.data);

                    /* 使用后释放 receivedMsg.data */
                    Memory_Free(MP_RAM_IN, receivedMsg.data);
                }
                break;
            }

            case LUA_MSG_RUN_FILE:
            {
                /* 情况2: 加载并执行文件中的Lua脚本 */
                if (receivedMsg.data != NULL)
                {
                    /* 实际执行Lua文件 */
                    Lua_ExecuteFile(g_LuaCtrl.luaState, receivedMsg.data);

                    /* 使用后释放 receivedMsg.data */
                    Memory_Free(MP_RAM_IN, receivedMsg.data);
                    xSemaphoreGive(xLuaSemaphore);
                }
                break;
            }

            default:
                break;
            }

            g_LuaCtrl.runState = LUA_RUN_STATE_IDLE; // 执行完毕，恢复空闲状态
        }
    }
}

/**
  * @brief  发送运行Lua文件消息到Lua任务队列
  * @param  filePath Lua文件的路径（字符串）
  * @retval 1 发送成功
  * @retval 0 发送失败
  */
uint8_t Lua_ExcuteFile(const char *filePath)
{
    LuaMsg_T msgToSend;
    BaseType_t xStatus;
    char *pathCopy = NULL;
    
    /* 参数检查 */
    if (filePath == NULL || xLuaMsgQueue == NULL)
    {
        return 0;
    }
    
    /* 复制文件路径字符串，避免原数据被修改或释放 */
    pathCopy = Memory_Malloc(MP_RAM_IN, strlen(filePath) + 1);
    if (pathCopy == NULL)
    {
        return 0; /* 内存分配失败 */
    }
    String_Copy(pathCopy, filePath, strlen(filePath) + 1);
    
    /* 填充消息结构 */
    msgToSend.msgType = LUA_MSG_RUN_FILE;  /* 设置为文件运行类型 */
    msgToSend.data = pathCopy;            /* 存储文件路径 */
    msgToSend.readFileFlag = 1;           /* 标记为需要读取文件 */
    
    /* 发送消息到队列，等待10个tick */
    xStatus = xQueueSend(xLuaMsgQueue, &msgToSend, 10 / portTICK_PERIOD_MS);
    
    if (xStatus != pdPASS)
    {
        /* 发送失败，释放分配的内存 */
        Memory_Free(MP_RAM_IN, pathCopy);
    }
    
    return xStatus == pdPASS;
}

/**
  * @brief  发送运行Lua程序代码消息到Lua任务队列
  * @param  luaCode Lua程序代码字符串
  * @retval 1 发送成功
  * @retval 0 发送失败
  */
uint8_t Lua_RunCode(const char *luaCode)
{
    LuaMsg_T msgToSend;
    BaseType_t xStatus;
    char *codeCopy = NULL;
    
    /* 参数检查 */
    if (luaCode == NULL || xLuaMsgQueue == NULL)
    {
        return 0;
    }
    
    /* 复制Lua代码字符串，避免原数据被修改或释放 */
    codeCopy = Memory_Malloc(MP_RAM_IN, strlen(luaCode) + 1);
    if (codeCopy == NULL)
    {
        return 0; /* 内存分配失败 */
    }
    String_Copy(codeCopy, luaCode, strlen(luaCode) + 1);
    
    /* 填充消息结构 */
    msgToSend.msgType = LUA_MSG_RUN_CODE;  /* 设置为代码运行类型 */
    msgToSend.data = codeCopy;             /* 存储Lua代码 */
    msgToSend.readFileFlag = 0;           /* 标记为不需要读取文件（直接运行代码） */
    
    /* 发送消息到队列，等待10个tick */
    xStatus = xQueueSend(xLuaMsgQueue, &msgToSend, 10 / portTICK_PERIOD_MS);
    
    if (xStatus != pdPASS)
    {
        /* 发送失败，释放分配的内存 */
        Memory_Free(MP_RAM_IN, codeCopy);
    }
    
    return xStatus == pdPASS;
}
