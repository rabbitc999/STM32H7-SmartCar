#ifndef __LUA_PROGRAM_INFO_H
#define __LUA_PROGRAM_INFO_H

#include "lua.h"
#include "lauxlib.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 向Lua状态机注册程序集信息函数库
 * @param L Lua状态机指针
 */
void Lua_AddProgramInfoLib(lua_State *L);

#ifdef __cplusplus
}
#endif

#endif /* __LUA_PROGRAM_INFO_H */