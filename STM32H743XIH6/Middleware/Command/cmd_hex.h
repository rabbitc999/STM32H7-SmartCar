#ifndef __CMD_HEX_H
#define __CMD_HEX_H

#include "cmd_config.h"
#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* HEX数据包声明 */
/**
 * @brief  十六进制协议帧载荷，含命令号与数据区
 */
typedef struct __CmdHexDataPacket_T
{
    uint8_t commandId;
    uint8_t funcId;
    uint8_t *data;
    uint16_t dataLength;
    uint64_t timestampMs;
} CmdHexDataPacket_T;

/* HEX回调函数声明 */
typedef void (*CmdHexCallback_T)(uint16_t comX, CmdHexDataPacket_T *packet);

/**
 * @brief  描述命令十六进制节点的数据结构
 */
typedef struct __CmdHexNode_T
{
    uint8_t commandId;
    CmdHexCallback_T callback;
} CmdHexNode_T;

/**
 * @brief  描述命令十六进制Table的数据结构
 */
typedef struct __CmdHexTable_T
{
    const CmdHexNode_T *table;
    CmdHexCallback_T notFoundCallback;
    uint16_t count;
} CmdHexTable_T;

extern CmdHexTable_T g_CMDHexTable;

/**
 * @brief  发送十六进制数据
 * @param  comX 串口编号
 * @param  packet packet 数据指针
 * @return 无返回值
 */
void CMD_SendHexData(uint16_t comX, CmdHexDataPacket_T *packet);
/**
 * @brief  CMD十六进制Process处理
 * @param  comX 串口编号
 * @param  packet packet 数据指针
 * @return 无返回值
 */
void CMD_HexProcess(uint16_t comX, CmdHexDataPacket_T *packet);
/**
 * @brief  CMD十六进制TransmitOk处理
 * @param  comX 串口编号
 * @param  commandId commandId 整数参数
 * @return 无返回值
 */
void CMD_HexTransmitOk(uint16_t comX, uint8_t commandId);
/**
 * @brief  通过十六进制协议帧上报命令执行错误
 * @param  comX 串口编号
 * @param  commandId commandId 整数参数
 * @param  errorCode 错误码
 * @return 无返回值
 */
void CMD_HexTransmitError(uint16_t comX, uint8_t commandId, uint8_t errorCode);
/**
 * @brief  CMD十六进制Transmit数据处理
 * @param  comX 串口编号
 * @param  packet packet 数据指针
 * @return 无返回值
 */
void CMD_HexTransmitData(uint16_t comX, CmdHexDataPacket_T *packet);
/**
 * @brief  计算CRC32
 * @param  data 数据指针
 * @param  len 长度
 * @return 返回状态码，0 表示成功
 */
uint32_t CMD_CalcCRC32(const uint8_t *data, size_t len);

/**
 * @brief  设置NotFound回调
 * @param  callback 回调函数指针
 * @return 无返回值
 */
void CMD_HexSetNotFoundCallback(CmdHexCallback_T callback);

/* 从数据包中读取特定偏移的数据 */
/**
 * @brief  读取Double
 * @param  packet packet 数据指针
 * @param  offset 偏移地址
 * @return 返回计算得到的浮点结果
 */
double CMD_HexReadDouble(const CmdHexDataPacket_T *packet, uint16_t offset);
/**
 * @brief  读取浮点数
 * @param  packet packet 数据指针
 * @param  offset 偏移地址
 * @return 返回计算得到的浮点结果
 */
float CMD_HexReadFloat(const CmdHexDataPacket_T *packet, uint16_t offset);
/**
 * @brief  读取Int32
 * @param  packet packet 数据指针
 * @param  offset 偏移地址
 * @return 返回状态码，0 表示成功
 */
int32_t CMD_HexReadInt32(const CmdHexDataPacket_T *packet, uint16_t offset);
/**
 * @brief  读取Uint32
 * @param  packet packet 数据指针
 * @param  offset 偏移地址
 * @return 返回状态码，0 表示成功
 */
uint32_t CMD_HexReadUint32(const CmdHexDataPacket_T *packet, uint16_t offset);
/**
 * @brief  读取Int16
 * @param  packet packet 数据指针
 * @param  offset 偏移地址
 * @return 返回状态码，0 表示成功
 */
int16_t CMD_HexReadInt16(const CmdHexDataPacket_T *packet, uint16_t offset);
/**
 * @brief  读取Uint16
 * @param  packet packet 数据指针
 * @param  offset 偏移地址
 * @return 返回状态码，0 表示成功
 */
uint16_t CMD_HexReadUint16(const CmdHexDataPacket_T *packet, uint16_t offset);
/**
 * @brief  读取Int8
 * @param  packet packet 数据指针
 * @param  offset 偏移地址
 * @return 返回状态码，0 表示成功
 */
int8_t CMD_HexReadInt8(const CmdHexDataPacket_T *packet, uint16_t offset);
/**
 * @brief  读取Uint8
 * @param  packet packet 数据指针
 * @param  offset 偏移地址
 * @return 返回状态码，0 表示成功
 */
uint8_t CMD_HexReadUint8(const CmdHexDataPacket_T *packet, uint16_t offset);

/* 向数据包写入特定偏移的数据 */
/**
 * @brief  写入Double
 * @param  packet packet 数据指针
 * @param  offset 偏移地址
 * @param  value 数值
 * @return 无返回值
 */
void CMD_HexWriteDouble(CmdHexDataPacket_T *packet, uint16_t offset, double value);
/**
 * @brief  写入浮点数
 * @param  packet packet 数据指针
 * @param  offset 偏移地址
 * @param  value 数值
 * @return 无返回值
 */
void CMD_HexWriteFloat(CmdHexDataPacket_T *packet, uint16_t offset, float value);
/**
 * @brief  写入Int32
 * @param  packet packet 数据指针
 * @param  offset 偏移地址
 * @param  value 数值
 * @return 无返回值
 */
void CMD_HexWriteInt32(CmdHexDataPacket_T *packet, uint16_t offset, int32_t value);
/**
 * @brief  写入Uint32
 * @param  packet packet 数据指针
 * @param  offset 偏移地址
 * @param  value 数值
 * @return 无返回值
 */
void CMD_HexWriteUint32(CmdHexDataPacket_T *packet, uint16_t offset, uint32_t value);
/**
 * @brief  写入Int16
 * @param  packet packet 数据指针
 * @param  offset 偏移地址
 * @param  value 数值
 * @return 无返回值
 */
void CMD_HexWriteInt16(CmdHexDataPacket_T *packet, uint16_t offset, int16_t value);
/**
 * @brief  写入Uint16
 * @param  packet packet 数据指针
 * @param  offset 偏移地址
 * @param  value 数值
 * @return 无返回值
 */
void CMD_HexWriteUint16(CmdHexDataPacket_T *packet, uint16_t offset, uint16_t value);
/**
 * @brief  写入Int8
 * @param  packet packet 数据指针
 * @param  offset 偏移地址
 * @param  value 数值
 * @return 无返回值
 */
void CMD_HexWriteInt8(CmdHexDataPacket_T *packet, uint16_t offset, int8_t value);
/**
 * @brief  写入Uint8
 * @param  packet packet 数据指针
 * @param  offset 偏移地址
 * @param  value 数值
 * @return 无返回值
 */
void CMD_HexWriteUint8(CmdHexDataPacket_T *packet, uint16_t offset, uint8_t value);

#ifdef __cplusplus
}
#endif

#endif
