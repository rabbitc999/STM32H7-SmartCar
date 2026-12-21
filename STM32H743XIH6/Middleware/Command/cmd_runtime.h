#ifndef __CMD_RUNTIME_H
#define __CMD_RUNTIME_H

#include "cmd_hex.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief  描述命令Protocol的数据结构
 */
typedef enum
{
    CMD_PROTOCOL_AUTO,
    CMD_PROTOCOL_HEX,
    CMD_PROTOCOL_STRING,
    CMD_PROTOCOL_DISABLED
} CmdProtocol_T;

/**
 * @brief  命令运行时与底层串口、时钟交互的回调集合
 */
typedef struct
{
    void *context;
    void (*hexPacket)(void *, uint8_t, CmdHexDataPacket_T *);
    void (*stringLine)(void *, uint8_t, char *, uint16_t);
    void (*idleByte)(void *, uint8_t, uint8_t);
    void (*crcError)(void *, uint8_t, uint8_t, uint32_t, uint32_t);
    /* Must synchronously copy all bytes, or reject without sending any. */
    uint8_t (*send)(void *, uint16_t, const uint8_t *, uint16_t);
    uint32_t (*milliseconds)(void *);
} CmdRuntimeHooks_T;

/**
 * @brief  命令运行时收发与错误统计
 */
typedef struct
{
    uint32_t capacity, usedBytes, peakBytes, liveBlocks;
    uint32_t allocationFailures, invalidFrees;
    uint32_t hexFrames, stringLines, crcErrors, stringOverflows;
    uint32_t timeouts, reentryRejected, transmitRejected;
} CmdRuntimeStats_T;

/* Foreground cooperative task only. Reset/init must not run inside callbacks. */
/**
 * @brief  初始化CMDRuntime
 * @param  arena arena 数据指针
 * @param  bytes bytes 整数参数
 * @param  hooks hooks 数据指针
 * @return 返回状态码，0 表示成功
 */
uint8_t CMD_RuntimeInit(void *arena, size_t bytes, const CmdRuntimeHooks_T *hooks);
/**
 * @brief  反初始化CMDRuntime
 * @return 无返回值
 */
void CMD_RuntimeDeinit(void);
/**
 * @brief  轮询CMDRuntime
 * @return 无返回值
 */
void CMD_RuntimePoll(void);
/**
 * @brief  喂入CMDRuntime
 * @param  port 端口
 * @param  data 数据指针
 * @param  bytes bytes 整数参数
 * @param  strict strict 整数参数
 * @return 返回状态码，0 表示成功
 */
uint8_t CMD_RuntimeFeed(uint8_t port, const uint8_t *data, size_t bytes, uint8_t strict);
/**
 * @brief  设置Protocol
 * @param  port 端口
 * @param  protocol protocol 输入参数
 * @return 返回状态码，0 表示成功
 */
uint8_t CMD_RuntimeSetProtocol(uint8_t port, CmdProtocol_T protocol);
/**
 * @brief  复位端口
 * @param  port 端口
 * @return 无返回值
 */
void CMD_RuntimeResetPort(uint8_t port);
/**
 * @brief  发送十六进制
 * @param  port 端口
 * @param  packet packet 数据指针
 * @param  timestampMs timestampMs 整数参数
 * @return 返回状态码，0 表示成功
 */
uint8_t CMD_RuntimeSendHex(uint16_t port, const CmdHexDataPacket_T *packet, uint64_t timestampMs);
/**
 * @brief  获取统计
 * @param  stats 统计信息指针
 * @return 无返回值
 */
void CMD_RuntimeGetStats(CmdRuntimeStats_T *stats);

#ifdef __cplusplus
}
#endif

#endif
