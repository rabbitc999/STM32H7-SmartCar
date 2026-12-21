/* Newlib I/O uses the same FatFs volume as the existing Keil runtime. */
#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/time.h>
#include "ff.h"
#include "bsp_uart.h"
#include "bsp_timer.h"

static FIL files[8];
static uint8_t used[8];
extern char __heap_start, __heap_end;
/**
 * @brief  newlib 堆分配：从链接脚本提供的堆区线性分配内存
 * @param  increment 堆指针增量，正为分配、负为回收
 * @retval 成功返回原堆指针；越界返回 (void*)-1 并置 errno=ENOMEM
 */
void *_sbrk(int increment)
{
    static char *cursor;
    if (!cursor) cursor = &__heap_start;
    if ((increment > 0 && increment > &__heap_end - cursor) ||
        (increment < 0 && increment < &__heap_start - cursor)) { errno = ENOMEM; return (void *)-1; }
    char *previous = cursor; cursor += increment; return previous;
}
/**
 * @brief  newlib 文件打开：将 FatFs 文件映射到 fd（fd 从 3 开始）
 * @param  path 文件路径
 * @param  flags 打开标志
 * @retval 成功返回文件描述符；失败返回 -1
 */
int _open(const char *path, int flags, ...)
{
    BYTE mode = (flags & O_RDWR) ? FA_READ | FA_WRITE : ((flags & O_WRONLY) ? FA_WRITE : FA_READ);
    if (flags & O_APPEND) mode |= FA_OPEN_APPEND;
    else if (flags & O_TRUNC) mode |= FA_CREATE_ALWAYS;
    else if (flags & O_CREAT) mode |= (flags & O_EXCL) ? FA_CREATE_NEW : FA_OPEN_ALWAYS;
    for (unsigned i = 0; i < 8; i++) if (!used[i]) {
        if (f_open(&files[i], path, mode) != FR_OK) { errno = EIO; return -1; }
        used[i] = 1; return i + 3;
    }
    errno = EMFILE; return -1;
}
/**
 * @brief  由文件描述符取得对应的 FatFs 文件对象
 * @param  fd 文件描述符
 * @retval 有效返回 FIL 指针；无效返回 NULL
 */
static FIL *file(int fd) { return fd >= 3 && fd < 11 && used[fd-3] ? &files[fd-3] : NULL; }
/**
 * @brief  newlib 文件关闭
 * @param  fd 文件描述符
 * @retval 成功返回 0；失败返回 -1
 */
int _close(int fd)
{
    FIL *f = file(fd); if (!f) { errno = EBADF; return -1; }
    FRESULT result = f_close(f); if (result != FR_OK) { errno = EIO; return -1; }
    used[fd-3] = 0; return 0;
}
/**
 * @brief  newlib 写文件：fd 1/2 输出到串口，其余写入 FatFs 文件
 * @param  fd 文件描述符
 * @param  buffer 数据缓冲区
 * @param  count 字节数
 * @retval 实际写入字节数；失败返回 -1
 */
int _write(int fd, const void *buffer, size_t count)
{
    if (fd == 1 || fd == 2) { UART_SendArray(COM1, (uint8_t *)buffer, count); return count; }
    FIL *f = file(fd); UINT written;
    if (!f) { errno = EBADF; return -1; }
    if (f_write(f, buffer, count, &written) != FR_OK) { errno = EIO; return -1; }
    return written;
}
/**
 * @brief  newlib 读文件：fd 0 返回 0，其余从 FatFs 文件读取
 * @param  fd 文件描述符
 * @param  buffer 数据缓冲区
 * @param  count 字节数
 * @retval 实际读取字节数；失败返回 -1
 */
int _read(int fd, void *buffer, size_t count)
{
    if (fd == 0) return 0;
    FIL *f = file(fd); UINT received;
    if (!f) { errno = EBADF; return -1; }
    if (f_read(f, buffer, count, &received) != FR_OK) { errno = EIO; return -1; }
    return received;
}
/**
 * @brief  newlib 文件定位：按 origin 计算绝对偏移并移动读写位置
 * @param  fd 文件描述符
 * @param  offset 相对偏移
 * @param  origin 基准（0 头/1 当前/2 尾）
 * @retval 成功返回新位置；失败返回 -1
 */
long _lseek(int fd, long offset, int origin)
{
    FIL *f = file(fd); if (!f) { errno = EBADF; return -1; }
    int64_t base = origin == 0 ? 0 : origin == 1 ? f_tell(f) : origin == 2 ? f_size(f) : -1;
    int64_t position = base + offset;
    if (base < 0 || position < 0 || position > UINT32_MAX) { errno = EINVAL; return -1; }
    if (f_lseek(f, position) != FR_OK) { errno = EIO; return -1; }
    return f_tell(f);
}
/**
 * @brief  newlib 获取文件状态：标准设备标记为字符设备，普通文件为常规文件
 * @param  fd 文件描述符
 * @param  s 输出 stat 结构
 * @retval 成功返回 0；失败返回 -1
 */
int _fstat(int fd, struct stat *s)
{
    memset(s, 0, sizeof(*s));
    if (fd >= 0 && fd <= 2) { s->st_mode = S_IFCHR; return 0; }
    FIL *f = file(fd); if (!f) { errno = EBADF; return -1; }
    s->st_mode = S_IFREG; s->st_size = f_size(f); return 0;
}
/**
 * @brief  newlib 按路径获取文件信息
 * @param  path 文件路径
 * @param  s 输出 stat 结构
 * @retval 成功返回 0；失败返回 -1
 */
int _stat(const char *path, struct stat *s)
{
    FILINFO info;
    if (f_stat(path, &info) != FR_OK) { errno = ENOENT; return -1; }
    memset(s, 0, sizeof(*s)); s->st_size = info.fsize;
    s->st_mode = (info.fattrib & AM_DIR) ? S_IFDIR : S_IFREG; return 0;
}
/**
 * @brief  判断 fd 是否为交互终端（标准输入/输出/错误）
 * @param  fd 文件描述符
 * @retval 是返回 1；否返回 0
 */
int _isatty(int fd) { return fd >= 0 && fd <= 2; }
/**
 * @brief  newlib 删除文件
 * @param  path 文件路径
 * @retval 成功返回 0；失败返回 -1
 */
int _unlink(const char *path) { if (f_unlink(path) == FR_OK) return 0; errno = EIO; return -1; }
/**
 * @brief  newlib 重命名文件
 * @param  a 原路径
 * @param  b 新路径
 * @retval 成功返回 0；失败返回 -1
 */
int _rename(const char *a, const char *b) { if (f_rename(a,b) == FR_OK) return 0; errno = EIO; return -1; }
/**
 * @brief  newlib 获取时间：以系统毫秒时间戳填充 timeval
 * @param  tv 输出时间结构
 * @param  zone 保留参数
 * @retval 恒返回 0
 */
int _gettimeofday(struct timeval *tv, void *zone)
{
    (void)zone; uint64_t ms = Timer_GetTimestampMs();
    if (tv) { tv->tv_sec = ms / 1000; tv->tv_usec = (ms % 1000) * 1000; } return 0;
}
/**
 * @brief  newlib 获取进程号（裸机固定返回 1）
 * @retval 进程号 1
 */
int _getpid(void) { return 1; }
/**
 * @brief  newlib 发送信号（裸机不支持，恒失败）
 * @param  pid 进程号
 * @param  signal 信号
 * @retval 恒返回 -1 并置 errno=EINVAL
 */
int _kill(int pid, int signal) { (void)pid; (void)signal; errno = EINVAL; return -1; }
/**
 * @brief  newlib 程序退出：关中断并进入低功耗死循环
 * @param  status 退出状态（忽略）
 * @retval 无
 */
void _exit(int status) { (void)status; __disable_irq(); for (;;) { __WFI(); } }
/**
 * @brief  newlib C 初始化钩子（裸机空实现）
 * @retval 无
 */
void _init(void) {}
/**
 * @brief  newlib C 反初始化钩子（裸机空实现）
 * @retval 无
 */
void _fini(void) {}
