/********************************** (C) COPYRIGHT *******************************
* File Name          : ch32v30x_it.c
* Author             : WCH
* Version            : V1.0.0
* Date               : 2024/03/06
* Description        : Main Interrupt Service Routines.
*********************************************************************************
* Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
* Attention: This software (modified or not) and binary are used for 
* microcontroller manufactured by Nanjing Qinheng Microelectronics.
*******************************************************************************/
#include "ch32v30x_it.h"
#include "task.h"

/**
 * @brief USART1IRQHandler。
 * @return 无返回值
 */
void USART1_IRQHandler(void)
{
    if(USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
    {
        USART_ClearITPendingBit(USART1, USART_IT_RXNE);
    }
}
/**
 * @brief USART2IRQHandler。
 * @return 无返回值
 */
void USART2_IRQHandler(void)
{
    if(USART_GetITStatus(USART2, USART_IT_RXNE) != RESET)
    {
        USART_ClearITPendingBit(USART2, USART_IT_RXNE);
    }
}
/**
 * @brief USART3IRQHandler。
 * @return 无返回值
 */
void USART3_IRQHandler(void)
{
    if(USART_GetITStatus(USART3, USART_IT_RXNE) != RESET)
    {
        USART_ClearITPendingBit(USART3, USART_IT_RXNE);
    }
}
/**
 * @brief UART4IRQHandler。
 * @return 无返回值
 */
void UART4_IRQHandler (void)
{
    if(USART_GetITStatus(UART4, USART_IT_RXNE) != RESET)
    {
        USART_ClearITPendingBit(UART4, USART_IT_RXNE);
    }
}
/**
 * @brief UART5IRQHandler。
 * @return 无返回值
 */
void UART5_IRQHandler (void)
{
    if(USART_GetITStatus(UART5, USART_IT_RXNE) != RESET)
    {
        USART_ClearITPendingBit(UART5, USART_IT_RXNE); // @suppress("Symbol is not resolved")
    }
}
/**
 * @brief UART6IRQHandler。
 * @return 无返回值
 */
void UART6_IRQHandler (void)
{
    if(USART_GetITStatus(UART6, USART_IT_RXNE) != RESET)
    {
        USART_ClearITPendingBit(UART6, USART_IT_RXNE);
    }
}
/**
 * @brief UART7IRQHandler。
 * @return 无返回值
 */
void UART7_IRQHandler (void)
{
    if(USART_GetITStatus(UART7, USART_IT_RXNE) != RESET)
    {
        USART_ClearITPendingBit(UART7, USART_IT_RXNE);
    }
}
/**
 * @brief UART8IRQHandler。
 * @return 无返回值
 */
void UART8_IRQHandler (void)
{
    if(USART_GetITStatus(UART8, USART_IT_RXNE) != RESET)
    {
        USART_ClearITPendingBit(UART8, USART_IT_RXNE);
    }
}

/**
 * @brief DVPIRQHandler。
 * @return 无返回值
 */
void DVP_IRQHandler(void)
{
    if (DVP->IFR & RB_DVP_IF_FRM_DONE)
    {
        DVP->IFR &= ~RB_DVP_IF_FRM_DONE;
    }
}
/**
 * @brief EXTI0IRQHandler。
 * @return 无返回值
 */
void EXTI0_IRQHandler(void)
{
    if(EXTI_GetITStatus(EXTI_Line0) != RESET)
    {
        EXTI_ClearITPendingBit(EXTI_Line0);
    }
}

/**
 * @brief EXTI1IRQHandler。
 * @return 无返回值
 */
void EXTI1_IRQHandler(void)
{
    if(EXTI_GetITStatus(EXTI_Line1) != RESET)
    {
        EXTI_ClearITPendingBit(EXTI_Line1);
    }
}

/**
 * @brief EXTI2IRQHandler。
 * @return 无返回值
 */
void EXTI2_IRQHandler(void)
{
    if(EXTI_GetITStatus(EXTI_Line2) != RESET)
    {
        EXTI_ClearITPendingBit(EXTI_Line2);
    }
}

/**
 * @brief EXTI3IRQHandler。
 * @return 无返回值
 */
void EXTI3_IRQHandler(void)
{
    if(EXTI_GetITStatus(EXTI_Line3) != RESET)
    {
        EXTI_ClearITPendingBit(EXTI_Line3);
    }
}

/**
 * @brief EXTI4IRQHandler。
 * @return 无返回值
 */
void EXTI4_IRQHandler(void)
{
    if(EXTI_GetITStatus(EXTI_Line4) != RESET)
    {
        EXTI_ClearITPendingBit(EXTI_Line4);
    }
}

/**
 * @brief EXTI95IRQHandler。
 * @return 无返回值
 */
void EXTI9_5_IRQHandler(void)
{
    if(EXTI_GetITStatus(EXTI_Line5) != RESET)
    {
        EXTI_ClearITPendingBit(EXTI_Line5);
    }
    if(EXTI_GetITStatus(EXTI_Line6) != RESET)
    {
        EXTI_ClearITPendingBit(EXTI_Line6);
    }
    if(EXTI_GetITStatus(EXTI_Line7) != RESET)
    {
        EXTI_ClearITPendingBit(EXTI_Line7);
    }
    if(EXTI_GetITStatus(EXTI_Line8) != RESET)
    {
        EXTI_ClearITPendingBit(EXTI_Line8);
    }
    if(EXTI_GetITStatus(EXTI_Line9) != RESET)
    {
        EXTI_ClearITPendingBit(EXTI_Line9);
    }

}

/**
 * @brief EXTI1510IRQHandler。
 * @return 无返回值
 */
void EXTI15_10_IRQHandler(void)
{
    if(EXTI_GetITStatus(EXTI_Line10) != RESET)
    {
        EXTI_ClearITPendingBit(EXTI_Line10);
    }
    if(EXTI_GetITStatus(EXTI_Line11) != RESET)
    {
        EXTI_ClearITPendingBit(EXTI_Line11);

    }
    if(EXTI_GetITStatus(EXTI_Line12) != RESET)
    {
        EXTI_ClearITPendingBit(EXTI_Line12);
    }
    if(EXTI_GetITStatus(EXTI_Line13) != RESET)
    {
        EXTI_ClearITPendingBit(EXTI_Line13);
    }
    if(EXTI_GetITStatus(EXTI_Line14) != RESET)
    {
        EXTI_ClearITPendingBit(EXTI_Line14);
    }
    if(EXTI_GetITStatus(EXTI_Line15) != RESET)
    {
        EXTI_ClearITPendingBit(EXTI_Line15);
    }
}

/**
 * @brief TIM1UPIRQHandler。
 * @return 无返回值
 */
void TIM1_UP_IRQHandler(void)
{
    if(TIM_GetITStatus(TIM1, TIM_IT_Update) != RESET)
    {
        TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
    }
}


/**
 * @brief TIM2IRQHandler。
 * @return 无返回值
 */
void TIM2_IRQHandler(void)
{
    if(TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET)
    {
       TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
    }
}

/**
 * @brief TIM3IRQHandler。
 * @return 无返回值
 */
void TIM3_IRQHandler(void)
{
    if(TIM_GetITStatus(TIM3, TIM_IT_Update) != RESET)
    {
       TIM_ClearITPendingBit(TIM3, TIM_IT_Update);
    }
}

/**
 * @brief TIM4IRQHandler。
 * @return 无返回值
 */
void TIM4_IRQHandler(void)
{
    if(TIM_GetITStatus(TIM4, TIM_IT_Update) != RESET)
    {
       TIM_ClearITPendingBit(TIM4, TIM_IT_Update);
    }
}

/**
 * @brief TIM5IRQHandler。
 * @return 无返回值
 */
void TIM5_IRQHandler(void)
{
    if(TIM_GetITStatus(TIM5, TIM_IT_Update) != RESET)
    {
       TIM_ClearITPendingBit(TIM5, TIM_IT_Update);
    }
}

/**
 * @brief TIM6IRQHandler。
 * @return 无返回值
 */
void TIM6_IRQHandler(void)
{
    if(TIM_GetITStatus(TIM6, TIM_IT_Update) != RESET)
    {
        Task_Tick();
        TIM_ClearITPendingBit(TIM6, TIM_IT_Update);
    }
}

/**
 * @brief TIM7IRQHandler。
 * @return 无返回值
 */
void TIM7_IRQHandler(void)
{
    if(TIM_GetITStatus(TIM7, TIM_IT_Update) != RESET)
    {
       TIM_ClearITPendingBit(TIM7, TIM_IT_Update);
    }
}


/**
 * @brief TIM8UPIRQHandler。
 * @return 无返回值
 */
void TIM8_UP_IRQHandler(void)
{
    if(TIM_GetITStatus(TIM8, TIM_IT_Update) != RESET)
    {
        TIM_ClearITPendingBit(TIM8, TIM_IT_Update);
    }
}

/**
 * @brief TIM9UPIRQHandler。
 * @return 无返回值
 */
void TIM9_UP_IRQHandler(void)
{
    if(TIM_GetITStatus(TIM9, TIM_IT_Update) != RESET)
    {
        TIM_ClearITPendingBit(TIM9, TIM_IT_Update);
    }
}


/**
 * @brief TIM10UPIRQHandler。
 * @return 无返回值
 */
void TIM10_UP_IRQHandler(void)
{
    if(TIM_GetITStatus(TIM10, TIM_IT_Update) != RESET)
    {
        TIM_ClearITPendingBit(TIM10, TIM_IT_Update);
    }
}

/**
 * @brief NMI处理函数。
 * @return 无返回值
 */
void NMI_Handler(void)
{
  while (1)
  {
  }
}

/**
 * @brief HardFault处理函数。
 * @return 无返回值
 */
void HardFault_Handler(void)
{
    uint32_t v_mepc, v_mcause, v_mtval;
    printf("hardfault\n");

    v_mepc = __get_MEPC();
    v_mcause = __get_MCAUSE();
    v_mtval = __get_MTVAL();

    printf("mepc:%08x\n", v_mepc);
    printf("mcause:%08x\n", v_mcause);
    printf("mtval:%08x\n", v_mtval);
    while(1);
}
