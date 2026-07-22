#ifndef __REMOTE_RemoteGUI_H
#define __REMOTE_RemoteGUI_H

#include <time.h>
#include "bsp_oled.h"
#include "bsp_nrf24l01.h"
#include "car.h"
#include "imu.h"
#include "gui.h"

/* º¯ÊýÉùÃ÷ */
void RemoteGUI_Init(void);
void RemoteGUI_UpdateData(uint8_t *rxPacket);
void RemoteGUI_Display(void);
void RemoteGUI_KeyHandle(void);
void RemoteGUI_ConvertTimestamp(time_t timestamp, struct tm *tmStruct);

void RemoteGUI_DisplayMainScreen(void);
void RemoteGUI_DisplayRemoteScreen(void);

#endif
