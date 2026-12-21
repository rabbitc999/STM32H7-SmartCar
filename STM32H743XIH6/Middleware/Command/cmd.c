#include "cmd.h"

static uint64_t s_CmdArena[CMD_RUNTIME_ARENA_SIZE / sizeof(uint64_t)];
CmdRuntimeStats_T g_CMD_RuntimeStats;

/**
 * @brief  CMDRuntime十六进制Packet处理
 * @param  context context 数据指针
 * @param  port 端口
 * @param  packet packet 数据指针
 * @return 无返回值
 */
static void CMD_RuntimeHexPacket(void *context, uint8_t port, CmdHexDataPacket_T *packet)
{
    (void)context;
    CMD_HexProcess(port, packet);
}

/**
 * @brief  CMDRuntime字符串Line处理
 * @param  context context 数据指针
 * @param  port 端口
 * @param  line line 字符串指针
 * @param  length 缓冲区长度
 * @return 无返回值
 */
static void CMD_RuntimeStringLine(void *context, uint8_t port, char *line, uint16_t length)
{
    (void)context;
    CMD_StrProcess(port, line, length);
}

/**
 * @brief  CMDRuntimeIdleByte处理
 * @param  context context 数据指针
 * @param  port 端口
 * @param  byte byte 整数参数
 * @return 无返回值
 */
static void CMD_RuntimeIdleByte(void *context, uint8_t port, uint8_t byte)
{
    (void)context;
    CMD_IDLE_Read((UartPort_T)port, byte);
}

/**
 * @brief  CMDRuntimeCrc错误处理
 * @param  context context 数据指针
 * @param  port 端口
 * @param  command command 整数参数
 * @param  calculated calculated 整数参数
 * @param  received received 整数参数
 * @return 无返回值
 */
static void CMD_RuntimeCrcError(void *context, uint8_t port, uint8_t command, uint32_t calculated, uint32_t received)
{
    (void)context;
    // CRC 错误回包固定 9 字节：1 字节命令号加两个 32 位校验值
    uint8_t data[9] = {0};
    CmdHexDataPacket_T packet = {0};
    packet.commandId = command;
    packet.funcId = CMD_HEX_CALLBACK_ERROR;
    packet.data = data;
    packet.dataLength = sizeof(data);
    CMD_HexWriteInt8(&packet, 0, CMD_HEX_CHECK_ERROR_CMD);
    CMD_HexWriteInt32(&packet, 1, calculated);
    CMD_HexWriteInt32(&packet, 5, received);
    CMD_SendHexData(port, &packet);
}

/**
 * @brief  发送CMDRuntime
 * @param  context context 数据指针
 * @param  port 端口
 * @param  data 数据指针
 * @param  length 缓冲区长度
 * @return 返回状态码，0 表示成功
 */
static uint8_t CMD_RuntimeSend(void *context, uint16_t port, const uint8_t *data, uint16_t length)
{
    (void)context;
    UartBlock_T *block = UART_FindBlockByPort((UartPort_T)port);
    if (block == NULL || !block->TxEnable || FIFO_GetRemain(&block->TxFIFO) < length)
    {
        return 0;
    }
    CMD_SendArray(port, (uint8_t *)data, length);
    return 1;
}

/**
 * @brief  CMDRuntimeMilliseconds处理
 * @param  context context 数据指针
 * @return 返回状态码，0 表示成功
 */
static uint32_t CMD_RuntimeMilliseconds(void *context)
{
    (void)context;
    return HAL_GetTick();
}

/**
 * @brief  初始化CMD
 * @return 无返回值
 */
void CMD_Init(void)
{
    const CmdRuntimeHooks_T hooks = {
        .hexPacket = CMD_RuntimeHexPacket,
        .stringLine = CMD_RuntimeStringLine,
        .idleByte = CMD_RuntimeIdleByte,
        .crcError = CMD_RuntimeCrcError,
        .send = CMD_RuntimeSend,
        .milliseconds = CMD_RuntimeMilliseconds,
    };
    // 编译期校验命令层与串口层端口数量一致，防止运行时数组越界
    _Static_assert(CMD_COM_COUNT == COM_COUNT, "Command/UART port count mismatch");
    if (!CMD_RuntimeInit(s_CmdArena, sizeof(s_CmdArena), &hooks))
    {
        Assert_Failed(__FILE__, __LINE__);
        return;
    }
    CMD_HexProcInit();
    CMD_StringProcInit();
    g_CMD.receiveMode |= 0x01;
    CMD_RuntimeGetStats(&g_CMD_RuntimeStats);
}

/* Compatibility entry point; protocol ownership is handled by the C++ runtime. */
/**
 * @brief  兼容旧接口的命令协议数据入口
 * @param  comX 串口编号
 * @param  rxData rxData 数据指针
 * @param  rxDataLength rxDataLength 整数参数
 * @param  strictMode strictMode 整数参数
 * @return 返回状态码，0 表示成功
 */
uint8_t CMD_ProcessDFA(uint8_t comX, uint8_t *rxData, uint16_t rxDataLength, uint8_t strictMode)
{
    uint8_t result = CMD_RuntimeFeed(comX, rxData, rxDataLength, strictMode);
    CMD_RuntimeGetStats(&g_CMD_RuntimeStats);
    return result;
}
