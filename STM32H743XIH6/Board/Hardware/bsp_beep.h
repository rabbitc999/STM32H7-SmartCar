#ifndef __BSP_BEEP_H
#define __BSP_BEEP_H

#include "bsp_system.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
  * @brief  初始化蜂鸣器相关的GPIO引脚
  * @return 无返回值
  */
void Beep_Init(void);

/**
  * @brief  发送蜂鸣控制命令
  * @param  onMs 参数说明
  * @param  offMs 参数说明
  * @param  cycles 蜂鸣重复次数
  * @return 无返回值
  */
void Beep_Play(uint32_t onMs, uint32_t offMs, uint32_t cycles);
/**
  * @brief  立即停止蜂鸣
  * @return 无返回值
  */
void Beep_Stop(void);
/**
  * @brief  允许蜂鸣（恢复蜂鸣器输出）
  * @return 无返回值
  */
void Beep_Enable(void);
/**
  * @brief  禁止蜂鸣（蜂鸣器输出恒为低电平）
  * @return 无返回值
  */
void Beep_Disable(void);

/* 蜂鸣器命令结构 */
/**
  * @brief  蜂鸣器命令结构
  */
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
  * @brief  蜂鸣器定时器回调函数（按开/关时间交替控制蜂鸣）
  * @return 无返回值
  */
void Beep_Tick(void);

#ifdef __cplusplus
}
#endif

#endif
