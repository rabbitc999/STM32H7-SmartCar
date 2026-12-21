#include "gui_runtime.h"
#include <cassert>
#include <cstring>
#include <cstdint>
#include <cstdio>
alignas(32) static uint8_t arena[65536], shadow[8192], frame[8192], screen[8192];
static unsigned calls;
/**
 * @brief writeBand。
 * @param y 输入参数。
 * @param w 输入参数。
 * @param h 输入参数。
 * @param p 输入参数。
 * @return 函数执行结果。
 */
static int writeBand(uint16_t y, uint16_t w, uint16_t h, const uint8_t *p)
{
    assert(h <= 16);
    ++calls;
    memcpy(screen + size_t(y) * w * 2, p, size_t(w) * h * 2);
    return 1;
}
/**
 * @brief failBand。
 * @param uint16_t 输入参数。
 * @param uint16_t 输入参数。
 * @param uint16_t 输入参数。
 * @return 函数执行结果。
 */
static int failBand(uint16_t, uint16_t, uint16_t, const uint8_t *)
{
    return 0;
}
/**
 * @brief 清空。
 * @return 函数执行结果。
 */
static void flush()
{
    unsigned n = 0;
    while (GUI_RuntimeService(writeBand))
        assert(++n < 100);
}
/**
 * @brief 主流程。
 * @return 函数执行结果。
 */
int main()
{
    GUI_RuntimeInit(arena, sizeof arena, shadow, sizeof shadow);
    for (int cycle = 0; cycle < 1000; cycle++)
    {
        void *a = GUI_RuntimeAllocate(123), *b = GUI_RuntimeAllocate(4096), *c = GUI_RuntimeAllocate(300);
        assert(a && b && c && uintptr_t(a) % 8 == 0);
        memset(a, 42, 123);
        GUI_RuntimeFree(b);
        GUI_RuntimeFree(a);
        GUI_RuntimeFree(c);
        assert(GUI_RuntimeUsed() == 0);
        void *large = GUI_RuntimeAllocate(64000);
        assert(large);
        GUI_RuntimeFree(large);
    }
    void *a = GUI_RuntimeAllocate(60000);
    assert(a);
    assert(!GUI_RuntimeAllocate(60000));
    GUI_RuntimeFree(a);
    assert(g_GUIAllocationFailures == 1);
    GUI_RuntimeFree(a);
    GUI_RuntimeFree(screen);
    assert(g_GUIInvalidFrees == 2);
    assert(!GUI_RuntimePresent(frame, 0, 64));
    assert(!GUI_RuntimePresent(frame, 1000, 1000));
    assert(GUI_RuntimePresent(frame, 64, 64));
    assert(!GUI_RuntimePresent(frame, 64, 64));
    uint16_t w=0, h=0;
    assert(!GUI_RuntimeCopyFrame(screen,sizeof screen,&w,&h));
    flush();
    assert(GUI_RuntimeCopyFrame(screen,sizeof screen,&w,&h) && w==64 && h==64);
    assert(!GUI_RuntimeCopyFrame(screen,10,&w,&h));
    assert(calls == 4 && !memcmp(screen, frame, sizeof frame));
    calls = 0;
    assert(GUI_RuntimePresent(frame, 64, 64));
    flush();
    assert(calls == 0);
    frame[17 * 128 + 3] = 1;
    assert(GUI_RuntimePresent(frame, 64, 64));
    flush();
    assert(calls == 1);
    assert(!memcmp(screen, frame, sizeof frame));
    frame[0] = 4;
    assert(GUI_RuntimePresent(frame, 64, 64));
    assert(!GUI_RuntimeService(failBand));
    assert(g_GUITransferErrors == 1);
    calls = 0;
    assert(GUI_RuntimePresent(frame, 64, 64));
    flush();
    assert(calls == 4);
    calls = 0;
    assert(GUI_RuntimePresent(frame, 63, 63));
    flush();
    assert(calls == 4);
    puts("GUI runtime: 1000 allocator reuse/coalescing cycles, exhaustion, invalid free, dirty bands, partial rows and "
         "transfer recovery passed");
}
