#include "gui_user_lua.h"
#include "file.h"
#include "lua_user_lib.h"

/* 读取文件 */
int Lua_FileRead(lua_State *L)
{
    const char *filename = luaL_checkstring(L, 1);
    uint32_t size = luaL_optinteger(L, 2, 0);

    if (size == 0)
    {
        /* 读取整个文件 */
        uint8_t *buffer;
        uint32_t bytes_read = FatFS_ReadFileAll(MP_RAM_EX, filename, &buffer);

        if (bytes_read > 0)
        {
            lua_pushlstring(L, (const char *)buffer, bytes_read);
            Memory_Free(MP_RAM_EX, buffer);
            return 1;
        }
        else
        {
            lua_pushnil(L);
            return 1;
        }
    }
    else
    {
        /* 读取指定大小 */
        uint8_t *buffer = (uint8_t *)Memory_Malloc(MP_RAM_EX, size);
        if (buffer == NULL)
        {
            lua_pushnil(L);
            return 1;
        }

        uint32_t bytes_read = FatFS_ReadFile(filename, buffer, size);
        if (bytes_read > 0)
        {
            lua_pushlstring(L, (const char *)buffer, bytes_read);
        }
        else
        {
            lua_pushnil(L);
        }

        Memory_Free(MP_RAM_EX, buffer);
        return 1;
    }
}

/* 写入文件 */
int Lua_FileWrite(lua_State *L)
{
    const char *filename = luaL_checkstring(L, 1);
    size_t data_len;
    const char *data = luaL_checklstring(L, 2, &data_len);

    uint32_t bytes_written = FatFS_WriteFile(filename, (uint8_t *)data, data_len);
    lua_pushboolean(L, (bytes_written == data_len));
    lua_pushinteger(L, bytes_written);
    return 2;
}

/* 追加文件 */
int Lua_FileAppend(lua_State *L)
{
    const char *filename = luaL_checkstring(L, 1);
    size_t data_len;
    const char *data = luaL_checklstring(L, 2, &data_len);

    uint32_t bytes_written = FatFS_AppendFile(filename, (uint8_t *)data, data_len);
    lua_pushboolean(L, (bytes_written == data_len));
    lua_pushinteger(L, bytes_written);
    return 2;
}

/* 删除文件 */
int Lua_FileDelete(lua_State *L)
{
    const char *path = luaL_checkstring(L, 1);

    FatFsStatus_T result = FatFS_DeleteFile(path);
    lua_pushboolean(L, (result == FATFS_RET_OK));
    return 1;
}

/* 获取文件大小 */
int Lua_FileGetSize(lua_State *L)
{
    const char *path = luaL_checkstring(L, 1);

    uint32_t size = FatFS_GetFileSize(path);
    lua_pushinteger(L, size);
    return 1;
}

/* 创建目录 */
int Lua_FileCreateDir(lua_State *L)
{
    const char *dir_path = luaL_checkstring(L, 1);

    FatFsStatus_T result = FatFS_CreateDirectory(dir_path);
    lua_pushboolean(L, (result == FATFS_RET_OK));
    return 1;
}

/* 删除目录 */
int Lua_FileRemoveDir(lua_State *L)
{
    const char *dir_path = luaL_checkstring(L, 1);

    FatFsStatus_T result = FatFS_DeleteDirectory(dir_path);
    lua_pushboolean(L, (result == FATFS_RET_OK));
    return 1;
}

/**
 * @brief FILE 模块函数映射表
 */
static const luaL_Reg file_functions[] = {
    {"Read", Lua_FileRead},
    {"Write", Lua_FileWrite},
    {"Append", Lua_FileAppend},
    {"Delete", Lua_FileDelete},
    {"GetSize", Lua_FileGetSize},
    {"CreateDirectory", Lua_FileCreateDir},
    {"RemoveDirectory", Lua_FileRemoveDir},
    {NULL, NULL}  /* 哨兵，表示结束 */
};

/**
 * @brief 创建 FILE 模块
 * @param L Lua状态机指针
 * @return 返回 file 表
 */
int luaopen_file(lua_State *L)
{
    /* 创建一个新的表 */
    lua_newtable(L);
    
    /* 使用 luaL_setfuncs 注册所有函数 */
    luaL_setfuncs(L, file_functions, 0);
    
    /* 添加版本信息 */
    lua_pushstring(L, "1.0.0");
    lua_setfield(L, -2, "VERSION");
    
    /* 返回 FatFS 表 */
    return 1;
}

/**
 * @brief 向Lua状态机注册FatFS模块
 * @param L Lua状态机指针
 */
void Lua_AddFileLib(lua_State *L)
{
    /* 注册 FatFS 模块 */
    luaL_requiref(L, "FatFS", luaopen_file, 1);
    lua_pop(L, 1);  /* 弹出模块 */
}
