#include "logger.h"
#include "logger_config.h"
#include "stm32h7xx.h"
extern "C" uint64_t Timer_GetTimestampMs(void);
extern "C" uint8_t Log_PortSend(uint8_t port, const char *data, uint16_t length);
extern "C" void Log_PortReply(uint8_t port, const char *text);
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

/* Bounded queue shared by task producers. Never format inside a critical section. */
namespace
{
constexpr uint32_t QueueSize = 32, LineSize = 224;
struct Record { uint16_t length; char text[LineSize]; };
Record records[QueueSize];
LogStats_T stats;
LogFormatter_T formatter;
uint32_t head, tail;
LogLevel_T threshold = LOG_INFO;
uint8_t outputEnabled, outputPort;
/**
 * @brief  进入临界区：关中断并返回此前中断状态
 * @retval 进入前的 PRIMASK 状态，供 Unlock 恢复
 */
uint32_t Lock(void) { uint32_t state = __get_PRIMASK(); __disable_irq(); return state; }
/**
 * @brief  退出临界区：恢复此前保存的中断状态
 * @param  state 由 Lock 返回的 PRIMASK 状态
 * @retval 无
 */
void Unlock(uint32_t state) { __set_PRIMASK(state); }
}
/**
 * @brief  初始化日志模块：清空统计、队列与配置
 * @retval 无
 */
extern "C" void Log_Init(void)
{
    uint32_t state = Lock();
    memset(&stats, 0, sizeof(stats)); head = tail = 0;
    threshold = LOG_INFO; outputEnabled = 0; outputPort = 0; formatter = nullptr;
    Unlock(state);
}
/**
 * @brief  设置日志时间戳格式化回调
 * @param  value 格式化回调
 * @retval 无
 */
extern "C" void Log_SetFormatter(LogFormatter_T value)
{
    uint32_t state = Lock(); formatter = value; Unlock(state);
}
/**
 * @brief  设置日志输出级别门限
 * @param  level 日志级别
 * @retval 无
 */
extern "C" void Log_SetLevel(LogLevel_T level)
{
    if ((unsigned)level > LOG_OFF) return;
    uint32_t state = Lock(); threshold = level; Unlock(state);
}
/**
 * @brief  读取日志统计信息
 * @param  stats 输出统计结构
 * @retval 无
 */
extern "C" void Log_GetStats(LogStats_T *result)
{
    if (!result) return;
    uint32_t state = Lock(); *result = stats; Unlock(state);
}
/**
 * @brief  写入一条日志（按级别过滤后入队）
 * @param  level 日志级别
 * @param  fmt 格式串
 * @param  ... 可变参数
 * @retval 无
 */
extern "C" void Log_Write(LogLevel_T level, const char *module, const char *format, ...)
{
    if (__get_IPSR() || !format || (unsigned)level >= LOG_OFF) return;
    uint32_t state = Lock();
    if (level < threshold) { ++stats.filtered; Unlock(state); return; }
    LogFormatter_T render = formatter;
    Unlock(state);
    Record item = {};
    const uint64_t ms = Timer_GetTimestampMs();
    char message[LineSize] = {};
    va_list args; va_start(args, format);
    int messageCount = vsnprintf(message, sizeof(message), format, args);
    va_end(args);
    if (messageCount < 0) return;
    const char *tag = module ? module : "APP";
    const size_t capacity = LineSize - 2; /* Reserve CRLF; snprintf reserves NUL. */
    int count = render ? render(item.text, capacity, ms, level, tag, message)
                       : snprintf(item.text, capacity, LOG_DEFAULT_FORMAT,
                                  (unsigned long long)ms, "DIWE"[level], tag, message);
    if (count < 0) return;
    uint32_t used = (uint32_t)count;
    bool truncated = (uint32_t)messageCount >= sizeof(message) || used >= capacity;
    if (used >= capacity) used = capacity - 1;
    /* Keep each record on one line, including custom formatter output. */
    for (uint32_t i = 0; i < used; ++i)
        if (item.text[i] == '\r' || item.text[i] == '\n') item.text[i] = ' ';
    item.text[used++] = '\r'; item.text[used++] = '\n'; item.length = used;
    state = Lock();
    if (truncated) ++stats.truncated;
    if (stats.queued == QueueSize) { ++stats.dropped; Unlock(state); return; }
    records[head] = item; head = (head + 1) % QueueSize;
    ++stats.queued; ++stats.written;
    if (stats.queued > stats.peak) stats.peak = stats.queued;
    Unlock(state);
}
/**
 * @brief  轮询日志队列，将待发送记录输出到端口
 * @retval 无
 */
extern "C" void Log_Poll(void)
{
    /* At most two records per call; never wait for DMA or FIFO space. */
    for (unsigned i = 0; i < 2; ++i)
    {
        Record item;
        uint32_t state = Lock();
        if (!outputEnabled || !stats.queued) { Unlock(state); return; }
        item = records[tail]; uint8_t port = outputPort;
        Unlock(state);
        if (!Log_PortSend(port, item.text, item.length))
        {
            state = Lock(); ++stats.sinkBusy; Unlock(state); return;
        }
        state = Lock(); tail = (tail + 1) % QueueSize; --stats.queued; Unlock(state);
    }
}
/**
 * @brief  处理日志相关命令
 * @param  argc 参数个数
 * @param  argv 参数数组
 * @retval 无
 */
extern "C" uint8_t Log_Command(uint8_t port, const char *action)
{
    if (!action) return 0;
    if (!strcmp(action, "on") || !strcmp(action, "off"))
    {
        uint32_t state = Lock(); outputPort = port; outputEnabled = !strcmp(action, "on"); Unlock(state);
        Log_PortReply(port, outputEnabled ? "LOG output=on\r\n" : "LOG output=off\r\n"); return 1;
    }
    const char *levels[] = { "debug", "info", "warn", "error", "quiet" };
    for (unsigned i = 0; i < 5; ++i)
        if (!strcmp(action, levels[i])) { Log_SetLevel((LogLevel_T)i); return 1; }
    if (!strcmp(action, "test")) { Log_Write(LOG_INFO, "TEST", "logger ready"); return 1; }
    if (!strcmp(action, "status"))
    {
        LogStats_T s; Log_GetStats(&s);
        char text[224];
        snprintf(text, sizeof(text), "LOG queued=%lu peak=%lu written=%lu dropped=%lu truncated=%lu filtered=%lu busy=%lu\r\n",
                    (unsigned long)s.queued, (unsigned long)s.peak, (unsigned long)s.written,
                    (unsigned long)s.dropped, (unsigned long)s.truncated,
                    (unsigned long)s.filtered, (unsigned long)s.sinkBusy);
        Log_PortReply(port, text); return 1;
    }
    return 0;
}
