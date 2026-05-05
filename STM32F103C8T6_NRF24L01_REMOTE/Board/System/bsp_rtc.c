#include "bsp_system.h"
#include <time.h>

uint16_t SoftRTC_Time[] = { 2026, 1, 16, 0, 0, 0 };  // 年、月、日、时、分、秒
uint32_t TimeCounter = 0;

/**
  * @brief RTC初始化
  */
void SoftRTC_Init(void)
{
	SoftRTC_SetTime();
}

/**
  * @brief RTC设置时间
  */
void SoftRTC_SetTime(void)
{
    struct tm time = { 0 };    // 定义日期时间数据类型
    
    /* 1. 将数组的时间赋值给日期时间结构体 */
    time.tm_year = SoftRTC_Time[0] - 1900;  // 年份（从1900开始）
    time.tm_mon = SoftRTC_Time[1] - 1;      // 月份（0-11）
    time.tm_mday = SoftRTC_Time[2];         // 日
    time.tm_hour = SoftRTC_Time[3];         // 时
    time.tm_min = SoftRTC_Time[4];          // 分
    time.tm_sec = SoftRTC_Time[5];          // 秒
    
    /* 3. 将秒计数器写入RTC的CNT寄存器（LL库版本） */
    TimeCounter = mktime(&time) - 8 * 60 * 60;
}

/**
  * @brief RTC设置时间戳
  * @param Timestamp - 时间戳（秒数）
  */
void SoftRTC_SetTimestamp(uint32_t Timestamp)
{
    TimeCounter = Timestamp - 8 * 60 * 60;
}

/**
  * @brief RTC计时
  * @note 该函数需要在主循环中定期调用（例如每1000ms一次），用于更新时间计数器。
  */
void SoftRTC_Tick(void)
{
    static uint16_t Counter = 0;
    if (Counter++ >= 1000)
    {
        Counter = 0;
        TimeCounter++;
    }
}

/**
  * @brief RTC读取时间
  * @note 该函数用于读取当前时间并更新 SoftRTC_Time 数组。
  */
void SoftRTC_ReadTime(void)
{
    struct tm time = { 0 };    // 定义日期时间数据类型
    
    /* 1. 读取RTC计数器并调整时区（东八区） */
    /* 2. 转换为本地时间 */
    uint32_t unixTime = TimeCounter + 8 * 60 * 60;
    time = *localtime(&unixTime);
    
    /* 3. 将日期时间结构体赋值给数组 */
    SoftRTC_Time[0] = time.tm_year + 1900;  // 年
    SoftRTC_Time[1] = time.tm_mon + 1;      // 月
    SoftRTC_Time[2] = time.tm_mday;         // 日
    SoftRTC_Time[3] = time.tm_hour;         // 时
    SoftRTC_Time[4] = time.tm_min;          // 分
    SoftRTC_Time[5] = time.tm_sec;          // 秒
}
