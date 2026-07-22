#include "gui_user_lua.h"
#include "bsp_system.h"
#include "lua_user_lib.h"
#include "gui.h"
#include "car.h"

extern float g_BatteryVoltage;

/* 获取按键信息 */
int Lua_CarGetVoltage(lua_State *L)
{
    float voltage = g_BatteryVoltage;
    lua_pushnumber(L, voltage);
    return 1;
}

/* 控制小车运动 */
int Lua_CarCtrl(lua_State *L)
{
    float speedX = luaL_checknumber(L, 1);
    float speedT = luaL_checknumber(L, 2);
    Car_SetSpeed(speedX, speedT);
    lua_pushboolean(L, 1);
    return 1;
}

/* 控制小车运动 */
int Lua_CarSetMaxSpeed(lua_State *L)
{
    float speedX = luaL_checknumber(L, 1);
    float speedT = luaL_checknumber(L, 2);
    g_Car.remote.remoteMaxSpeedX = speedX;
    g_Car.remote.remoteMaxSpeedT = speedT;
    lua_pushboolean(L, 1);
    return 1;
}

/* 控制小车运动 */
int Lua_CarSetMinSpeed(lua_State *L)
{
    float speedX = luaL_checknumber(L, 1);
    float speedT = luaL_checknumber(L, 2);
    g_Car.remote.remoteMaxSpeedX = speedX;
    g_Car.remote.remoteMaxSpeedT = speedT;
    lua_pushboolean(L, 1);
    return 1;
}

/* 获取小车实际速度数据 */
int Lua_CarGetData(lua_State *L)
{
    lua_pushnumber(L, g_Car.remote.actualSpeedX);
    lua_pushnumber(L, g_Car.remote.actualSpeedT);
    return 3;  /* 返回3个值 */
}

/* 设置小车为运动模式 */
int Lua_SetCarAvoidanceMode(lua_State *L)
{
    Car_SetMode(CAR_MODE_AVOIDANCE);
    lua_pushboolean(L, 1);
    return 1;
}

/* 设置小车为运动模式 */
int Lua_SetCarRemoteMode(lua_State *L)
{
    Car_SetMode(CAR_MODE_REMOTE);
    lua_pushboolean(L, 1);
    return 1;
}

/* 设置小车为停止模式 */
int Lua_SetCarStopMode(lua_State *L)
{
    Car_SetMode(CAR_MODE_STOP);
    lua_pushboolean(L, 1);
    return 1;
}

/* 设置小车为停止模式 */
int Lua_SetCarServoAngle(lua_State *L)
{
    float angle = luaL_checknumber(L, 1);
    int32_t sevroIndex = luaL_checkinteger(L, 2);
    Servo_SetAngle(sevroIndex, angle);
    lua_pushboolean(L, 1);
    return 1;
}

/* 函数映射表 */
static const luaL_Reg car_functions[] = {
    {"Control", Lua_CarCtrl},
    {"SetRemoteMode", Lua_SetCarRemoteMode},
    {"SetStopMode", Lua_SetCarStopMode},
    {"SetAvoidanceMode", Lua_SetCarAvoidanceMode},
    {"GetData", Lua_CarGetData},
    {"SetServoAngle", Lua_SetCarServoAngle},
    {"GetVoltage", Lua_CarGetVoltage},
    {NULL, NULL}  /* 哨兵，表示结束 */
};

/* 创建 car 模块的函数 */
int luaopen_car(lua_State* L) {
    /* 创建一个新的表 */
    lua_newtable(L);
    
    /* 使用 luaL_setfuncs 注册所有函数 */
    luaL_setfuncs(L, car_functions, 0);
    
    /* 添加一些常量 */
    lua_pushstring(L, "1.0.0");
    lua_setfield(L, -2, "VERSION");
    
    lua_pushinteger(L, CAR_MODE_REMOTE);
    lua_setfield(L, -2, "MODE_REMOTE");
    
    lua_pushinteger(L, CAR_MODE_STOP);
    lua_setfield(L, -2, "MODE_STOP");
    
    lua_pushinteger(L, SERVO_1);
    lua_setfield(L, -2, "SERVO_1");
    
    lua_pushinteger(L, SERVO_2);
    lua_setfield(L, -2, "SERVO_2");
    
    /* 返回 car 表（luaopen_* 函数应该返回1） */
    return 1;
}

/**
 * @brief 向Lua状态机注册CAR模块
 * @param L Lua状态机指针
 */
void Lua_AddCarLib(lua_State *L)
{
    /* 注册 GUI 模块 */
    luaL_requiref(L, "Car", luaopen_car, 1);
    lua_pop(L, 1);  /* 弹出模块 */
}