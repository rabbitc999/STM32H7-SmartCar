#ifndef __BSP_BEEP_H
#define __BSP_BEEP_H

#include "bsp_periph.h"
#include <stdint.h>

#include "../../Library/inc/ch32v30x.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Beep初始化。
 * @return 无返回值
 */
void Beep_Init(void);

/**
 * @brief BeepPlay。
 * @param onMs 输入参数。
 * @param offMs 输入参数。
 * @param cycles 输入参数。
 * @return 无返回值
 */
void Beep_Play(uint32_t onMs, uint32_t offMs, uint32_t cycles);
/**
 * @brief Beep停止。
 * @return 无返回值
 */
void Beep_Stop(void);
/**
 * @brief Beep使能。
 * @return 无返回值
 */
void Beep_Enable(void);
/**
 * @brief Beep禁用。
 * @return 无返回值
 */
void Beep_Disable(void);

/* 蜂鸣器命令结构 */
typedef struct Beep_T
{
    uint32_t timer;   /* 蜂鸣时间 */
    uint32_t onTime;  /* 蜂鸣持续时间 (ms) */
    uint32_t offTime; /* 静音持续时间 (ms) */
    uint32_t cycles;  /* 重复次数 */
    uint8_t state;    /* 蜂鸣状态 */
    uint8_t enable;   /* 蜂鸣状态 */
} Beep_T;

/* 声明定时器回调函数 */
/**
 * @brief BeepTick。
 * @return 无返回值
 */
void Beep_Tick(void);

#ifdef __cplusplus
}
#endif

#endif
