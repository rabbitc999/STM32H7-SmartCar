#include "bsp_pwr.h"
#include "bsp_rtc.h"

uint32_t s_WaitToPowerDownTime = 30;   // 默认30秒进入待机状态
uint32_t s_RecordTime = 0;             // 事件记录时间

/**
  * @brief  记录当前时间戳，作为进入待机状态的计时起点
  */
void PWR_RecordTime(void)
{
    s_RecordTime = RTC_GetTimestamp();
}

/**
  * @brief  判断是否已超过设定的等待时间需要进入待机状态
  * @retval 1-距离上次记录时间已超过等待时间，需进入待机；0-未超时
  * @note   首次调用或RTC时间无效时仅记录时间并返回0
  */
uint8_t PWR_IsAlarm(void)
{
    static uint8_t s_FirstInFlag = 0;
    if (!s_FirstInFlag || RTC_GetTimestamp() < s_RecordTime || s_RecordTime < 1751203800) // 2026-3-17 16:03:00
    {
        PWR_RecordTime();
        s_FirstInFlag = 1;
        return 0;
    }
    return Timer_GetDiffTick(s_RecordTime, RTC_GetTimestamp()) > s_WaitToPowerDownTime;
}

/**
  * @brief  设置进入待机状态前的等待时间
  * @param  WaitToPowerDownTime 等待时间（单位：秒）
  */
void PWR_SetPowerDownTime(uint32_t WaitToPowerDownTime)
{
    s_WaitToPowerDownTime = WaitToPowerDownTime;
}
