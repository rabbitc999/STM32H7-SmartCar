#ifndef __MYRTC_H
#define __MYRTC_H

#include <stdint.h>

extern uint16_t SoftRTC_Time[];

void SoftRTC_Tick(void);
void SoftRTC_Init(void);
void SoftRTC_SetTime(void);
void SoftRTC_ReadTime(void);
void SoftRTC_SetTimestamp(uint32_t Timestamp);

#endif
