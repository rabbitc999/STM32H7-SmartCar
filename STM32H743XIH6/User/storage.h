#ifndef __STORAGE_H
#define __STORAGE_H
#include <stdint.h>
/**
 * @brief  执行存储模块相关的调试命令
 * @param  port 端口
 * @param  operation operation 字符串指针
 * @param  path 路径字符串
 * @return 返回状态码，0 表示成功
 */
uint8_t Storage_Command(uint8_t port, const char *operation, const char *path);
/**
 * @brief  轮询存储
 * @return 无返回值
 */
void Storage_Poll(void);
#endif
