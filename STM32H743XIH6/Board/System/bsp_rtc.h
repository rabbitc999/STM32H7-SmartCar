#ifndef __BSP_RTC_H
#define __BSP_RTC_H

#include "bsp_system.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
  * @brief  RtcWeekDays类型定义
  */
typedef enum __RtcWeekDays_T
{
    SUNDAY = 0,
    MONDAY,
    TUESDAY,
    WEDNESDAY,
    THURSDAY,
    FRIDAY,
    SATURDAY
} RtcWeekDays_T;

/**
  * @brief  RtcDateTime类型定义
  */
typedef struct __RtcDateTime_T
{
    int16_t year;
    int8_t month;
    int8_t day;
    int8_t hour;
    int8_t minute;
    int8_t second;
    RtcWeekDays_T weekDay;
} RTC_DateTime_T;

extern RTC_DateTime_T g_RTC_Data;

/**
  * @brief  初始化RTC(实时时钟)模块
  * @return 无返回值
  */
void RTC_Init(void);
/**
  * @brief  设置RTC(实时时钟)的时间和日期（以全局变量g_RTC_Data为数据源）
  * @return 无返回值
  */
void RTC_SetTime(void);
/**
  * @brief  从RTC读取当前时间和日期，并存储到全局变量g_RTC_Data中
  * @return 无返回值
  */
void RTC_ReadTime(void);
/**
  * @brief  根据时间戳设置RTC(实时时钟)的时间和日期
  * @param  timestamp 要设置的时间戳(秒)
  * @return 无返回值
  */
void RTC_SetTimestamp(uint32_t timestamp);
/**
  * @brief  获取当前时间的时间戳(UTC时间)
  * @return 返回处理结果
  */
uint32_t RTC_GetTimestamp(void);

/**
  * @brief  从RTC备份寄存器DR0中读取数据
  * @return 返回处理结果
  */
uint32_t RTC_ReadBKP();
/**
  * @brief  向RTC备份寄存器DR0写入数据
  * @param  number 要写入的数据
  * @return 无返回值
  */
void RTC_WriteBKP(uint32_t number);

#ifdef __cplusplus
}
#endif

#endif
