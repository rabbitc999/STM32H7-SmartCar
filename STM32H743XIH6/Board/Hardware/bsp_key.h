#ifndef __BSP_KEY_H
#define __BSP_KEY_H

#include "bsp_system.h"
#include "stm32h7xx_ll_gpio.h"  /* 需包含GPIO相关定义 */

#ifdef __cplusplus
extern "C" {
#endif

/**
  * @brief  KeyVolatge类型定义
  */
typedef enum __KeyVolatge_T KeyVolatge_T;
/**
  * @brief  KeyEvent类型定义
  */
typedef enum __KeyEvent_T KeyEvent_T;
/**
  * @brief  KeyState类型定义
  */
typedef enum __KeyState_T KeyState_T;
/**
  * @brief  KeySM类型定义
  */
typedef struct __KeySM_T KeySM_T;

/* 按键枚举定义 */
/**
  * @brief  按键枚举定义
  */
typedef enum
{
    KEY_MODE,  /* 模式按键 */
    KEY_ENTER, /* 确认按键 */
    KEY_UP,    /* 上方向按键 */
    KEY_DOWN,  /* 下方向按键 */
    KEY_NUMBER /* 按键总数(用于数组边界判断) */
} KeyEnum_T;

/**
  * @brief  按键硬件初始化
  * @return 无返回值
  */
void Key_Init(void);
/**
  * @brief  获取按键电压状态
  * @param  key 按键枚举值
  * @return 返回处理结果
  */
KeyVolatge_T Key_GetVoltage(KeyEnum_T key);
/**
  * @brief  按键状态机处理函数
  * @return 无返回值
  */
void Key_Tick(void);
/**
  * @brief  获取按键状态机指针
  * @param  key 按键枚举值
  * @return 返回处理结果
  */
KeySM_T *Key_GetSm(KeyEnum_T key);
void Key_SetUpCallback(KeyEnum_T key, void (*callback)(void));
void Key_SetDownCallback(KeyEnum_T key, void (*callback)(void));
void Key_SetClickCallback(KeyEnum_T key, void (*callback)(void));
void Key_SetLongCallback(KeyEnum_T key, void (*callback)(void));
void Key_SetDoubleClickCallback(KeyEnum_T key, void (*callback)(void));
void Key_SetRepeatCallback(KeyEnum_T key, void (*callback)(void));
void Key_SetIdleCallback(KeyEnum_T key, void (*callback)(void));
/**
  * @brief  检测按键单击事件
  * @param  key 按键枚举值
  * @return 返回处理结果
  */
uint8_t Key_IsClicked(KeyEnum_T key);
/**
  * @brief  检测按键双击事件
  * @param  key 按键枚举值
  * @return 返回处理结果
  */
uint8_t Key_IsDoubleClicked(KeyEnum_T key);
/**
  * @brief  检测按键长按事件
  * @param  key 按键枚举值
  * @return 返回处理结果
  */
uint8_t Key_IsLongPressed(KeyEnum_T key);
/**
  * @brief  检测按键连击事件
  * @param  key 按键枚举值
  * @return 返回处理结果
  */
uint8_t Key_IsRepeated(KeyEnum_T key);
/**
  * @brief  检测按键特定事件
  * @param  key 按键枚举值
  * @param  event 事件类型
  * @return 返回处理结果
  */
uint8_t Key_HasEvent(KeyEnum_T key, KeyEvent_T event);
/**
  * @brief  检测按键是否具有事件
  * @param  key 按键枚举值
  * @return 返回处理结果
  */
uint8_t Key_IsAction(KeyEnum_T key);
/**
  * @brief  清除按键特定事件
  * @param  key 按键枚举值
  * @param  event 要清除的事件类型
  * @return 无返回值
  */
void Key_ClearEvent(KeyEnum_T key, KeyEvent_T event);
/**
  * @brief  重置按键状态机状态
  * @param  key 按键枚举值
  * @return 无返回值
  */
void Key_ResetState(KeyEnum_T key);
/**
  * @brief  检测任意按键是否具有事件
  * @return 返回处理结果
  */
uint8_t Key_IsAnyKeyPressed(void);
/**
  * @brief  设置按键特定事件
  * @param  key 按键枚举值
  * @param  event 要设置的事件类型
  * @return 无返回值
  */
void Key_SetEvent(KeyEnum_T key, KeyEvent_T event);
/**
  * @brief  清除所有按键事件
  * @return 无返回值
  */
void Key_ClearAll(void);

#ifdef __cplusplus
}
#endif

#endif /* __BSP_KEY_H */