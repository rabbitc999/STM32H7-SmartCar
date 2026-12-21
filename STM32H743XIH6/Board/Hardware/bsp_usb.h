#ifndef __BSP_USB_H
#define __BSP_USB_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
  * @brief  USB初始化（配置为MSC大容量存储类设备并启动）
  * @return 无返回值
  */
void USB_Init(void);

#ifdef __cplusplus
}
#endif

#endif /* __BSP_USB_H */
