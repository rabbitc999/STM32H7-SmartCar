#include "gui_capture.h"
#include "gui_runtime.h"
#include "bsp_lcd.h"
#include "bsp_timer.h"

volatile uint8_t g_GUICaptureState = 0;
uint16_t g_GUICaptureWidth = 0, g_GUICaptureHeight = 0;
uint32_t g_GUICaptureBytes = 0, g_GUICaptureId = 0;
uint64_t g_GUICaptureTimestampMs = 0;

/**
 * @brief  请求捕获一帧 GUI 画面
 * 若已有捕获在进行（状态 1）则直接返回；否则依据 TFT 是否就绪将状态置为 1（待捕获）或 3（无设备）。
 * @retval 无
 */
void GUI_CaptureRequest(void)
{
    if (g_GUICaptureState == 1)
    {
        return;
    }
    g_GUICaptureState = g_LCD.TftFlag ? 1 : 3;
}

/**
 * @brief  执行画面捕获服务，拷贝一份完整显示帧
 * 仅当状态为 1 时处理：从运行时拷贝完整帧到捕获缓冲区，更新宽高、字节数、时间戳与帧序号后进入完成态 2。
 * @note   一帧内一次性拷完，绝不混用不同帧的条带。
 * @retval 无
 */
void GUI_CaptureService(void)
{
    if (g_GUICaptureState != 1)
    {
        return;
    }
    /* Copy a completed display frame; never mix bands from different frames. */
    if (!GUI_RuntimeCopyFrame(GUI_CAPTURE_BUFFER, GUI_CAPTURE_CAPACITY, &g_GUICaptureWidth, &g_GUICaptureHeight))
    {
        return;
    }
    g_GUICaptureBytes = (uint32_t)g_GUICaptureWidth * g_GUICaptureHeight * 2;
    g_GUICaptureTimestampMs = Timer_GetTimestampMs();
    g_GUICaptureId++;
    __DSB();
    g_GUICaptureState = 2;
}
