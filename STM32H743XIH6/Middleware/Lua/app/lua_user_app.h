#ifndef _LUA_USER_APP_H
#define _LUA_USER_APP_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#include "lua.h"
#include "lauxlib.h"
#include "lualib.h"

void Lua_AddAppLib(lua_State *L);

#ifdef __cplusplus
}
#endif

#endif /* _LUA_USER_UART_H */
