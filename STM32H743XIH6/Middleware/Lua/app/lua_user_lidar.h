#ifndef _LUA_USER_LIDAR_H
#define _LUA_USER_LIDAR_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#include "lua.h"
#include "lauxlib.h"
#include "lualib.h"

void Lua_AddLidarLib(lua_State *L);

#ifdef __cplusplus
}
#endif

#endif /* _LUA_USER_CAR_H */
