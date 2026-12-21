#ifndef __BSP_RETARGET_H
#define __BSP_RETARGET_H

#include "bsp_system.h"

#ifdef __cplusplus
extern "C" {
#endif

/* 标准库 printf 输出使用的串口(与 UART_DEBUG 保持一致) */
#define RETARGET_UART_PORT       UART_DEBUG

/* 使用 MicroLIB 时由应用侧实现 fputc，不使用本重定向 */
#define RETARGET_USE_MICRO_LIB   0

/**
  * @brief  Retarget初始化（Retarget_Init）
  * @return 无返回值
  */
void Retarget_Init(void);

#ifdef __cplusplus
}
#endif

#endif
