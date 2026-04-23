#include "gui.h"
#include "car.h"

#include "gui_user_encoder.h"

void StartRemoteDebugOperator(GUI_BaseItem_T *sender);
void StopRemoteDebugOperator(GUI_BaseItem_T *sender);

/**
 * @brief 编码器读取函数(状态机实现)
 * @param sender 菜单项指针
 * @param object 保留参数
 */
uint16_t EncoderView_Function(GUI_FuncItem_T* sender, GUI_MenuParam_T *param)
{
    static int32_t Encoder[ENCODER_COUNT] = { 0 };
    GUI_Device_T *baseUI = param->baseUI;

    /* 首次调用时启动编码器读取 */
    if (param->InitFlag)
    {
        GUI_LCD_SetShowFont(GUI_FONT_TYPE_GB2312_24);
        StopRemoteDebugOperator((GUI_BaseItem_T*)sender);
        
        for (uint8_t i = REMOTE_INDEX_M1; i < REMOTE_MAX_INDEX; i++)
        {
            Encoder[i] = 0;
        }

        GUI_LCD_ShowString(0, 3, "编码器脉冲读取:", GUI_WHITE, GUI_BLACK);

        GUI_LCD_ShowString(0, 33, "编码器A:", GUI_WHITE, GUI_BLACK);
        GUI_LCD_ShowString(0, 63, "编码器B:", GUI_WHITE, GUI_BLACK);
        GUI_LCD_ShowString(0, 93, "编码器C:", GUI_WHITE, GUI_BLACK);
        GUI_LCD_ShowString(0, 123, "编码器D:", GUI_WHITE, GUI_BLACK);

        GUI_LCD_ShowString(0, 423, "确定: 编码器脉冲清零", GUI_WHITE, GUI_BLACK);
        GUI_LCD_ShowString(0, 453, "模式: 退出预览", GUI_WHITE, GUI_BLACK);
        return 0;
    }

    /* 检查退出按键 */
    if (Key_IsAction(KEY_MODE))
    {
        StartRemoteDebugOperator((GUI_BaseItem_T*)sender);
        GUI_ExitPage(baseUI);
        return 0;
    }

    /* 检查进入按键 */
    if (Key_IsAction(KEY_ENTER))
    {
        for (uint8_t i = REMOTE_INDEX_M1; i < REMOTE_MAX_INDEX; i++)
        {
            Encoder[i] = 0;
        }

        return 0;
    }
    
    for (uint8_t i = REMOTE_INDEX_M1; i < REMOTE_MAX_INDEX; i++)
    {
        Encoder[i] += RemoteControl_EncoderGetCount(&g_Car.remote, i);
    }
        
    GUI_LCD_ShowNumber(96, 33, Encoder[ENCODER_A], 5, GUI_YELLOW, GUI_BLACK, TRUE);
    GUI_LCD_ShowNumber(96, 63, Encoder[ENCODER_B], 5, GUI_YELLOW, GUI_BLACK, TRUE);
    GUI_LCD_ShowNumber(96, 93, Encoder[ENCODER_C], 5, GUI_YELLOW, GUI_BLACK, TRUE);
    GUI_LCD_ShowNumber(96, 123, Encoder[ENCODER_D], 5, GUI_YELLOW, GUI_BLACK, TRUE);
    
    return 0;
}