#ifndef __CMD_FILE_TRANSFER_H
#define __CMD_FILE_TRANSFER_H
#include "cmd_hex.h"
#ifdef __cplusplus
extern "C" {
#endif
void CMD_FileTransfer(uint16_t port, CmdHexDataPacket_T *packet);
void CMD_FileTransferPoll(void);
#ifdef __cplusplus
}
#endif
#endif
