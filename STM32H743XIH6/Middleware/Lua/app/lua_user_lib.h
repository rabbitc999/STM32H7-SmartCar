#ifndef _LUA_USER_LIB_H
#define _LUA_USER_LIB_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#include "lua.h"
#include "lauxlib.h"
#include "lualib.h"

#include "lua_user_lib.h"
#include "lua_user_gui.h"
#include "lua_user_key.h"
#include "lua_user_car.h"
#include "lua_user_beep.h"
#include "lua_user_imu.h"
#include "lua_user_uart.h"
#include "lua_user_i2c.h"
#include "lua_user_fmath.h"
#include "lua_user_file.h"
#include "lua_user_cmd.h"
#include "lua_user_app.h"
#include "lua_user_lidar.h"

void Lua_AddUserLib(lua_State *L);
int Lua_GetVoltage(lua_State *L);

#define LUA_USER_DATA_SIZE   1024

#define LUA_LCD_AREA_START_Y 120
#define LUA_LCD_AREA_END_Y   450
#define LUA_LCD_AREA_HEIGHT  (LUA_LCD_AREA_END_Y - LUA_LCD_AREA_START_Y)

#define LUA_ADD_INT_GLOBAL(L, var, name) \
    do                                   \
    {                                    \
        lua_pushinteger(L, var);         \
        lua_setglobal(L, name);          \
    } while (0)

#define LUA_ADD_STR_GLOBAL(L, var, name) \
    do                                   \
    {                                    \
        lua_pushstring(L, var);          \
        lua_setglobal(L, name);          \
    } while (0)

#ifdef __cplusplus
}
#endif

#endif /* _LUA_USER_LIB_H */
