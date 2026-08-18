#include "main.h"

volatile uint32_t g_RunTimerTicks = 0UL;

TaskHandle_t StartTask_Handler;
static uint8_t line = 1;

/**
  * @brief  主程序入口
  * @retval 正常情况下不会返回
  */
int main(void)
{
    /* 失能全局中断 */
    BSP_DISABLE_INT();
    
    /* 板级初始化 */
    Board_Init();

    /* 使能全局中断 */
    BSP_ENABLE_INT();
    
    /* 判断是否使能USB文件接收模式 */
    USB_DetectMode();
    
    /* 应用初始化 */
    INIT_TITLE("Software");
    INIT_INFO("FatFS");
    FatFS_Init();
    INIT_INFO("Param");
    Param_Init();
    INIT_INFO("Car");
    Car_Init();
    INIT_INFO("Command");
    CMD_Init();
    Math_Init();
    
    /* 创建开始任务 */
    xTaskCreate((TaskFunction_t)Start_Task,
                (const char *)"Start_Task",
                (uint16_t)START_STK_SIZE,
                (void *)NULL,
                (UBaseType_t)START_TASK_PRIO,
                (TaskHandle_t *)&StartTask_Handler);
    
    /* 启动调度器 */
    vTaskStartScheduler();
    
    while (1);
}

/**
  * @brief  开始任务
  * @param  pvParameters FreeRTOS任务参数（未使用）
  */
void Start_Task(void *pvParameters)
{
    /* 判断是否使能NRF24L01无线模块接收 */
    if ((g_ParamData.app_UseDevice & 0x03) == 0x02)
    {
        INIT_INFO("NRF24L01");
        NRF24L01_Init();
    }

    /* 判断是否使能ESP8266无线模块接收 */
    if ((g_ParamData.app_UseDevice & 0x0F) == 0x04)
    {
        INIT_INFO("ESP8266");
        ESP8266_ReadInfo();
        ESP8266_Init();
    }

    /* 判断是否使能蓝牙无线模块接收 */
    if (g_ParamData.app_UseDevice & 0x08)
    {
        INIT_INFO("Bluetooth");
        Bluetooth_ReadInfo();
        Bluetooth_Init();
    }
    
    /* 初始化GUI和运行任务 */
    INIT_INFO("Program Task");
    
    taskENTER_CRITICAL();
    ProgramTask_Init();
    taskEXIT_CRITICAL();

    /* 开启看门狗 */
    IWDG_Init(IWDG_PRESCALER_64, 500);

    /* 显示程序运行信息 */
    Program_PrintInfo();
    
    vTaskDelete(NULL);
}

/**
  * @brief  检测USB启动模式
  */
void USB_DetectMode(void)
{
    if ((RTC_ReadBKP() & 0x0000FFFF) != 0x00001234) return;
    
    USB_Init();
    uint32_t State = RTC_ReadBKP() >> 16;
    LCD_Fill(0, 0, 240, 320, LCD_BLACK);
    
    switch (State)
    {
    case 0x1234:
    {
        LCD_ShowString(0, 0, "USB File Copy Mode!!!", LCD_YELLOW, LCD_BLACK);
        LCD_ShowString(0, 30, "Press ANY Key To Reset!!!", LCD_MAGENTA, LCD_BLACK);
        break;
    }
    case 0x1111:
    {
        LCD_ShowString(0, 0, "Wait Chip Erase!!!", LCD_WHITE, LCD_BLACK);
        W25QXX_ChipErase();
        LCD_ShowString(0, 0, "FATFS Faild!!!    ", LCD_WHITE, LCD_BLACK);
        LCD_ShowString(0, 30, "USE USB TO FORMAT!!!", LCD_WHITE, LCD_BLACK);
        LCD_ShowString(0, 300, "Press ANY Key To Reset!!!", LCD_YELLOW, LCD_BLACK);
        break;
    }
    case 0x2212:
    {
        LCD_ShowString(0, 0, "Cannot Find Chinese Font!!!", LCD_WHITE, LCD_BLACK);
        LCD_ShowString(0, 30, "USE USB TO COPY!!!", LCD_WHITE, LCD_BLACK);
        LCD_ShowString(0, 60, "COPY FILE:", LCD_WHITE, LCD_BLACK);
        LCD_ShowString(0, 90, "0:/font/CH_Font_12.bin", LCD_CYAN, LCD_BLACK);
        LCD_ShowString(0, 120, "Press ANY Key To Reset!!!", LCD_YELLOW, LCD_BLACK);
        break;
    }
    case 0x2216:
    {
        LCD_ShowString(0, 0, "Cannot Find Chinese Font!!!", LCD_WHITE, LCD_BLACK);
        LCD_ShowString(0, 30, "USE USB TO COPY!!!", LCD_WHITE, LCD_BLACK);
        LCD_ShowString(0, 60, "COPY FILE:", LCD_WHITE, LCD_BLACK);
        LCD_ShowString(0, 90, "0:/font/CH_Font_16.bin", LCD_CYAN, LCD_BLACK);
        LCD_ShowString(0, 120, "Press ANY Key To Reset!!!", LCD_YELLOW, LCD_BLACK);
        break;
    }
    case 0x2224:
    {
        LCD_ShowString(0, 0, "Cannot Find Chinese Font!!!", LCD_WHITE, LCD_BLACK);
        LCD_ShowString(0, 30, "USE USB TO COPY!!!", LCD_WHITE, LCD_BLACK);
        LCD_ShowString(0, 60, "COPY FILE:", LCD_WHITE, LCD_BLACK);
        LCD_ShowString(0, 90, "0:/font/CH_Font_24.bin", LCD_CYAN, LCD_BLACK);
        LCD_ShowString(0, 120, "Press ANY Key To Reset!!!", LCD_YELLOW, LCD_BLACK);
        break;
    }
    case 0x2232:
    {
        LCD_ShowString(0, 0, "Cannot Find Chinese Font!!!", LCD_WHITE, LCD_BLACK);
        LCD_ShowString(0, 30, "USE USB TO COPY!!!", LCD_WHITE, LCD_BLACK);
        LCD_ShowString(0, 60, "COPY FILE:", LCD_WHITE, LCD_BLACK);
        LCD_ShowString(0, 90, "0:/font/CH_Font_32.bin", LCD_CYAN, LCD_BLACK);
        LCD_ShowString(0, 120, "Press ANY Key To Reset!!!", LCD_YELLOW, LCD_BLACK);
        break;
    }
    case 0x3324:
    {
        LCD_ShowString(0, 0, "Cannot Find Chinese Font!!!", LCD_WHITE, LCD_BLACK);
        LCD_ShowString(0, 30, "USE USB TO COPY!!!", LCD_WHITE, LCD_BLACK);
        LCD_ShowString(0, 60, "COPY FILE:", LCD_WHITE, LCD_BLACK);
        LCD_ShowString(0, 90, "0:/font/GB2312_24.FON", LCD_CYAN, LCD_BLACK);
        LCD_ShowString(0, 120, "Press ANY Key To Reset!!!", LCD_YELLOW, LCD_BLACK);
        break;
    }
    case 0x3333:
    {
        LCD_ShowString(0, 0, "Cannot Find Image File!!!", LCD_WHITE, LCD_BLACK);
        LCD_ShowString(0, 30, "USE USB TO COPY!!!", LCD_WHITE, LCD_BLACK);
        LCD_ShowString(0, 60, "COPY FILE:", LCD_WHITE, LCD_BLACK);
        LCD_ShowString(0, 90, "0:/img/OLD_BACKGROUND.BIN", LCD_CYAN, LCD_BLACK);
        LCD_ShowString(0, 120, "Press ANY Key To Reset!!!", LCD_YELLOW, LCD_BLACK);
        break;
    }
    }
    
    /* 任意键：系统重启 */
    while(!Key_IsAnyKeyPressed())
    {
        /* 闪灯提示 */
        LED1_Turn();
        HAL_Delay(500);
    }
    
    RTC_WriteBKP(0x00000000);
    NVIC_SystemReset();
}

/**
  * @brief  定时器6中断回调函数
  */
void TIM6_DAC_IRQHandler(void)
{
    static uint16_t EventCount = 0;
    
    if (LL_TIM_IsActiveFlag_UPDATE(TIM6))
    {
        /* OS开始跑了,才执行正常的调度处理 */
        if (xTaskGetSchedulerState() != taskSCHEDULER_NOT_STARTED)
        {
            extern void xPortSysTickHandler(void);
            xPortSysTickHandler();
        }
        
        /* 每20ms处理一次按键 */
        if (++EventCount > 20)
        {
            EventCount = 0;
            Key_Tick();
            Beep_Tick();
            IWDG_Feed();
        }
        
        g_RunTimerTicks++;
        LL_TIM_ClearFlag_UPDATE(TIM6);
    }
}

/**
  * @brief  定时器7中断回调函数
  */
void TIM7_IRQHandler(void)
{
    Car_Tick();   /* 小车运动控制 */
        
    LL_TIM_ClearFlag_UPDATE(TIM7);
}

/**
  * @brief  程序运行信息显示
  */
void Program_PrintInfo(void)
{
    DEBUG_PRINTF("CPU: STM32H743XIH6, BGA240, 频率=%dMHz\r\n", SystemCoreClock / 1000000);
    DEBUG_PRINTF("UID = %08X %08X %08X\r\n", g_CPU_Serial[2], g_CPU_Serial[1], g_CPU_Serial[0]);
    DEBUG_PRINTF("RTC = %d\r\n", RTC_GetTimestamp());
    
    FatFS_ShowInfo();
}
