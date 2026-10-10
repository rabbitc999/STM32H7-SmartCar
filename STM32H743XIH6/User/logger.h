#ifndef LOGGER_H
#define LOGGER_H
#include <stdint.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef enum { LOG_DEBUG, LOG_INFO, LOG_WARN, LOG_ERROR, LOG_OFF } LogLevel_T;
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
void Log_SetFormatter(LogFormatter_T formatter);
/* Task context only. Fixed storage; no allocation or waiting. */
void Log_Init(void);
void Log_Write(LogLevel_T level, const char *module, const char *format, ...);
void Log_Poll(void); /* Exactly one consumer. */
void Log_SetLevel(LogLevel_T level);
void Log_GetStats(LogStats_T *stats);
uint8_t Log_Command(uint8_t port, const char *action);
#ifdef __cplusplus
}
#endif
#endif
