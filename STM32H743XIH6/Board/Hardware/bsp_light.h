#ifndef __BSP_LIGHT_H
#define __BSP_LIGHT_H

#include <stdint.h>

#define LIGHT_BACK_LEFT_ID    0
#define LIGHT_BACK_RIGHT_ID   1 

#ifdef __cplusplus
extern "C" {
#endif

/**
  * @brief  初始化调光模块（已改用PCA9685，无需额外初始化）
  * @return 无返回值
  */
void Light_Init(void);
/**
  * @brief  设置灯光亮度（前照灯）
  * @param  brightness 亮度值，范围0-100
  * @return 无返回值
  */
void Light_SetBrightness(uint8_t brightness);
/**
  * @brief  关闭灯光（前照灯）
  * @return 无返回值
  */
void Light_TurnOff(void);

extern uint8_t g_LightBrightness;

#ifdef __cplusplus
}
#endif

#endif /* __BSP_LIGHT_H */
