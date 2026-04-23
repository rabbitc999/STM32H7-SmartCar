#ifndef __CMD_HEX_H
#define __CMD_HEX_H

#include "cmd.h"

#ifdef __cplusplus
extern "C" {
#endif

/* 状态机接收状态定义 */
typedef enum tagCmdState_T
{
    CMD_STATE_HEX_IDLE,
    CMD_STATE_HEX_START,
    CMD_STATE_HEX_CMD_ID,
    CMD_STATE_HEX_FUNC_ID,
    CMD_STATE_HEX_LEN_H,
    CMD_STATE_HEX_LEN_L,
    CMD_STATE_HEX_DATA,
    CMD_STATE_HEX_CRC_1,
    CMD_STATE_HEX_CRC_2,
    CMD_STATE_HEX_CRC_3,
    CMD_STATE_HEX_CRC_4,
    CMD_STATE_HEX_RECEIVE,
    CMD_STATE_HEX_END_1,
    CMD_STATE_HEX_END_2,
    CMD_STATE_STR_RECEIVE,
} CmdState_T;

/* HEX数据包声明 */
typedef struct tagCmdHexDataPacket_T
{
    uint8_t commandId;
    uint8_t funcId;
    uint8_t *data;
    uint16_t dataLength;
} CmdHexDataPacket_T;

/* HEX回调函数声明 */
typedef void (*CmdHexCallback_T)(uint16_t comX, CmdHexDataPacket_T *packet);

typedef struct tagCmdHexNode_T
{
    uint8_t commandId;
    CmdHexCallback_T callback;
} CmdHexNode_T;

typedef struct tagCmdHexTable_T
{
    const CmdHexNode_T *table;
    CmdHexCallback_T notFoundCallback;
    uint16_t count;
} CmdHexTable_T;

extern CmdHexTable_T g_CMDHexTable;

void CMD_SendHexData(uint16_t comX, CmdHexDataPacket_T *packet);
void CMD_HexProcess(uint16_t comX, CmdHexDataPacket_T *packet);
void CMD_HexTransmitOk(uint16_t comX, uint8_t commandId);
void CMD_HexTransmitError(uint16_t comX, uint8_t commandId, uint8_t errorCode);
void CMD_HexTransmitData(uint16_t comX, CmdHexDataPacket_T *packet);
uint8_t CMD_ProcessDFA(uint8_t comX, uint8_t *rxData, uint16_t rxDataLength, uint8_t strictMode);
uint32_t CMD_CalcCRC32(const uint8_t *data, size_t len);

void CMD_HexSetNotFoundCallback(CmdHexCallback_T callback);

/* 从数据包中读取特定偏移的数据 */
double CMD_HexReadDouble(const CmdHexDataPacket_T *packet, uint16_t offset);
float CMD_HexReadFloat(const CmdHexDataPacket_T *packet, uint16_t offset);
int32_t CMD_HexReadInt32(const CmdHexDataPacket_T *packet, uint16_t offset);
uint32_t CMD_HexReadUint32(const CmdHexDataPacket_T *packet, uint16_t offset);
int16_t CMD_HexReadInt16(const CmdHexDataPacket_T *packet, uint16_t offset);
uint16_t CMD_HexReadUint16(const CmdHexDataPacket_T *packet, uint16_t offset);
int8_t CMD_HexReadInt8(const CmdHexDataPacket_T *packet, uint16_t offset);
uint8_t CMD_HexReadUint8(const CmdHexDataPacket_T *packet, uint16_t offset);

/* 向数据包写入特定偏移的数据 */
void CMD_HexWriteDouble(CmdHexDataPacket_T *packet, uint16_t offset, double value);
void CMD_HexWriteFloat(CmdHexDataPacket_T *packet, uint16_t offset, float value);
void CMD_HexWriteInt32(CmdHexDataPacket_T *packet, uint16_t offset, int32_t value);
void CMD_HexWriteUint32(CmdHexDataPacket_T *packet, uint16_t offset, uint32_t value);
void CMD_HexWriteInt16(CmdHexDataPacket_T *packet, uint16_t offset, int16_t value);
void CMD_HexWriteUint16(CmdHexDataPacket_T *packet, uint16_t offset, uint16_t value);
void CMD_HexWriteInt8(CmdHexDataPacket_T *packet, uint16_t offset, int8_t value);
void CMD_HexWriteUint8(CmdHexDataPacket_T *packet, uint16_t offset, uint8_t value);

#ifdef __cplusplus
}
#endif

#endif
