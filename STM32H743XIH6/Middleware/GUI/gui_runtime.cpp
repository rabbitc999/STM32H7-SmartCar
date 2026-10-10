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
    void init(void *arena, size_t bytes, void *previous, size_t previousBytes)
    {
        memoryPoolInit(&pool, arena, bytes);
        shadow = static_cast<uint8_t *>(previous);
        shadowBytes = previousBytes;
        active = valid = false;
    }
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
void GUI_RuntimeInit(void *a, size_t n, void *s, size_t sn)
{
    runtime.init(a, n, s, sn);
}
void *GUI_RuntimeAllocate(size_t n)
{
    void *p = memoryPoolAllocate(&runtime.pool, n, 8);
    if (!p)
        ++g_GUIAllocationFailures;
    return p;
}
void GUI_RuntimeFree(void *p)
{
    if (p && !memoryPoolRelease(&runtime.pool, p))
        ++g_GUIInvalidFrees;
}
uint32_t GUI_RuntimeCapacity(void)
{
    return runtime.pool.capacity;
}
uint32_t GUI_RuntimeUsed(void)
{
    return runtime.pool.stats.liveBytes;
}
int GUI_RuntimePresent(const void *p, uint16_t w, uint16_t h)
{
    return runtime.present(p, w, h);
}
int GUI_RuntimeService(GUI_BandWriter w)
{
    return runtime.service(w);
}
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
