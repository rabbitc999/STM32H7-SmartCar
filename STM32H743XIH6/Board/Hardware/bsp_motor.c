#include "bsp_motor.h"
#include "bsp_periph.h"

/* 电机引脚配置宏 */
#define MOTOR_TIM          TIM8
#define MOTOR_TIM_AF       GPIO_AF3_TIM8 /* 复用功能 */

/* 电机独立PWM通道/引脚配置宏 */
#define MOTOR_A_PWM_CHANNEL TIM_CHANNEL_1
#define MOTOR_A_PWM_PORT    GPIOB
#define MOTOR_A_PWM_PIN     GPIO_PIN_1

#define MOTOR_B_PWM_CHANNEL TIM_CHANNEL_2
#define MOTOR_B_PWM_PORT    GPIOC
#define MOTOR_B_PWM_PIN     GPIO_PIN_6

#define MOTOR_C_PWM_CHANNEL TIM_CHANNEL_3
#define MOTOR_C_PWM_PORT    GPIOC
#define MOTOR_C_PWM_PIN     GPIO_PIN_7

#define MOTOR_D_PWM_CHANNEL TIM_CHANNEL_4
#define MOTOR_D_PWM_PORT    GPIOI
#define MOTOR_D_PWM_PIN     GPIO_PIN_2

/* 电机方向控制引脚宏 */
#define MOTOR_A_DIR_PORT    GPIOB
#define MOTOR_A_DIR_PIN     GPIO_PIN_0
#define MOTOR_B_DIR_PORT    GPIOC
#define MOTOR_B_DIR_PIN     GPIO_PIN_5
#define MOTOR_C_DIR_PORT    GPIOA
#define MOTOR_C_DIR_PIN     GPIO_PIN_4
#define MOTOR_D_DIR_PORT    GPIOA
#define MOTOR_D_DIR_PIN     GPIO_PIN_3

/* 定时器句柄结构体 */
static TIM_HandleTypeDef s_TimMotorHandle;

/**
 * @brief 初始化直流电机相关的GPIO和定时器
 */
void Motor_Init(void)
{
    /* 开启相关外设时钟 */
    BSP_TIM_ClkEnable(MOTOR_TIM);

    TIM_ClockConfigTypeDef sClockSourceConfig = { 0 };
    TIM_OC_InitTypeDef sConfigOC = { 0 };

    /* 配置GPIO控制引脚(用于电机方向或电机使能控制) */
    BSP_GPIO_Init(MOTOR_A_DIR_PORT, MOTOR_A_DIR_PIN, OUT_PP);
    BSP_GPIO_Init(MOTOR_B_DIR_PORT, MOTOR_B_DIR_PIN, OUT_PP);
    BSP_GPIO_Init(MOTOR_C_DIR_PORT, MOTOR_C_DIR_PIN, OUT_PP);
    BSP_GPIO_Init(MOTOR_D_DIR_PORT, MOTOR_D_DIR_PIN, OUT_PP);

    /* PWM输出引脚配置 */
    BSP_GPIO_InitEx(MOTOR_A_PWM_PORT, MOTOR_A_PWM_PIN, OUT_AF_PP, MOTOR_TIM_AF);
    BSP_GPIO_InitEx(MOTOR_B_PWM_PORT, MOTOR_B_PWM_PIN, OUT_AF_PP, MOTOR_TIM_AF);
    BSP_GPIO_InitEx(MOTOR_C_PWM_PORT, MOTOR_C_PWM_PIN, OUT_AF_PP, MOTOR_TIM_AF);
    BSP_GPIO_InitEx(MOTOR_D_PWM_PORT, MOTOR_D_PWM_PIN, OUT_AF_PP, MOTOR_TIM_AF);

    /* 定时器配置 */
    s_TimMotorHandle.Instance = MOTOR_TIM;
    s_TimMotorHandle.Init.Prescaler = 48 - 1;
    s_TimMotorHandle.Init.CounterMode = TIM_COUNTERMODE_UP;
    s_TimMotorHandle.Init.Period = 1000 - 1;
    s_TimMotorHandle.Init.RepetitionCounter = 0;
    s_TimMotorHandle.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    s_TimMotorHandle.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
    s_TimMotorHandle.Init.CounterMode = TIM_COUNTERMODE_UP;
    if (HAL_TIM_Base_Init(&s_TimMotorHandle) != HAL_OK)
    {
        Assert_Failed(__FILE__, __LINE__);
    }

    /* 定时器时钟源配置 */
    sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
    HAL_TIM_ConfigClockSource(&s_TimMotorHandle, &sClockSourceConfig);
    if (HAL_TIM_PWM_Init(&s_TimMotorHandle) != HAL_OK)
    {
        Assert_Failed(__FILE__, __LINE__);
    }

    /* 定时器输出比较配置 */
    sConfigOC.OCMode = TIM_OCMODE_PWM1;
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
    sConfigOC.OCIdleState = TIM_OCNIDLESTATE_RESET;
    sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
    sConfigOC.Pulse = 0;
    
    if (HAL_TIM_PWM_ConfigChannel(&s_TimMotorHandle, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
    {
        Assert_Failed(__FILE__, __LINE__);
    }
    if (HAL_TIM_PWM_ConfigChannel(&s_TimMotorHandle, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
    {
        Assert_Failed(__FILE__, __LINE__);
    }
    if (HAL_TIM_PWM_ConfigChannel(&s_TimMotorHandle, &sConfigOC, TIM_CHANNEL_3) != HAL_OK)
    {
        Assert_Failed(__FILE__, __LINE__);
    }
    if (HAL_TIM_PWM_ConfigChannel(&s_TimMotorHandle, &sConfigOC, TIM_CHANNEL_4) != HAL_OK)
    {
        Assert_Failed(__FILE__, __LINE__);
    }

    /* 使能PWM输出 */
    if (HAL_TIM_PWM_Start(&s_TimMotorHandle, TIM_CHANNEL_1) != HAL_OK)
    {
        Assert_Failed(__FILE__, __LINE__);
    }
    if (HAL_TIM_PWM_Start(&s_TimMotorHandle, TIM_CHANNEL_2) != HAL_OK)
    {
        Assert_Failed(__FILE__, __LINE__);
    }
    if (HAL_TIMEx_PWMN_Start(&s_TimMotorHandle, TIM_CHANNEL_3) != HAL_OK)
    {
        Assert_Failed(__FILE__, __LINE__);
    }
    if (HAL_TIM_PWM_Start(&s_TimMotorHandle, TIM_CHANNEL_4) != HAL_OK)
    {
        Assert_Failed(__FILE__, __LINE__);
    }
}

#define ABS(x) ((x) > 0 ? (x) : -(x))

/**
 * @brief 设置电机的PWM值
 * @param index 电机索引
 * @param pwm PWM值，范围为-1000到1000
 */
void Motor_SetPWM(MotorSelect_T index, int16_t pwm)
{
    switch (index)
    {
    case MOTOR_A:
    {
        BSP_GPIO_WritePin(MOTOR_A_DIR_PORT, MOTOR_A_DIR_PIN, pwm < 0);
        MOTOR_TIM->CCR1 = ABS(pwm);
        break;
    }
    case MOTOR_B:
    {
        BSP_GPIO_WritePin(MOTOR_B_DIR_PORT, MOTOR_B_DIR_PIN, pwm < 0);
        MOTOR_TIM->CCR2 = ABS(pwm);
        break;
    }
    case MOTOR_C:
    {
        BSP_GPIO_WritePin(MOTOR_C_DIR_PORT, MOTOR_C_DIR_PIN, pwm < 0);
        MOTOR_TIM->CCR3 = ABS(pwm);
        break;
    }
    case MOTOR_D:
    {
        BSP_GPIO_WritePin(MOTOR_D_DIR_PORT, MOTOR_D_DIR_PIN, pwm < 0);
        MOTOR_TIM->CCR4 = ABS(pwm);
        break;
    }
    default:
        break;
    }
}

/**
 * @brief 停止所有直流电机
 */
void Motor_Stop(void)
{
    Motor_SetPWM(MOTOR_A, 0);
    Motor_SetPWM(MOTOR_B, 0);
    Motor_SetPWM(MOTOR_C, 0);
    Motor_SetPWM(MOTOR_D, 0);
}
