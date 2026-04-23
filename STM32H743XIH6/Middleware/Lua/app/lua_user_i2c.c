#include "lua_user_i2c.h"
#include "bsp_system.h"
#include "main.h"

static i2c_instance_t i2c_instances[MAX_I2C_INSTANCES] = { 0 };

/* I2C写后读（先写寄存器地址，再读取数据） */
int Lua_I2cReadReg(lua_State *L)
{
    uint8_t dev_addr = luaL_checkinteger(L, 1);
    uint8_t reg_addr = luaL_checkinteger(L, 2);
    int32_t read_len = luaL_checkinteger(L, 3);
    
    // 检查读取长度
    if (read_len <= 0) {
        lua_pushnil(L);
        lua_pushstring(L, "invalid read length");
        return 2;
    }
    
    // 分配缓冲区
    uint8_t *data = (uint8_t*)Memory_Malloc(MP_RAM_EX, read_len);
    if (data == NULL) {
        lua_pushnil(L);
        lua_pushstring(L, "memory allocation failed");
        return 2;
    }
    
    // 读取数据
    int result = SoftI2C_ReadMultiBytes(dev_addr, reg_addr, data, read_len);
    
    if (result != SOFT_I2C_RESULT_OK)
    {
        // 读取失败
        Memory_Free(MP_RAM_EX, data);
        lua_pushnil(L);
        lua_pushstring(L, "I2C read failed");
        return 2;
    }
    else
    {
        // 成功，返回字节字符串
        lua_pushlstring(L, (const char*)data, read_len);
        Memory_Free(MP_RAM_EX, data);
        return 1;
    }
}

/* I2C写寄存器（先写寄存器地址，再写数据） */
int Lua_I2cWriteReg(lua_State *L)
{
    // 获取参数
    uint8_t dev_addr = luaL_checkinteger(L, 1);
    uint8_t reg_addr = luaL_checkinteger(L, 2);
    
    // 获取数据字符串和长度
    size_t data_len = 0;
    const char *data = luaL_checklstring(L, 3, &data_len);
    
    // 可选的写入长度参数（如果用户指定）
    int32_t write_len = luaL_optinteger(L, 4, data_len);
    
    // 验证参数
    if (write_len <= 0) {
        lua_pushnil(L);
        lua_pushstring(L, "invalid write length");
        return 2;
    }
    
    if (write_len > data_len) {
        lua_pushnil(L);
        lua_pushfstring(L, "requested write length %d exceeds data length %d", 
                        write_len, (int)data_len);
        return 2;
    }
    
    // 写入数据
    int result = SoftI2C_WriteMultiBytes(dev_addr, reg_addr, (const uint8_t*)data, write_len);
    
    if (result != SOFT_I2C_RESULT_OK) {
        lua_pushnil(L);
        lua_pushstring(L, "I2C write failed");
        return 2;
    } else {
        lua_pushboolean(L, 1);
        return 1;
    }
}

/* I2C设备探测 */
int Lua_I2cProbe(lua_State *L)
{
    uint8_t dev_addr = luaL_checkinteger(L, 1);
    
    int8_t result = SoftI2C_ProbeDevice(dev_addr);
    
    if (result == SOFT_I2C_RESULT_OK) {
        lua_pushboolean(L, 1);  // 设备存在
    } else {
        lua_pushboolean(L, 0);  // 设备不存在
    }
    
    return 1;
}

/* I2C单字节写入寄存器 */
int Lua_I2cWriteByte(lua_State *L)
{
    // 获取参数
    uint8_t dev_addr = luaL_checkinteger(L, 1);
    uint8_t reg_addr = luaL_checkinteger(L, 2);
    uint8_t data = 0;
    
    // 数据可以是整数或字符串的第一个字节
    if (lua_isinteger(L, 3)) {
        data = (uint8_t)lua_tointeger(L, 3);
    } else if (lua_isstring(L, 3)) {
        size_t len = 0;
        const char *str = lua_tolstring(L, 3, &len);
        if (len > 0) {
            data = (uint8_t)str[0];
        } else {
            lua_pushnil(L);
            lua_pushstring(L, "data string is empty");
            return 2;
        }
    } else {
        lua_pushnil(L);
        lua_pushstring(L, "invalid data type, expected integer or string");
        return 2;
    }
    
    // 写入数据
    int8_t result = SoftI2C_WriteByte(dev_addr, reg_addr, data);
    
    if (result == SOFT_I2C_RESULT_OK) {
        lua_pushboolean(L, 1);
        return 1;
    } else {
        lua_pushnil(L);
        lua_pushstring(L, "I2C write failed");
        return 2;
    }
}

/* I2C单字节读取寄存器 */
int Lua_I2cReadByte(lua_State *L)
{
    uint8_t dev_addr = luaL_checkinteger(L, 1);
    uint8_t reg_addr = luaL_checkinteger(L, 2);
    
    uint8_t data = 0;
    int8_t result = SoftI2C_ReadByte(dev_addr, reg_addr, &data);
    
    if (result == SOFT_I2C_RESULT_OK) {
        // 返回读取到的字节
        lua_pushinteger(L, data);
        return 1;
    } else {
        lua_pushnil(L);
        lua_pushstring(L, "I2C read failed");
        return 2;
    }
}

/**
 * @brief I2C 模块函数映射表
 */
static const luaL_Reg i2c_functions[] = {
    {"ReadReg", Lua_I2cReadReg},
    {"WriteReg", Lua_I2cWriteReg},
    {"Probe", Lua_I2cProbe},
    {"WriteByte", Lua_I2cWriteByte},
    {"ReadByte", Lua_I2cReadByte},
    {NULL, NULL}  /* 哨兵，表示结束 */
};

/**
 * @brief 创建 I2C 模块
 * @param L Lua状态机指针
 * @return 返回 i2c 表
 */
int luaopen_i2c(lua_State *L)
{
    /* 创建一个新的表 */
    lua_newtable(L);
    
    /* 使用 luaL_setfuncs 注册所有函数 */
    luaL_setfuncs(L, i2c_functions, 0);
    
    /* 添加版本信息 */
    lua_pushstring(L, "1.0.0");
    lua_setfield(L, -2, "VERSION");
    
    /* 返回 i2c 表 */
    return 1;
}

/**
 * @brief 向Lua状态机注册I2C模块
 * @param L Lua状态机指针
 */
void Lua_AddI2cLib(lua_State *L)
{
    /* 注册 I2C 模块 */
    luaL_requiref(L, "I2C", luaopen_i2c, 1);
    lua_pop(L, 1);  /* 弹出模块 */
}
