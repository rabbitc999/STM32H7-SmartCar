#ifndef _LUA_USER_I2C_H
#define _LUA_USER_I2C_H

#include <stdint.h>
#include "lua.h"
#include "lualib.h"
#include "lauxlib.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_I2C_INSTANCES 4

typedef struct
{
    uint8_t scl_port;
    uint8_t scl_pin;
    uint8_t sda_port;
    uint8_t sda_pin;
    uint8_t initialized;
} i2c_instance_t;

/* ×¢²áI2C¿â */
void Lua_AddI2cLib(lua_State *L);

#ifdef __cplusplus
}
#endif

#endif /* _LUA_USER_I2C_H */
