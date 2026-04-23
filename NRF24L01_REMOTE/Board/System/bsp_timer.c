#include "bsp_system.h"

TIM_HandleTypeDef htim1;

/**
  * @brief  TIM1 初始化函数
  * @note 该函数配置 TIM1 以产生周期性中断，定时器时钟频率为 72MHz，预分频器为 72-1，计数模式为向上计数，自动重装载值为 1000-1，这样 TIM1 将每 1ms 产生一次更新事件（中断）。函数还配置了 NVIC 中断优先级和使能 TIM1 更新中断。
  */
void Timer_Init(void)
{
    TIM_ClockConfigTypeDef sClockSourceConfig = {0};
    TIM_MasterConfigTypeDef sMasterConfig = {0};
    
    /* 1. 使能 TIM1 时钟 */
    __HAL_RCC_TIM1_CLK_ENABLE();
    
    /* 2. 配置 TIM1 时基参数 */
    htim1.Instance = TIM1;
    htim1.Init.Prescaler = 72 - 1;          // 预分频器
    htim1.Init.CounterMode = TIM_COUNTERMODE_UP;  // 向上计数模式
    htim1.Init.Period = 1000 - 1;           // 自动重装载值
    htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;  // 时钟分频
    htim1.Init.RepetitionCounter = 0;       // 重复计数器
    htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;  // 自动重载预装载
    
    if (HAL_TIM_Base_Init(&htim1) != HAL_OK)
    {
        Assert_Failed(__FILE__, __LINE__);
    }
    
    /* 3. 配置时钟源（使用内部时钟）*/
    sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
    if (HAL_TIM_ConfigClockSource(&htim1, &sClockSourceConfig) != HAL_OK)
    {
        Assert_Failed(__FILE__, __LINE__);
    }
    
    /* 4. 配置主模式（可选）*/
    sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
    sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
    {
        Assert_Failed(__FILE__, __LINE__);
    }
    
    /* 5. 使能更新中断 */
    HAL_TIM_Base_Start_IT(&htim1);
    
    /* 6. 配置 NVIC（优先级分组和中断通道）*/
    HAL_NVIC_SetPriorityGrouping(NVIC_PRIORITYGROUP_2);
    HAL_NVIC_SetPriority(TIM1_UP_TIM10_IRQn, 2, 1);  // 注意：HAL 库中 TIM1_UP 和 TIM10 共享中断
    HAL_NVIC_EnableIRQ(TIM1_UP_TIM10_IRQn);
}

/*
void TIM1_UP_IRQHandler(void)
{
    if (LL_TIM_IsActiveFlag_UPDATE(TIM1))
    {
		// 用户代码
        LL_TIM_ClearFlag_UPDATE(TIM1);
    }
}
*/
