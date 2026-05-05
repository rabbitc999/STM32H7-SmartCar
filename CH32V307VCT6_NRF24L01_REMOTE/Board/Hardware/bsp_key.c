#include "bsp_key.h"

#define KEY_PRESSED     1
#define KEY_UNPRESSED   0

#define KEY_TIME_DOUBLE 0
#define KEY_TIME_LONG   1000
#define KEY_TIME_REPEAT 100

uint8_t Key_Flag[KEY_COUNT];

struct __KeyPort
{
    GPIO_TypeDef *GPIO_Port;
    uint16_t GPIO_Pin;
    uint32_t GPIO_Mode;
} Key_Port[KEY_COUNT] = {
    { GPIOA, GPIO_Pin_0, IN_D },   // KEY_REM_UP
    { GPIOE, GPIO_Pin_12, IN_U },  // KEY_REM_DOWN
    { GPIOE, GPIO_Pin_14, IN_U },  // KEY_REM_MODE
    { GPIOE, GPIO_Pin_13, IN_U },  // KEY_REM_ENTER
    { GPIOE, GPIO_Pin_15, IN_U },  // KEY_GUI_SEL1
    { GPIOE, GPIO_Pin_11, IN_U },  // KEY_GUI_SEL2
    { GPIOE, GPIO_Pin_3, IN_U },   // KEY_CAR_MODE
    { GPIOC, GPIO_Pin_13, IN_U },  // KEY_CAR_AUTO_FORWARD
    { GPIOE, GPIO_Pin_6, IN_U },   // KEY_CAR_NO_BEEP
    { GPIOE, GPIO_Pin_5, IN_U },   // KEY_IMU_SET
    { GPIOE, GPIO_Pin_2, IN_U },   // KEY_VAL1_UP
    { GPIOE, GPIO_Pin_4, IN_U },   // KEY_VAL1_DOWN
    { GPIOE, GPIO_Pin_1, IN_U },   // KEY_VAL2_UP
    { GPIOC, GPIO_Pin_0, IN_U }    // KEY_VAL2_DOWN
};

/**
 * @brief 初始化按键GPIO引脚
 * @note 每个引脚配置为上拉输入模式，默认状态为未按下（高电平）。当按键被按下时，GPIO 引脚会被拉低（0），通过读取 GPIO 状态可以判断按键是否被按下。
 */
void Key_Init(void)
{
    for (size_t i = 0; i < KEY_COUNT; i++)
    {
        BSP_GPIO_Init(Key_Port[i].GPIO_Port, Key_Port[i].GPIO_Pin, Key_Port[i].GPIO_Mode);
    }
}

/**
 * @brief 获取指定按键的状态
 * @param n 按键编号（0-11）
 */
uint8_t Key_GetState(uint8_t n)
{
    if (BSP_GPIO_ReadPin(Key_Port[n].GPIO_Port, Key_Port[n].GPIO_Pin) == 0 && (Key_Port[n].GPIO_Mode == IN_U))
    {
        return KEY_PRESSED;
    }
    else if (BSP_GPIO_ReadPin(Key_Port[n].GPIO_Port, Key_Port[n].GPIO_Pin) == 1 && Key_Port[n].GPIO_Mode == IN_D)
    {
        return KEY_PRESSED;
    }
    return KEY_UNPRESSED;
}

/**
 * @brief 检查指定按键的状态标志
 * @param n 按键编号（0-11）
 * @param Flag 要检查的状态标志（KEY_DOWN、KEY_UP、KEY_HOLD、KEY_SINGLE、KEY_DOUBLE、KEY_LONG、KEY_REPEAT）
 * @return 如果指定的状态标志被设置，则返回 1；否则返回 0。如果 Flag 不等于 KEY_HOLD，则在返回 1 后会清除该状态标志。
 */
uint8_t Key_Check(uint8_t n, uint8_t Flag)
{
    if (Key_Flag[n] & Flag)
    {
        if (Flag != KEY_HOLD)
        {
            Key_Flag[n] &= ~Flag;
        }
        return 1;
    }
    return 0;
}

/**
 * @brief 清除指定按键的状态标志
 * @param n 按键编号（0-11）
 */
void Key_Clear(uint8_t n)
{
    Key_Flag[n] = 0;
}

/**
 * @brief 按键状态扫描函数
 * 该函数需要在主循环中定期调用（例如每 20ms一次），以便及时更新按键的状态标志。
 * 函数会扫描所有按键的状态，并根据按键的当前状态和之前的状态来更新 Key_Flag 数组中的状态标志。它还会处理按键的单击、双击、长按和重复按等事件。
 */
void Key_Tick(void)
{
    static uint8_t Count, i;
    static uint8_t CurrState[KEY_COUNT], PrevState[KEY_COUNT];
    static uint8_t S[KEY_COUNT];
    static uint16_t Time[KEY_COUNT];

    for (i = 0; i < KEY_COUNT; i++)
    {
        if (Time[i] > 0)
        {
            Time[i]--;
        }
    }

    Count++;
    if (Count >= 20)
    {
        Count = 0;

        for (i = 0; i < KEY_COUNT; i++)
        {
            PrevState[i] = CurrState[i];
            CurrState[i] = Key_GetState(i);

            if (CurrState[i] == KEY_PRESSED)
            {
                Key_Flag[i] |= KEY_HOLD;
            }
            else
            {
                Key_Flag[i] &= ~KEY_HOLD;
            }

            if (CurrState[i] == KEY_PRESSED && PrevState[i] == KEY_UNPRESSED)
            {
                Key_Flag[i] |= KEY_DOWN;
            }

            if (CurrState[i] == KEY_UNPRESSED && PrevState[i] == KEY_PRESSED)
            {
                Key_Flag[i] |= KEY_UP;
            }

            if (S[i] == 0)
            {
                if (CurrState[i] == KEY_PRESSED)
                {
                    Time[i] = KEY_TIME_LONG;
                    S[i] = 1;
                }
            }
            else if (S[i] == 1)
            {
                if (CurrState[i] == KEY_UNPRESSED)
                {
                    Time[i] = KEY_TIME_DOUBLE;
                    S[i] = 2;
                }
                else if (Time[i] == 0)
                {
                    Time[i] = KEY_TIME_REPEAT;
                    S[i] = 4;
                }
            }
            else if (S[i] == 2)
            {
                if (CurrState[i] == KEY_PRESSED)
                {
                    Key_Flag[i] |= KEY_DOUBLE;
                    S[i] = 3;
                }
                else if (Time[i] == 0)
                {
                    Key_Flag[i] |= KEY_SINGLE;
                    S[i] = 0;
                }
            }
            else if (S[i] == 3)
            {
                if (CurrState[i] == KEY_UNPRESSED)
                {
                    S[i] = 0;
                }
            }
            else if (S[i] == 4)
            {
                if (CurrState[i] == KEY_UNPRESSED)
                {
                    S[i] = 0;
                    Key_Flag[i] |= KEY_LONG;
                }
                else if (Time[i] == 0)
                {
                    Time[i] = KEY_TIME_REPEAT;
                    Key_Flag[i] |= KEY_REPEAT;
                    S[i] = 4;
                }
            }
        }
    }
}
