#ifndef __CMD_RUNTIME_H
#define __CMD_RUNTIME_H

#include "cmd_hex.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
    CMD_PROTOCOL_AUTO,
    CMD_PROTOCOL_HEX,
    CMD_PROTOCOL_STRING,
    CMD_PROTOCOL_DISABLED
} CmdProtocol_T;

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

typedef struct
{
    uint32_t capacity, usedBytes, peakBytes, liveBlocks;
    uint32_t allocationFailures, invalidFrees;
    uint32_t hexFrames, stringLines, crcErrors, stringOverflows;
    uint32_t timeouts, reentryRejected, transmitRejected;
} CmdRuntimeStats_T;

/* Foreground cooperative task only. Reset/init must not run inside callbacks. */
uint8_t CMD_RuntimeInit(void *arena, size_t bytes, const CmdRuntimeHooks_T *hooks);
void CMD_RuntimeDeinit(void);
void CMD_RuntimePoll(void);
uint8_t CMD_RuntimeFeed(uint8_t port, const uint8_t *data, size_t bytes, uint8_t strict);
uint8_t CMD_RuntimeSetProtocol(uint8_t port, CmdProtocol_T protocol);
void CMD_RuntimeResetPort(uint8_t port);
uint8_t CMD_RuntimeSendHex(uint16_t port, const CmdHexDataPacket_T *packet, uint64_t timestampMs);
void CMD_RuntimeGetStats(CmdRuntimeStats_T *stats);

#ifdef __cplusplus
}
#endif

#endif
