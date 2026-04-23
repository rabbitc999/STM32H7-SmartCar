#include "bsp_pwr.h"
#include "bsp_rtc.h"

uint32_t s_WaitToPowerDownTime = 30;   // 默认30秒进入待机状态
uint32_t s_RecordTime = 0;             // 事件记录时间

void PWR_RecordTime(void)
{
    s_RecordTime = RTC_GetTimestamp();
}

uint8_t PWR_IsAlarm(void)
{
    if (s_RecordTime < 1751203800) { PWR_RecordTime(); return 0; } // 2026-3-17 16:03:00
    return Timer_GetDiffTick(s_RecordTime, RTC_GetTimestamp()) > s_WaitToPowerDownTime;
}

void PWR_SetPowerDownTime(uint32_t WaitToPowerDownTime)
{
    s_WaitToPowerDownTime = WaitToPowerDownTime;
}
