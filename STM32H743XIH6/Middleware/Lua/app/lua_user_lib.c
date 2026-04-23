#include "gui_user_lua.h"

/**
 * @brief 向Lua状态机注册用户函数库
 * @param L Lua状态机指针
 */
void Lua_AddUserLib(lua_State *L)
{
    luaL_openlibs(L);
    luaopen_base(L);  /* 注册基础库函数 */

    Lua_AddKeyLib(L);
    Lua_AddBeepLib(L);
    Lua_AddCarLib(L);
    Lua_AddImuLib(L);
    Lua_AddUartLib(L);
    Lua_AddI2cLib(L);
    Lua_AddAppLib(L);
    Lua_AddLidarLib(L);
    Lua_AddGuiLib(L);
    Lua_AddCmdLib(L);
}
