#ifndef __STM32H7xx_IT_H
#define __STM32H7xx_IT_H

#ifdef __cplusplus
extern "C" {
#endif

/**
  * @brief  NMI不可屏蔽中断处理函数
  * @return 无返回值
  */
void NMI_Handler(void);
/**
  * @brief  HardFaultHandler（HardFault_Handler）
  * @return 无返回值
  */
void HardFault_Handler(void);
/**
  * @brief  存储器管理异常处理函数，发生该异常时进入死循环
  * @return 无返回值
  */
void MemManage_Handler(void);
/**
  * @brief  总线错误异常处理函数，发生该异常时进入死循环
  * @return 无返回值
  */
void BusFault_Handler(void);
/**
  * @brief  用法错误异常处理函数，发生该异常时进入死循环
  * @return 无返回值
  */
void UsageFault_Handler(void);
/**
  * @brief  SVC系统服务调用异常处理函数
  * @return 无返回值
  */
void SVC_Handler(void);
/**
  * @brief  调试监视器异常处理函数
  * @return 无返回值
  */
void DebugMon_Handler(void);
/**
  * @brief  PendSV可挂起服务异常处理函数
  * @return 无返回值
  */
void PendSV_Handler(void);
/**
  * @brief  SysTick滴答定时器中断处理函数
  * @return 无返回值
  */
void SysTick_Handler(void);

#ifdef __cplusplus
}
#endif

#endif /* __STM32H7xx_IT_H */
