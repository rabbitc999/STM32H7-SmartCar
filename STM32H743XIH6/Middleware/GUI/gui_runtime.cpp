#include "gui_runtime.h"
#include "../Allocator/pool.h"
#include <string.h>
/* Pool core adapted from ParseEngine/library/allocator, linked-block mode.
 * No STL, exceptions, RTTI, global new, or dynamic C++ initialization. */
volatile uint32_t g_GUIAllocationFailures, g_GUIInvalidFrees;
volatile uint32_t g_GUITransferBytes, g_GUIDirtyBands, g_GUISkippedBands, g_GUITransferErrors;
namespace
{
class GuiRuntime
{
    public:
    MemoryPool pool;
    uint8_t *shadow;
    size_t shadowBytes;
    const uint8_t *frame;
    uint16_t width, height, row;
    bool active, valid;
    /**
     * @brief  初始化 GUI 运行时：内存池与影子缓冲
     * @param  arena 内存池内存块
     * @param  bytes 内存块字节数
     * @param  previous 影子缓冲区（保存上一帧内容）
     * @param  previousBytes 影子缓冲区字节数
     * @retval 无
     */
    void init(void *arena, size_t bytes, void *previous, size_t previousBytes)
    {
        memoryPoolInit(&pool, arena, bytes);
        shadow = static_cast<uint8_t *>(previous);
        shadowBytes = previousBytes;
        active = valid = false;
    }
    /**
     * @brief  提交一帧新画面供后台传输
     * @note   尺寸变化会使影子缓冲内容失效；仅在空闲时接受新帧。
     * @param  pixels 像素数据（RGB565）
     * @param  w 帧宽
     * @param  h 帧高
     * @retval 1 接受；0 忙碌或参数非法
     */
    int present(const void *pixels, uint16_t w, uint16_t h)
    {
        if (active || !pixels || !shadow || !w || !h || size_t(w) * h * 2 > shadowBytes)
            return 0;
        if (w != width || h != height)
            valid = false;
        frame = static_cast<const uint8_t *>(pixels);
        width = w;
        height = h;
        row = 0;
        active = true;
        return 1;
    }
    /**
     * @brief  分条带传输当前帧：仅发送与影子缓冲相比发生变化的部分
     * @note   每次调用最多传输一个条带后返回，以便其他任务运行；全部完成时返回 0。
     * @param  write 条带写入回调
     * @retval 1 本次传输了一个条带；0 传输完成或未激活
     */
    int service(GUI_BandWriter write)
    {
        if (!active)
            return 0;
        while (row < height)
        {
            const uint16_t rows = height - row < 16 ? height - row : 16;
            const size_t offset = size_t(row) * width * 2, bytes = size_t(rows) * width * 2;
            if (!valid || memcmp(frame + offset, shadow + offset, bytes))
            {
                if (!write || !write(row, width, rows, frame + offset))
                {
                    ++g_GUITransferErrors;
                    valid = false;
                    active = false;
                    return 0;
                }
                memcpy(shadow + offset, frame + offset, bytes);
                g_GUITransferBytes += bytes;
                ++g_GUIDirtyBands;
                row += rows;
                /* Yield after one band, so UART/IMU tasks can run. */
                return 1;
            }
            ++g_GUISkippedBands;
            row += rows;
        }
        valid = true;
        active = false;
        return 0;
    }
};
GuiRuntime runtime{};
} // namespace
extern "C"
{
/**
 * @brief  初始化 GUI 运行时（对外 API）
 * @param  a 内存池内存块
 * @param  n 内存块字节数
 * @param  s 影子缓冲区
 * @param  sn 影子缓冲区字节数
 * @retval 无
 */
void GUI_RuntimeInit(void *a, size_t n, void *s, size_t sn)
{
    runtime.init(a, n, s, sn);
}
/**
 * @brief  从 GUI 内存池分配内存
 * @param  n 字节数
 * @retval 内存指针；失败返回 nullptr 并累计失败次数
 */
void *GUI_RuntimeAllocate(size_t n)
{
    void *p = memoryPoolAllocate(&runtime.pool, n, 8);
    if (!p)
        ++g_GUIAllocationFailures;
    return p;
}
/**
 * @brief  释放 GUI 内存池中的内存
 * @param  p 待释放指针
 * @retval 无
 */
void GUI_RuntimeFree(void *p)
{
    if (p && !memoryPoolRelease(&runtime.pool, p))
        ++g_GUIInvalidFrees;
}
/**
 * @brief  查询 GUI 内存池容量
 * @retval 容量字节数
 */
uint32_t GUI_RuntimeCapacity(void)
{
    return runtime.pool.capacity;
}
/**
 * @brief  查询 GUI 内存池当前使用量
 * @retval 已用字节数
 */
uint32_t GUI_RuntimeUsed(void)
{
    return runtime.pool.stats.liveBytes;
}
/**
 * @brief  提交一帧画面（对外 API）
 * @param  p 像素数据
 * @param  w 帧宽
 * @param  h 帧高
 * @retval 1 接受；0 拒绝
 */
int GUI_RuntimePresent(const void *p, uint16_t w, uint16_t h)
{
    return runtime.present(p, w, h);
}
/**
 * @brief  执行一帧的条带传输（对外 API）
 * @param  w 条带写入回调
 * @retval 1 传输了一个条带；0 完成或未激活
 */
int GUI_RuntimeService(GUI_BandWriter w)
{
    return runtime.service(w);
}
/**
 * @brief  将当前完整帧拷贝一份到捕获缓冲区
 * @note   仅在帧有效且不处于传输中时拷贝，避免混用不同帧。
 * @param  destination 目标缓冲区
 * @param  capacity 目标缓冲区容量
 * @param  width 输出帧宽
 * @param  height 输出帧高
 * @retval 1 成功；0 参数非法或容量不足
 */
int GUI_RuntimeCopyFrame(void *destination, size_t capacity, uint16_t *width, uint16_t *height)
{
    size_t bytes = size_t(runtime.width) * runtime.height * 2;
    if (runtime.active || !runtime.valid || !destination || !width || !height || capacity < bytes)
    {
        return 0;
    }
    memcpy(destination, runtime.shadow, bytes);
    *width = runtime.width;
    *height = runtime.height;
    return 1;
}
}
