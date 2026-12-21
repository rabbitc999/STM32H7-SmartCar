#ifndef LOGGER_H
#define LOGGER_H
#include <stdint.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
/**
 * @brief  描述对数Level的数据结构
 */
typedef enum { LOG_DEBUG, LOG_INFO, LOG_WARN, LOG_ERROR, LOG_OFF } LogLevel_T;
/**
 * @brief  描述对数统计的数据结构
 */
typedef struct
{
    uint32_t queued, peak, written, dropped, truncated, filtered, sinkBusy;
} LogStats_T;
/* snprintf contract: return required length excluding NUL, or negative on error.
 * Callback receives a bounded, NUL terminated message. Never retain its pointers.
 * Set during startup, after Log_Init. NULL restores the configured default.
 * Callback must respect capacity; no recursive logging or blocking operations.
 */
typedef int (*LogFormatter_T)(char *buffer, size_t capacity, uint64_t timestampMs,
                              LogLevel_T level, const char *module, const char *message);
/**
 * @brief  设置格式化器
 * @param  formatter 日志格式化函数
 * @return 无返回值
 */
void Log_SetFormatter(LogFormatter_T formatter);
/* Task context only. Fixed storage; no allocation or waiting. */
/**
 * @brief  初始化对数
 * @return 无返回值
 */
void Log_Init(void);
/**
 * @brief  写入对数
 * @param  level 日志级别
 * @param  module 模块名
 * @param  format 格式化字符串
 * @return 无返回值
 */
void Log_Write(LogLevel_T level, const char *module, const char *format, ...);
/**
 * @brief  轮询对数
 * @return 无返回值
 */
void Log_Poll(void); /* Exactly one consumer. */
/**
 * @brief  设置Level
 * @param  level 日志级别
 * @return 无返回值
 */
void Log_SetLevel(LogLevel_T level);
/**
 * @brief  获取统计
 * @param  stats 统计信息指针
 * @return 无返回值
 */
void Log_GetStats(LogStats_T *stats);
/**
 * @brief  对数命令处理
 * @param  port 端口
 * @param  action 动作字符串
 * @return 返回状态码，0 表示成功
 */
uint8_t Log_Command(uint8_t port, const char *action);
#ifdef __cplusplus
}
#endif
#endif
