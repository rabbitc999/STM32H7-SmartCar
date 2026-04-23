#ifndef _LUA_USER_BEEP_H
#define _LUA_USER_BEEP_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#include "lua.h"
#include "lauxlib.h"
#include "lualib.h"

void Lua_AddBeepLib(lua_State *L);

#ifdef __cplusplus
}
#endif

#endif /* _LUA_USER_BEEP_H */
