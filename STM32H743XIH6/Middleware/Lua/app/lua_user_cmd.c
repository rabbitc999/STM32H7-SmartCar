#include "lua_user_cmd.h"
#include "lua_user_lib.h"

#include "cmd_string.h"
#include "cmd_hex.h"
#include "bsp_system.h"

/* 命令缓冲区定义 */
#define CMD_BUFFER_SIZE              256
#define CMD_STR_SINGLE_MAX_SIZE      48
#define CMD_HEX_BUFFER_DATA_MAX_SIZE 64

/* 字符串命令缓冲区 */
typedef struct tagStringCmdBuffer_T
{
    uint8_t comX;
    char command[CMD_STR_MAX_COMMAND_LENGTH + 1];
    char params[CMD_STR_MAX_VARIABLE_COUNT][CMD_STR_SINGLE_MAX_SIZE]; /* 参数缓冲区 */
    uint8_t paramCount;
    uint8_t valid;
} StringCmdBuffer_T;

/* HEX命令缓冲区 */
typedef struct tagHexCmdBuffer_T
{
    uint8_t comX;
    uint8_t commandId;
    uint8_t funcId;
    uint8_t data[CMD_HEX_BUFFER_DATA_MAX_SIZE]; /* HEX数据缓冲区 */
    uint16_t dataLength;
    uint8_t valid;
} HexCmdBuffer_T;

/* 全局命令缓冲区 */
static StringCmdBuffer_T s_StringCmdBuffer = { 0 };
static HexCmdBuffer_T s_HexCmdBuffer = { 0 };
extern uint8_t g_RunFileFlag;

/**
 * @brief  字符串命令未找到回调函数
 * @param  comX: 串口号
 * @param  commandName: 命令名
 * @param  packet: 命令数据包
 * @retval 返回执行结果状态码
 */
static uint16_t CMD_StringNotFoundCallback(uint8_t comX, const char *commandName, CmdStringDataPacket_T *packet)
{
    /* 存储到字符串命令缓冲区 */
    s_StringCmdBuffer.comX = comX;
    strncpy(s_StringCmdBuffer.command, commandName, CMD_STR_MAX_COMMAND_LENGTH);
    s_StringCmdBuffer.command[CMD_STR_MAX_COMMAND_LENGTH] = '\0';
    s_StringCmdBuffer.paramCount = packet->count;

    /* 存储参数 */
    for (int i = 0; i < packet->count && i < CMD_STR_MAX_VARIABLE_COUNT; i++)
    {
        if (packet->varList[i].type == CMD_STR_VAR_NUMBER)
        {
            /* 数字类型转换为字符串 */
            snprintf(s_StringCmdBuffer.params[i], sizeof(s_StringCmdBuffer.params[i]), "%.2f", packet->varList[i].floatNumber);
        }
        else
        {
            /* 字符串类型直接复制 */
            strncpy(s_StringCmdBuffer.params[i], packet->varList[i].string, sizeof(s_StringCmdBuffer.params[i]) - 1);
            s_StringCmdBuffer.params[i][sizeof(s_StringCmdBuffer.params[i]) - 1] = '\0';
        }
    }

    s_StringCmdBuffer.valid = TRUE;

    return CMD_NO_ERROR;
}

/**
 * @brief  HEX命令未找到回调函数
 * @param  comX: 串口号
 * @param  packet: HEX命令数据包
 */
static void CMD_HexNotFoundCallback(uint16_t comX, CmdHexDataPacket_T *packet)
{
    /* 存储到HEX命令缓冲区 */
    s_HexCmdBuffer.comX = comX;
    s_HexCmdBuffer.commandId = packet->commandId;
    s_HexCmdBuffer.funcId = packet->funcId;
    s_HexCmdBuffer.dataLength = packet->dataLength;

    /* 复制数据 */
    if (packet->dataLength > 0 && packet->data != NULL)
    {
        uint16_t copyLength = (packet->dataLength > sizeof(s_HexCmdBuffer.data)) ? sizeof(s_HexCmdBuffer.data) : packet->dataLength;
        Memory_Copy(packet->data, s_HexCmdBuffer.data, copyLength);
        s_HexCmdBuffer.dataLength = copyLength;
    }

    s_HexCmdBuffer.valid = TRUE;
}

/**
 * @brief  尝试将字符串转换为数字
 * @param  str: 要转换的字符串
 * @param  num: 输出数字值
 * @retval 成功返回TRUE，失败返回FALSE
 */
static uint8_t CMD_TryParseNumber(const char *str, lua_Number *num)
{
    char *endptr;
    double value = strtod(str, &endptr);

    /* 如果整个字符串都被成功转换，且不是空字符串 */
    if (endptr != str && *endptr == '\0')
    {
        *num = value;
        return TRUE;
    }

    return FALSE;
}

/**
 * @brief  尝试将字符串转换为整数
 * @param  str: 要转换的字符串
 * @param  integer: 输出整数值
 * @retval 成功返回TRUE，失败返回FALSE
 */
static uint8_t CMD_TryParseInteger(const char *str, lua_Integer *integer)
{
    char *endptr;
    long value = strtol(str, &endptr, 0); /* 支持十进制、十六进制(0x)、八进制(0) */

    /* 如果整个字符串都被成功转换，且不是空字符串 */
    if (endptr != str && *endptr == '\0')
    {
        *integer = value;
        return TRUE;
    }

    return FALSE;
}

/**
 * @brief  判断字符串是否为布尔值
 * @param  str: 要判断的字符串
 * @param  boolean: 输出布尔值
 * @retval 成功返回TRUE，失败返回FALSE
 */
static uint8_t CMD_TryParseBoolean(const char *str, uint8_t *boolean)
{
    if (strcasecmp(str, "TRUE") == 0 || strcasecmp(str, "1") == 0 || strcasecmp(str, "on") == 0)
    {
        *boolean = TRUE;
        return TRUE;
    }
    else if (strcasecmp(str, "FALSE") == 0 || strcasecmp(str, "0") == 0 || strcasecmp(str, "off") == 0)
    {
        *boolean = FALSE;
        return TRUE;
    }

    return FALSE;
}

/**
 * @brief  自动识别参数类型并转换为Lua值
 * @param  L: Lua状态机
 * @param  param: 参数字符串
 */
static void CMD_PushAutoTypedValue(lua_State *L, const char *param)
{
    lua_Integer intValue;
    lua_Number numValue;
    uint8_t boolValue;

    /* 1. 先尝试布尔值 */
    if (CMD_TryParseBoolean(param, &boolValue))
    {
        lua_pushboolean(L, boolValue);
        return;
    }

    /* 2. 尝试整数 */
    if (CMD_TryParseInteger(param, &intValue))
    {
        /* 检查是否在Lua整数范围内 */
        if (intValue >= LUA_MININTEGER && intValue <= LUA_MAXINTEGER)
        {
            lua_pushinteger(L, intValue);
        }
        else
        {
            /* 超出整数范围，使用浮点数 */
            lua_pushnumber(L, (lua_Number)intValue);
        }
        return;
    }

    /* 3. 尝试浮点数 */
    if (CMD_TryParseNumber(param, &numValue))
    {
        lua_pushnumber(L, numValue);
        return;
    }

    /* 4. 默认为字符串 */
    lua_pushstring(L, param);
}

/**
 * @brief  读取字符串命令缓冲区（自动类型识别版本）
 * @param  L: Lua状态机
 * @return 返回到Lua的值数量
 */
int Lua_CmdReadStringCommand(lua_State *L)
{
    if (!g_RunFileFlag) { return 0; }
    if (!s_StringCmdBuffer.valid)
    {
        lua_pushnil(L); /* 缓冲区无效，返回nil */
        return 1;
    }

    /* 创建返回表: [端口, 命令, 参数1, 参数2, ...] */
    lua_createtable(L, 2 + s_StringCmdBuffer.paramCount, 0);

    /* 端口号 - 始终为整数 */
    lua_pushinteger(L, s_StringCmdBuffer.comX);
    lua_rawseti(L, -2, 1);

    /* 命令名 - 始终为字符串 */
    lua_pushstring(L, s_StringCmdBuffer.command);
    lua_rawseti(L, -2, 2);

    /* 参数列表 - 自动类型识别 */
    for (int i = 0; i < s_StringCmdBuffer.paramCount; i++)
    {
        CMD_PushAutoTypedValue(L, s_StringCmdBuffer.params[i]);
        lua_rawseti(L, -2, 3 + i);
    }

    /* 标记缓冲区为已读取 */
    s_StringCmdBuffer.valid = FALSE;

    return 1;
}

/**
 * @brief  读取字符串命令缓冲区（带类型信息版本）
 * @param  L: Lua状态机
 * @return 返回到Lua的值数量
 * @note   返回格式: [端口, 命令, {参数1, 参数2, ...}, {类型1, 类型2, ...}]
 */
int Lua_CmdReadStringCommandWithTypes(lua_State *L)
{
    if (!g_RunFileFlag) { return 0; }
    if (!s_StringCmdBuffer.valid)
    {
        lua_pushnil(L); /* 缓冲区无效，返回nil */
        return 1;
    }

    /* 创建主返回表 */
    lua_createtable(L, 4, 0);

    /* 1. 端口号 */
    lua_pushinteger(L, s_StringCmdBuffer.comX);
    lua_rawseti(L, -2, 1);

    /* 2. 命令名 */
    lua_pushstring(L, s_StringCmdBuffer.command);
    lua_rawseti(L, -2, 2);

    /* 3. 参数值表 */
    lua_createtable(L, s_StringCmdBuffer.paramCount, 0);
    for (int i = 0; i < s_StringCmdBuffer.paramCount; i++)
    {
        CMD_PushAutoTypedValue(L, s_StringCmdBuffer.params[i]);
        lua_rawseti(L, -2, i + 1);
    }
    lua_rawseti(L, -2, 3);

    /* 4. 参数类型表 */
    lua_createtable(L, s_StringCmdBuffer.paramCount, 0);
    for (int i = 0; i < s_StringCmdBuffer.paramCount; i++)
    {
        const char *param = s_StringCmdBuffer.params[i];
        const char *typeName = "string";

        lua_Integer intValue;
        lua_Number numValue;
        uint8_t boolValue;

        if (CMD_TryParseBoolean(param, &boolValue))
        {
            typeName = "boolean";
        }
        else if (CMD_TryParseInteger(param, &intValue))
        {
            typeName = "integer";
        }
        else if (CMD_TryParseNumber(param, &numValue))
        {
            typeName = "number";
        }

        lua_pushstring(L, typeName);
        lua_rawseti(L, -2, i + 1);
    }
    lua_rawseti(L, -2, 4);

    /* 标记缓冲区为已读取 */
    s_StringCmdBuffer.valid = FALSE;

    return 1;
}

/**
 * @brief  读取HEX命令缓冲区
 * @param  L: Lua状态机
 * @return 返回到Lua的值数量
 */
int Lua_CmdReadHexCommand(lua_State *L)
{
    if (!g_RunFileFlag) { return 0; }
    if (!s_HexCmdBuffer.valid)
    {
        lua_pushnil(L); /* 缓冲区无效，返回nil */
        return 1;
    }

    /* 创建返回表: [端口, 命令ID, 功能ID, 字节1, 字节2, ...] */
    lua_createtable(L, 3 + s_HexCmdBuffer.dataLength, 0);

    /* 端口号 */
    lua_pushinteger(L, s_HexCmdBuffer.comX);
    lua_rawseti(L, -2, 1);

    /* 命令ID */
    lua_pushinteger(L, s_HexCmdBuffer.commandId);
    lua_rawseti(L, -2, 2);

    /* 功能ID */
    lua_pushinteger(L, s_HexCmdBuffer.funcId);
    lua_rawseti(L, -2, 3);

    /* HEX数据字节序列 */
    for (int i = 0; i < s_HexCmdBuffer.dataLength; i++)
    {
        lua_pushinteger(L, s_HexCmdBuffer.data[i]);
        lua_rawseti(L, -2, 4 + i);
    }

    /* 标记缓冲区为已读取 */
    s_HexCmdBuffer.valid = FALSE;

    return 1;
}

/**
 * @brief  检查字符串命令缓冲区状态
 * @param  L: Lua状态机
 * @return 返回到Lua的值数量
 */
int Lua_CmdCheckStringBuffer(lua_State *L)
{
    if (!g_RunFileFlag) { return 0; }
    lua_pushboolean(L, s_StringCmdBuffer.valid);
    return 1;
}

/**
 * @brief  检查HEX命令缓冲区状态
 * @param  L: Lua状态机
 * @return 返回到Lua的值数量
 */
int Lua_CmdCheckHexBuffer(lua_State *L)
{
    if (!g_RunFileFlag) { return 0; }
    lua_pushboolean(L, s_HexCmdBuffer.valid);
    return 1;
}

/**
 * @brief  清除字符串命令缓冲区
 * @param  L: Lua状态机
 * @return 返回到Lua的值数量
 */
int Lua_CmdClearStringBuffer(lua_State *L)
{
    if (!g_RunFileFlag) { return 0; }
    s_StringCmdBuffer.valid = FALSE;
    lua_pushboolean(L, TRUE);
    return 1;
}

/**
 * @brief  清除HEX命令缓冲区
 * @param  L: Lua状态机
 * @return 返回到Lua的值数量
 */
int Lua_CmdClearHexBuffer(lua_State *L)
{
    if (!g_RunFileFlag) { return 0; }
    s_HexCmdBuffer.valid = FALSE;
    lua_pushboolean(L, TRUE);
    return 1;
}

/**
 * @brief  发送HEX命令
 * @param  L: Lua状态机
 * @return 返回到Lua的值数量
 */
int Lua_CmdSendHexCommand(lua_State *L)
{
    if (!g_RunFileFlag) { return 0; }
    /* 参数检查: comX, commandId, funcId, data_table */
    int n = lua_gettop(L);
    if (n < 3)
    {
        lua_pushboolean(L, FALSE);
        lua_pushstring(L, "参数不足: 需要 comX, commandId, funcId [, data_table]");
        return 2;
    }

    uint8_t comX = luaL_checkinteger(L, 1);
    
    if (comX < COM_COUNT)
    {
        lua_pushnil(L); /* 缓冲区无效，返回nil */
        return 1;
    }
    
    uint8_t commandId = luaL_checkinteger(L, 2);
    uint8_t funcId = luaL_checkinteger(L, 3);

    CmdHexDataPacket_T packet;
    packet.commandId = commandId;
    packet.funcId = funcId;

    /* 处理可选的数据表参数 */
    if (n >= 4 && lua_istable(L, 4))
    {
        size_t dataLength = lua_rawlen(L, 4);
        if (dataLength > 0)
        {
            uint8_t data[64]; /* 临时数据缓冲区 */
            uint16_t copyLength = (dataLength > sizeof(data)) ? sizeof(data) : dataLength;

            /* 从Lua表中读取字节数据 */
            for (int i = 0; i < copyLength; i++)
            {
                lua_rawgeti(L, 4, i + 1); /* Lua索引从1开始 */
                if (lua_isinteger(L, -1))
                {
                    data[i] = lua_tointeger(L, -1);
                }
                else
                {
                    data[i] = 0; /* 非整数类型设为0 */
                }
                lua_pop(L, 1);
            }

            packet.data = data;
            packet.dataLength = copyLength;
        }
        else
        {
            packet.data = NULL;
            packet.dataLength = 0;
        }
    }
    else
    {
        packet.data = NULL;
        packet.dataLength = 0;
    }

    /* 发送HEX命令 */
    CMD_SendHexData(comX, &packet);

    lua_pushboolean(L, TRUE);
    return 1;
}

/**
 * @brief  发送字符串命令
 * @param  L: Lua状态机
 * @return 返回到Lua的值数量
 */
int Lua_CmdSendStringCommand(lua_State *L)
{
    if (!g_RunFileFlag) { return 0; }
    /* 参数检查: comX, command, [param1, param2, ...] */
    int n = lua_gettop(L);
    if (n < 2)
    {
        lua_pushboolean(L, FALSE);
        lua_pushstring(L, "参数不足: 需要 comX, command [, param1, param2, ...]");
        return 2;
    }

    uint8_t comX = luaL_checkinteger(L, 1);
    
    if (comX < COM_COUNT)
    {
        lua_pushnil(L); /* 缓冲区无效，返回nil */
        return 1;
    }
    
    const char *command = luaL_checkstring(L, 2);

    /* 构建命令字符串 */
    char cmdBuffer[256];
    int len = snprintf(cmdBuffer, sizeof(cmdBuffer), "@%s", command);

    /* 添加参数 */
    for (int i = 3; i <= n && len < sizeof(cmdBuffer) - 10; i++)
    {
        if (lua_isstring(L, i))
        {
            const char *param = lua_tostring(L, i);
            len += snprintf(cmdBuffer + len, sizeof(cmdBuffer) - len, " %s", param);
        }
        else if (lua_isinteger(L, i))
        {
            lua_Integer param = lua_tointeger(L, i);
            len += snprintf(cmdBuffer + len, sizeof(cmdBuffer) - len, " %lld", param);
        }
        else if (lua_isnumber(L, i))
        {
            lua_Number param = lua_tonumber(L, i);
            len += snprintf(cmdBuffer + len, sizeof(cmdBuffer) - len, " %.2f", param);
        }
    }

    /* 添加结束符 */
    if (len < sizeof(cmdBuffer) - 2)
    {
        strcat(cmdBuffer, "\r\n");
    }

    /* 发送字符串命令 */
    UART_SendString(comX, cmdBuffer);

    lua_pushboolean(L, TRUE);
    return 1;
}

/**
 * @brief  初始化命令系统回调
 * @param  无
 * @retval 无
 */
void CMD_InitCallbacks(void)
{
    /* 设置字符串命令未找到回调 */
    CMD_StrSetNotFoundCallback(CMD_StringNotFoundCallback);

    /* 设置HEX命令未找到回调 */
    CMD_HexSetNotFoundCallback(CMD_HexNotFoundCallback);
	
	/* 初始化缓存 */
    s_StringCmdBuffer.valid = FALSE;
    s_HexCmdBuffer.valid = FALSE;
}

/**
 * @brief  初始化命令系统回调
 * @param  无
 * @retval 无
 */
void CMD_DeInitCallbacks(void)
{
    /* 设置字符串命令未找到回调 */
    CMD_StrSetNotFoundCallback(NULL);

    /* 设置HEX命令未找到回调 */
    CMD_HexSetNotFoundCallback(NULL);
}

/**
 * @brief StringCmd 模块函数映射表
 */
static const luaL_Reg StringCMD_functions[] = {
    {"Read", Lua_CmdReadStringCommand},
    {"Check", Lua_CmdCheckStringBuffer},
    {"Clear", Lua_CmdClearStringBuffer},
    {"ReadWithTypes", Lua_CmdReadStringCommandWithTypes},
    {"Send", Lua_CmdSendStringCommand},
    {NULL, NULL}  /* 哨兵，表示结束 */
};

/**
 * @brief HexCmd 模块函数映射表
 */
static const luaL_Reg HexCMD_functions[] = {
    {"Read", Lua_CmdReadHexCommand},
    {"Check", Lua_CmdCheckHexBuffer},
    {"Clear", Lua_CmdClearHexBuffer},
    {"Send", Lua_CmdSendHexCommand},
    {NULL, NULL}  /* 哨兵，表示结束 */
};

/**
 * @brief 创建 StringCmd 模块（移除自定义数据常量）
 */
int luaopen_StringCmd(lua_State *L)
{
    /* 创建一个新的表 */
    lua_newtable(L);
    
    /* 使用 luaL_setfuncs 注册所有函数 */
    luaL_setfuncs(L, StringCMD_functions, 0);
    
    /* 字符串命令常量 */
    lua_pushinteger(L, CMD_STR_VARIABLE_PARAMS);
    lua_setfield(L, -2, "VARIABLE_PARAMS");
    
    lua_pushinteger(L, CMD_STR_MAX_VARIABLE_COUNT);
    lua_setfield(L, -2, "MAX_PARAMS");
    
    lua_pushinteger(L, CMD_STR_MAX_COMMAND_LENGTH);
    lua_setfield(L, -2, "MAX_NAME_LENGTH");
    
    /* 添加版本信息 */
    lua_pushstring(L, "1.0.0");
    lua_setfield(L, -2, "VERSION");
    
    /* 返回 StringCmd 表 */
    return 1;
}

/**
 * @brief 创建 HexCmd 模块（移除自定义数据常量）
 */
int luaopen_HexCmd(lua_State *L)
{
    /* 创建一个新的表 */
    lua_newtable(L);
    
    /* 使用 luaL_setfuncs 注册所有函数 */
    luaL_setfuncs(L, HexCMD_functions, 0);
    
    /* 添加版本信息 */
    lua_pushstring(L, "1.0.0");
    lua_setfield(L, -2, "VERSION");
    
    /* 返回 HexCmd 表 */
    return 1;
}

/**
 * @brief  向Lua注册命令系统函数库
 * @param  L: Lua状态机
 */
void Lua_AddCmdLib(lua_State *L)
{
    /* 注册 StringCmd 模块 */
    luaL_requiref(L, "StringCmd", luaopen_StringCmd, 1);
    lua_pop(L, 1);  /* 弹出模块 */
    
    /* 注册 HexCmd 模块 */
    luaL_requiref(L, "HexCmd", luaopen_HexCmd, 1);
    lua_pop(L, 1);  /* 弹出模块 */
}
