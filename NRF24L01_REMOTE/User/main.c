#include "bsp_system.h"
#include "gui.h"

#define AD_DEAD			100

uint16_t AD_LH, AD_LV, AD_RH, AD_RV;
int8_t LH, LV, RH, RV;
uint8_t KEY0, KEY1;
uint8_t KeyNum;
uint8_t SendFlag;
uint8_t Flag;
uint8_t Mode = 0;

int8_t DataProcess(uint16_t ADValue);

int main(void)
{
    Board_Init();
	
	while (1)
	{
        /* 接收NRF24L01数据 */
        if (NRF24L01_Receive() == 1) {
            GUI_UpdateData(NRF24L01_RxPacket);  // 更新GUI数据
        }
        
		KeyNum = 0;
		
		/* 读取按键 */
		if (Key_Check(KEY_1, KEY_SINGLE) || Key_Check(KEY_1, KEY_LONG))
		{
			KEY0 |= 0x01;
            Key_Clear(KEY_1);
			KeyNum = 1;
		}
		if (Key_Check(KEY_1, KEY_REPEAT)) { KEY0 |= 0x01; KeyNum = 1; }
		if (Key_Check(KEY_2, KEY_SINGLE) || Key_Check(KEY_1, KEY_LONG))
		{
			KEY0 |= 0x02;
            Key_Clear(KEY_2);
			KeyNum = 2;
		}
		if (Key_Check(KEY_2, KEY_REPEAT)) { KEY0 |= 0x02; KeyNum = 2; }
		if (Key_Check(KEY_3, KEY_SINGLE) || Key_Check(KEY_1, KEY_LONG))
		{
			KEY0 |= 0x04;
            Key_Clear(KEY_3);
			KeyNum = 3;
		}
		if (Key_Check(KEY_3, KEY_REPEAT)) { KEY0 |= 0x04; KeyNum = 3; }
		if (Key_Check(KEY_4, KEY_SINGLE) || Key_Check(KEY_1, KEY_LONG))
		{
			KEY0 |= 0x08;
            Key_Clear(KEY_4);
			KeyNum = 4;
		}
		if (Key_Check(KEY_4, KEY_REPEAT)) { KEY0 |= 0x08; KeyNum = 4; }
        
		if (Key_Check(KEY_5, KEY_SINGLE))
		{
			KEY0 |= 0x10;
            Key_Clear(KEY_5);
			KeyNum = 5;
		}
		if (Key_Check(KEY_6, KEY_SINGLE))
		{
			KEY0 |= 0x20;
            Key_Clear(KEY_6);
			KeyNum = 6;
		}
		if (Key_Check(KEY_7, KEY_SINGLE))
		{
			KEY0 |= 0x40;
            Key_Clear(KEY_7);
			KeyNum = 7;
		}
		if (Key_Check(KEY_8, KEY_SINGLE))
		{
			KEY0 |= 0x80;
            Key_Clear(KEY_8);
			KeyNum = 8;
		}
		if (Key_Check(KEY_9, KEY_SINGLE))
		{
			KEY1 |= 0x01;
            Key_Clear(KEY_9);
			KeyNum = 9;
		}
		if (Key_Check(KEY_10, KEY_SINGLE))
		{
			KEY1 |= 0x02;
            Key_Clear(KEY_10);
			KeyNum = 10;
		}
		if (Key_Check(KEY_11, KEY_SINGLE))
		{
			KEY1 |= 0x04;
            Key_Clear(KEY_11);
			KeyNum = 11;
		}
		if (Key_Check(KEY_12, KEY_SINGLE))
		{
			KEY1 |= 0x08;
            Key_Clear(KEY_12);
			KeyNum = 12;
		}
		
		/* 定时器中，每隔100ms，置一次Flag */
		/* 即每隔100ms，发送一次数据 */
		if (Flag != 0)
		{
            /* 读取左右摇杆的AD值 */
            AD_LH = AD_GetValue(ADC_CHANNEL_0);
            AD_LV = AD_GetValue(ADC_CHANNEL_1);
            AD_RH = AD_GetValue(ADC_CHANNEL_2);
            AD_RV = AD_GetValue(ADC_CHANNEL_3);
            
            /* 对AD值进行数据处理，得到摇杆数据 */
            LH = DataProcess(AD_LH);
            LV = DataProcess(AD_LV);
            RH = DataProcess(AD_RH);
            RV = DataProcess(AD_RV);
			
			/* 填充遥控器数据 */
			NRF24L01_TxPacket[0] = Mode;
			NRF24L01_TxPacket[1] = LH;
			NRF24L01_TxPacket[2] = LV;
			NRF24L01_TxPacket[3] = RH;
			NRF24L01_TxPacket[4] = RV;
			NRF24L01_TxPacket[5] = KEY0;
			NRF24L01_TxPacket[6] = KEY1;
			
			/* 发送遥控器数据 */
			NRF24L01_Send();
			
			/* 发送成功后，清除按键和标志位 */
            KEY0 = 0;
            KEY1 = 0;
			Flag = 0;
		}
		
		/* K9键按下，切换显示模式 */
		if (KeyNum == 9)
		{
            g_CurrentScreen = (g_CurrentScreen + 1) % GUI_SCREEN_COUNT;
            OLED_Clear();  // 清除屏幕
		}
        
        GUI_Display();
	}
}

int8_t DataProcess(uint16_t ADValue)		/* 摇杆AD数据处理函数 */
{
	/* 输入ADValue，范围：0 ~ 4095 */
	int32_t Value;
	
	/* 减去中心AD值，范围：-2048 ~ 2047 */
	Value = ADValue - 2048;
	
	/* 摇杆回中时，设定一个死区区间，确保回中时摇杆值为0 */
	/* 调整后，范围：-(2048-AD_DEAD) ~ 2047-AD_DEAD */
	if (Value > AD_DEAD)
	{
		Value -= AD_DEAD;
	}
	else if (Value < -AD_DEAD)
	{
		Value += AD_DEAD;
	}
	else
	{
		Value = 0;
	}
	
	/*对值进行缩放，得到最终摇杆数据*/
	/*缩放后，范围：-100 ~ 100*/
	Value = Value * 101 / (2049 - AD_DEAD);
	
	return Value;
}

void TIM1_UP_IRQHandler(void)
{
	static uint16_t Count = 0;
    
	/* 定时器定时中断，每隔1ms自动执行一次 */
    if (LL_TIM_IsActiveFlag_UPDATE(TIM1))
    {
		/* 驱动非阻塞式按键 */
		Key_Tick();
        
        /* RTC时间递增 */
        SoftRTC_Tick();
		
		/* 定时给NRF24L01发信号 */
		Count++;
		if (Count >= 100)
		{
			Count = 0;
			Flag = 1;		//100ms置一次Flag
		}
        LL_TIM_ClearFlag_UPDATE(TIM1);
    }
}
