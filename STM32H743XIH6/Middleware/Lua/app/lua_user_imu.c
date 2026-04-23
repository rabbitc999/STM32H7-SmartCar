#include "gui_user_lua.h"
#include "lua_user_lib.h"
#include "imu.h"

/* 获取IMU欧拉角 */
int Lua_ImuGetEulerAngle(lua_State *L)
{
    lua_pushnumber(L, g_IMU.Roll);
    lua_pushnumber(L, g_IMU.Pitch);
    lua_pushnumber(L, g_IMU.Yaw);
    return 3;
}

/* 获取IMU原始数据 */
int Lua_ImuGetOriginalAngle(lua_State *L)
{
    /* 推送加速度计原始数据 */
    lua_pushnumber(L, g_IMU.AccelX);
    lua_pushnumber(L, g_IMU.AccelY);
    lua_pushnumber(L, g_IMU.AccelZ);

    /* 推送陀螺仪原始数据 */
    lua_pushnumber(L, g_IMU.GyroX);
    lua_pushnumber(L, g_IMU.GyroY);
    lua_pushnumber(L, g_IMU.GyroZ);

    return 6;  /* 返回6个值 */
}

/* 重置IMU方向 */
int Lua_ImuResetOrientation(lua_State *L)
{
    IMU_ResetOrientation();
    lua_pushboolean(L, 1);
    return 1;
}

/**
 * @brief IMU 模块函数映射表
 */
static const luaL_Reg imu_functions[] = {
    {"GetEulerAngle", Lua_ImuGetEulerAngle},
    {"GetRawData", Lua_ImuGetOriginalAngle},
    {"ResetOrientation", Lua_ImuResetOrientation},
    {NULL, NULL}  /* 哨兵，表示结束 */
};

/**
 * @brief 创建 IMU 模块
 * @param L Lua状态机指针
 * @return 返回 imu 表
 */
int luaopen_imu(lua_State *L)
{
    /* 创建一个新的表 */
    lua_newtable(L);
    
    /* 使用 luaL_setfuncs 注册所有函数 */
    luaL_setfuncs(L, imu_functions, 0);
    
    /* 添加IMU数据索引常量 */
    lua_pushinteger(L, 0);
    lua_setfield(L, -2, "ROLL");
    
    lua_pushinteger(L, 1);
    lua_setfield(L, -2, "PITCH");
    
    lua_pushinteger(L, 2);
    lua_setfield(L, -2, "YAW");
    
    lua_pushinteger(L, 0);
    lua_setfield(L, -2, "ACCEL_X");
    
    lua_pushinteger(L, 1);
    lua_setfield(L, -2, "ACCEL_Y");
    
    lua_pushinteger(L, 2);
    lua_setfield(L, -2, "ACCEL_Z");
    
    lua_pushinteger(L, 3);
    lua_setfield(L, -2, "GYRO_X");
    
    lua_pushinteger(L, 4);
    lua_setfield(L, -2, "GYRO_Y");
    
    lua_pushinteger(L, 5);
    lua_setfield(L, -2, "GYRO_Z");
    
    /* 添加版本信息 */
    lua_pushstring(L, "1.0.0");
    lua_setfield(L, -2, "VERSION");
    
    /* 返回 imu 表 */
    return 1;
}

/**
 * @brief 向Lua状态机注册IMU模块
 * @param L Lua状态机指针
 */
void Lua_AddImuLib(lua_State *L)
{
    /* 注册 IMU 模块 */
    luaL_requiref(L, "IMU", luaopen_imu, 1);
    lua_pop(L, 1);  /* 弹出模块 */
}
