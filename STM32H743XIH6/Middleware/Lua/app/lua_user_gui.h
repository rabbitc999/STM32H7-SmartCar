#ifndef _LUA_USER_GUI_H
#define _LUA_USER_GUI_H

#include <stdint.h>

#include "lua.h"
#include "lauxlib.h"
#include "lualib.h"

#ifdef __cplusplus
extern "C" {
#endif

void Lua_AddGuiLib(lua_State *L);

#ifdef __cplusplus
}
#endif

#endif /* _LUA_USER_GUI_H */
