#ifndef __KEY_H
#define __KEY_H

#include "bsp_periph.h"
#include <stdint.h>

#include "../../Library/inc/ch32v30x.h"

#define KEY_COUNT            14

#define KEY_REM_UP           0
#define KEY_REM_DOWN         1
#define KEY_REM_MODE         2
#define KEY_REM_ENTER        3
#define KEY_GUI_SEL1         4
#define KEY_GUI_SEL2         5
#define KEY_CAR_MODE         6
#define KEY_CAR_AUTO_FORWARD 7
#define KEY_CAR_NO_BEEP      8
#define KEY_IMU_VAL_SET      9
#define KEY_VAL1_UP          10
#define KEY_VAL1_DOWN        11
#define KEY_VAL2_UP          12
#define KEY_VAL2_DOWN        13

#define KEY_HOLD             0x01
#define KEY_DOWN             0x02
#define KEY_UP               0x04
#define KEY_SINGLE           0x08
#define KEY_DOUBLE           0x10
#define KEY_LONG             0x20
#define KEY_REPEAT           0x40

/**
 * @brief 按键初始化。
 * @return 无返回值
 */
void Key_Init(void);
/**
 * @brief 按键检查。
 * @param n 输入参数。
 * @param Flag 输入参数。
 * @return 函数执行结果。
 */
uint8_t Key_Check(uint8_t n, uint8_t Flag);
/**
 * @brief 按键清除。
 * @param n 输入参数。
 * @return 无返回值
 */
void Key_Clear(uint8_t n);
/**
 * @brief 按键 Tick。
 * @return 无返回值
 */
void Key_Tick(void);

#endif
