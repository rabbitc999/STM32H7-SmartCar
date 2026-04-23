#ifndef __GUI_USER_LUA_H
#define __GUI_USER_LUA_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "gui_menu.h"
#include "lua_user_lib.h"
#include "gui_user_file_list.h"

/* Lua运行状态枚举 */
typedef enum tagLuaGuiModeState
{
    LUA_MODE_IDLE,       /* 空闲状态 */
    LUA_MODE_STOP,       /* 停止状态 */
    LUA_MODE_SELECTING,  /* 文件选择状态 */
    LUA_MODE_RUNNING,    /* 运行中状态 */
    LUA_MODE_ERROR,      /* 错误状态 */
    LUA_MODE_PREVIEW,    /* 预览状态 */
} LuaGuiModeState_t;

/* Lua运行状态枚举 */
typedef enum tagLuaGuiRunState
{
    LUA_RUN_SELECT,      /* 选择状态 */
    LUA_RUN_RUNNING,     /* 运行状态 */
    LUA_RUN_FINISH,      /* 运行完成 */
    LUA_RUN_PREVIEW,     /* 预览状态 */
    LUA_RUN_SELECT_MENU  /* 选择菜单状态 */
} LuaGuiRunState_t;

/* Lua选择菜单操作枚举 */
typedef enum tagLuaSelectMenuOp_T
{
    LUA_SELECT_MENU_RUN,      /* 运行 */
    LUA_SELECT_MENU_PREVIEW,  /* 预览 */
    LUA_SELECT_MENU_SET_AUTO, /* 设置自启动 */
    LUA_SELECT_MENU_CANCEL_AUTO /* 取消自启动 */
} LuaSelectMenuOp_T;

/* Lua运行器函数声明 */
void LuaRunner_Init(void);
void LuaRunner_Deinit(void);
void LuaRunner_Start(const char *fileName);
void LuaRunner_Stop(void);
void LuaRunner_DrawMainInterface(const char *fileName);
void LuaRunner_ExecuteFile(const char *fileName);
void LuaRunner_PreviewFile(const char *fileName);
void LuaRunner_SetAutoBoot(const char *fileName);
void LuaRunner_CancelAutoBoot(void);
void LuaRunner_DrawSelectMenu(uint8_t selectedOption, const char *fileName);
void LuaRunner_CheckAndRunAutoBoot(void);
uint16_t LuaRunner_Function(GUI_FuncItem_T* sender, GUI_MenuParam_T *param);

/* Lua文件选择回调 */
void LuaRunner_FileSelectionCallback(FileSelector_T* selector, const char *filePath);

#ifdef __cplusplus
}
#endif

#endif
