#include "gui_user_lua.h"
#include "bsp_system.h"
#include "lua_user_lib.h"
#include "bsp_lidar.h"
#include "gui.h"

extern LidarDataList_T g_LidarDataList;
extern SemaphoreHandle_t xLidarMutex;

/* 获取雷达数据点 */
int Lua_LidarGetPoints(lua_State *L)
{
    LidarDataList_T *points = &g_LidarDataList;
    
    if (points != NULL && points->count > 0)
    {
        if (xSemaphoreTake(xLidarMutex, portMAX_DELAY) == pdTRUE)
        {
            /* 创建一个新的Lua表来存储所有点 */
            lua_newtable(L);
            
            for (uint32_t i = 0; i < points->count; i++)
            {
                /* 为每个点创建一个子表 */
                lua_newtable(L);
                
                /* 添加角度 */
                lua_pushstring(L, "angle");
                lua_pushnumber(L, points->buffer[i].angle);
                lua_settable(L, -3);
                
                /* 添加距离 */
                lua_pushstring(L, "distance");
                lua_pushnumber(L, points->buffer[i].distance);
                lua_settable(L, -3);
                
                /* 添加点类型 */
                lua_pushstring(L, "type");
                lua_pushinteger(L, points->buffer[i].pointType);
                lua_settable(L, -3);
                
                /* 将子表放入主表的指定位置 */
                lua_rawseti(L, -2, i + 1); /* Lua索引从1开始 */
            }
            
            /* 添加总点数 */
            lua_pushstring(L, "count");
            lua_pushinteger(L, points->count);
            lua_settable(L, -3);
            
            /* 添加雷达类型 */
            lua_pushstring(L, "lidarType");
            lua_pushinteger(L, points->type);
            lua_settable(L, -3);
            xSemaphoreGive(xLidarMutex);
        }
        return 1; /* 返回表 */
    }
    else
    {
        /* 没有数据时返回nil */
        lua_pushnil(L);
        return 1;
    }
}

/* 获取雷达类型 */
int Lua_LidarGetType(lua_State *L)
{
    LidarType_T type = Lidar_GetType();
    lua_pushinteger(L, type);
    
    return 1;
}

/* 重置雷达状态 */
int Lua_LidarReset(lua_State *L)
{
    Lidar_Reset();
    lua_pushboolean(L, 1);
    return 1;
}

/* 获取雷达数据点数量 */
int Lua_LidarGetPointCount(lua_State *L)
{
    LidarDataList_T *points = &g_LidarDataList;
    if (points != NULL)
    {
        lua_pushinteger(L, points->count);
    }
    else
    {
        lua_pushinteger(L, 0);
    }
    return 1;
}

/* 获取特定方向的数据点（简化版） */
int Lua_LidarGetDirectionPoints(lua_State *L)
{
    int32_t direction = luaL_checkinteger(L, 1);
    LidarDataList_T *points = &g_LidarDataList;
    
    if (points == NULL || points->count == 0)
    {
        lua_pushnil(L);
        return 1;
    }
    
    /* 创建结果表 */
    lua_newtable(L);
    int32_t resultIndex = 1;
    
    if (xSemaphoreTake(xLidarMutex, portMAX_DELAY) == pdTRUE)
    {
        for (uint32_t i = 0; i < points->count; i++)
        {
            if ((points->buffer[i].pointType & direction) == direction)
            {
                /* 创建子表 */
                lua_newtable(L);
                
                /* 角度 */
                lua_pushstring(L, "angle");
                lua_pushnumber(L, points->buffer[i].angle);
                lua_settable(L, -3);
                
                /* 距离 */
                lua_pushstring(L, "distance");
                lua_pushnumber(L, points->buffer[i].distance);
                lua_settable(L, -3);
                
                /* 添加点类型 */
                lua_pushstring(L, "type");
                lua_pushinteger(L, points->buffer[i].pointType);
                lua_settable(L, -3);
                
                /* 添加到结果表 */
                lua_rawseti(L, -2, resultIndex++);
            }
        }
        xSemaphoreGive(xLidarMutex);
    }
    
    return 1;
}

/* 函数映射表 */
static const luaL_Reg lidar_functions[] = {
    {"GetPoints", Lua_LidarGetPoints},
    {"GetType", Lua_LidarGetType},
    {"Reset", Lua_LidarReset},
    {"GetPointCount", Lua_LidarGetPointCount},
    {"GetDirectionPoints", Lua_LidarGetDirectionPoints},
    {NULL, NULL}  /* 哨兵，表示结束 */
};

/* 创建 lidar 模块的函数 */
int luaopen_lidar(lua_State* L) {
    /* 创建一个新的表 */
    lua_newtable(L);
    
    /* 使用 luaL_setfuncs 注册所有函数 */
    luaL_setfuncs(L, lidar_functions, 0);
    
    /* 添加一些常量 */
    lua_pushstring(L, "1.0.0");
    lua_setfield(L, -2, "VERSION");
    
    /* 雷达类型常量 */
    lua_pushinteger(L, LIDAR_TYPE_YDLIDAR_X2);
    lua_setfield(L, -2, "TYPE_YDLIDAR_X2");
    
    lua_pushinteger(L, LIDAR_TYPE_N10);
    lua_setfield(L, -2, "TYPE_N10");
    
    lua_pushinteger(L, LIDAR_TYPE_N10P);
    lua_setfield(L, -2, "TYPE_N10P");
    
    lua_pushinteger(L, LIDAR_TYPE_UNKNOWN);
    lua_setfield(L, -2, "TYPE_UNKNOWN");
    
    /* 点类型常量 */
    lua_pushinteger(L, LIDAR_POINT_TAG_FORWARD);
    lua_setfield(L, -2, "POINT_FORWARD");
    
    lua_pushinteger(L, LIDAR_POINT_TAG_RIGHT);
    lua_setfield(L, -2, "POINT_RIGHT");
    
    lua_pushinteger(L, LIDAR_POINT_TAG_LEFT);
    lua_setfield(L, -2, "POINT_LEFT");
    
    lua_pushinteger(L, LIDAR_POINT_TAG_BACK);
    lua_setfield(L, -2, "POINT_BACK");
    
    lua_pushinteger(L, LIDAR_POINT_TAG_FORWARD | LIDAR_POINT_TAG_LEFT);
    lua_setfield(L, -2, "POINT_FORWARD_LEFT");
    
    lua_pushinteger(L, LIDAR_POINT_TAG_FORWARD | LIDAR_POINT_TAG_RIGHT);
    lua_setfield(L, -2, "POINT_FORWARD_RIGHT");
    
    lua_pushinteger(L, LIDAR_POINT_TAG_BACK | LIDAR_POINT_TAG_LEFT);
    lua_setfield(L, -2, "POINT_BACK_LEFT");
    
    lua_pushinteger(L, LIDAR_POINT_TAG_BACK | LIDAR_POINT_TAG_RIGHT);
    lua_setfield(L, -2, "POINT_BACK_RIGHT");
    
    lua_pushinteger(L, LIDAR_POINT_TAG_UNKNOW);
    lua_setfield(L, -2, "POINT_UNKNOW");
    
    /* 返回 lidar 表（luaopen_* 函数应该返回1） */
    return 1;
}

/**
 * @brief 向Lua状态机注册LIDAR模块
 * @param L Lua状态机指针
 */
void Lua_AddLidarLib(lua_State *L)
{
    /* 注册 LIDAR 模块 */
    luaL_requiref(L, "Lidar", luaopen_lidar, 1);
    lua_pop(L, 1);  /* 弹出模块 */
}