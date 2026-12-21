#ifndef __CMD_FILE_TRANSFER_H
#define __CMD_FILE_TRANSFER_H
#include "cmd_hex.h"
#ifdef __cplusplus
extern "C" {
#endif
/**
 * @brief  CMD文件传输处理
 * @param  port 端口
 * @param  packet packet 数据指针
 * @return 无返回值
 */
void CMD_FileTransfer(uint16_t port, CmdHexDataPacket_T *packet);
/**
 * @brief  轮询CMD文件传输
 * @return 无返回值
 */
void CMD_FileTransferPoll(void);
#ifdef __cplusplus
}
#endif
#endif
