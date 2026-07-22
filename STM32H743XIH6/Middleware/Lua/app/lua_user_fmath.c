#include "gui_user_lua.h"
#include "fast_math.h"
#include "lua_user_lib.h"

/* 快速正弦函数 */
int Lua_FmathSin(lua_State *L)
{
    float x = luaL_checknumber(L, 1);
    float result = Math_Sin(x);
    lua_pushnumber(L, result);
    return 1;
}

/* 快速余弦函数 */
int Lua_FmathCos(lua_State *L)
{
    float x = luaL_checknumber(L, 1);
    float result = Math_Cos(x);
    lua_pushnumber(L, result);
    return 1;
}

/* 快速正切函数 */
int Lua_FmathTan(lua_State *L)
{
    float x = luaL_checknumber(L, 1);
    float result = Math_Tan(x);
    lua_pushnumber(L, result);
    return 1;
}

/* 快速反正切函数 */
int Lua_FmathAtan2(lua_State *L)
{
    float y = luaL_checknumber(L, 1);
    float x = luaL_checknumber(L, 2);
    float result = Math_Atan2(y, x);
    lua_pushnumber(L, result);
    return 1;
}

/* 快速指数函数 */
int Lua_FmathExp(lua_State *L)
{
    float x = luaL_checknumber(L, 1);
    float result = Math_Exp(x);
    lua_pushnumber(L, result);
    return 1;
}

/* 快速对数函数 */
int Lua_FmathLog(lua_State *L)
{
    float x = luaL_checknumber(L, 1);
    float result = Math_Log(x);
    lua_pushnumber(L, result);
    return 1;
}

/* 快速平方根函数 */
int Lua_FmathSqrt(lua_State *L)
{
    float x = luaL_checknumber(L, 1);
    float result = Math_Sqrt(x);
    lua_pushnumber(L, result);
    return 1;
}

/* 快速倒数平方根函数 */
int Lua_FmathInvSqrt(lua_State *L)
{
    float x = luaL_checknumber(L, 1);
    float result = Math_InvSqrt(x);
    lua_pushnumber(L, result);
    return 1;
}

/* 快速反正弦函数 */
int Lua_FmathAsin(lua_State *L)
{
    float x = luaL_checknumber(L, 1);
    float result = Math_Asin(x);
    lua_pushnumber(L, result);
    return 1;
}

/* 快速反余弦函数 */
int Lua_FmathAcos(lua_State *L)
{
    float x = luaL_checknumber(L, 1);
    float result = Math_Acos(x);
    lua_pushnumber(L, result);
    return 1;
}

/* 角度转弧度 */
int Lua_FmathDeg2Rad(lua_State *L)
{
    float deg = luaL_checknumber(L, 1);
    float rad = deg * M_PI / 180.0f;
    lua_pushnumber(L, rad);
    return 1;
}

/* 弧度转角度 */
int Lua_FmathRad2Deg(lua_State *L)
{
    float rad = luaL_checknumber(L, 1);
    float deg = rad * 180.0f / M_PI;
    lua_pushnumber(L, deg);
    return 1;
}

/**
 * @brief Math 模块函数映射表
 */
static const luaL_Reg Math_functions[] = {
    {"Sin", Lua_FmathSin},
    {"Cos", Lua_FmathCos},
    {"Tan", Lua_FmathTan},
    {"Atan2", Lua_FmathAtan2},
    {"Exp", Lua_FmathExp},
    {"Log", Lua_FmathLog},
    {"Sqrt", Lua_FmathSqrt},
    {"InvSqrt", Lua_FmathInvSqrt},
    {"Asin", Lua_FmathAsin},
    {"Acos", Lua_FmathAcos},
    {"DegToRad", Lua_FmathDeg2Rad},
    {"RadToDeg", Lua_FmathRad2Deg},
    {NULL, NULL}  /* 哨兵，表示结束 */
};

/**
 * @brief 创建 Math 模块
 * @param L Lua状态机指针
 * @return 返回 Math 表
 */
int luaopen_Math(lua_State *L)
{
    /* 创建一个新的表 */
    lua_newtable(L);
    
    /* 使用 luaL_setfuncs 注册所有函数 */
    luaL_setfuncs(L, Math_functions, 0);
    
    /* 添加数学常量 */
    lua_pushnumber(L, M_PI);     /* 圆周率 */
    lua_setfield(L, -2, "PI");
    
    lua_pushnumber(L, exp(1));   /* 自然常数 */
    lua_setfield(L, -2, "E");
    
    /* 添加版本信息 */
    lua_pushstring(L, "1.0.0");
    lua_setfield(L, -2, "VERSION");
    
    /* 返回 Math 表 */
    return 1;
}

/**
 * @brief 向Lua状态机注册Math模块
 * @param L Lua状态机指针
 */
void Lua_AddFmathLib(lua_State *L)
{
    /* 注册 Math 模块 */
    luaL_requiref(L, "Math", luaopen_Math, 1);
    lua_pop(L, 1);  /* 弹出模块 */
}
