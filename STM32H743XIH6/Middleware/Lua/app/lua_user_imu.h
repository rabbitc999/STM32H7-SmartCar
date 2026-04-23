#ifndef _LUA_USER_IMU_H
#define _LUA_USER_IMU_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#include "lua.h"
#include "lauxlib.h"
#include "lualib.h"

void Lua_AddImuLib(lua_State *L);

#ifdef __cplusplus
}
#endif

#endif /* _LUA_USER_IMU_H */
