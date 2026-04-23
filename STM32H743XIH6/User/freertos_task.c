#include "freertos_task.h"
#include "lua_task.h"

/******************************************************************************************************/
/* FreeRTOS相关全局变量 */
TaskHandle_t MainTask_Handler, LidarTask_Handler, UartRxTask_Handler, UartTxTask_Handler;
TaskHandle_t DataOutput_Handler, IMUTask_Handler, BluetoothInitTask_Handler, ESP8266InitTask_Handler;
TaskHandle_t CS200ATask_Handler, NRF24L01Task_Handler, GUITask_Handler, ConditionTask_Handler;
TaskHandle_t LuaTask_Handler;
SemaphoreHandle_t xRxSemaphore, xTxSemaphore, xDataOutputSemaphore, xLuaSemaphore;
SemaphoreHandle_t xLidarDataSemaphore, xAtkRecevieSemaphore, xLcdSemaphore;
SemaphoreHandle_t xLidarMutex, xSoftI2cMutex;
QueueHandle_t xLuaMsgQueue;

/* 全局变量 */
LidarDataList_T g_LidarDataList = { 0 };
uint8_t g_LidarDataReadyFlag = 0, g_ConditionBeepFlag = 0, g_ConditionCancelFlag = 0, g_DataOutputEnabled = 0;
uint8_t g_LidarStart = 0, g_LidarKdTreeUpdateFlag = 1;
MedianFilt_T g_FrontFilt, g_BackFilt;
volatile float g_FrontUltraSonicDistance = 0, g_BackUltraSonicDistance = 0;

/******************************************************************************************************/
/* 函数定义 */
void UART_ReceiveFinishCallback(UartPort_T comX, uint8_t *buffer, uint32_t length);
void UART_TransmitStartCallback(UartPort_T comX);

/******************************************************************************************************/
/* FreeRTOS任务函数实现 */

/**
 * @brief 通用任务
 */
void Main_Task(void *pvParameters)
{
    while (1)
    {
        /* 电池电压获取 = 读取电压值 * 修正系数 */
        g_GUI_User.batteryVoltage = Battery_GetVoltage() * g_GUI_User.voltageCoff / 100.0f;

        /* 电池电压百分比计算（在10%以内，取最低值） */
        g_GUI_User.batteryPencent = Battery_GetPercent(g_GUI_User.batteryVoltage);
        if (abs(g_GUI_User.batteryPencent - g_GUI_User.lastBatteryPencent) < 10)
        {
            g_GUI_User.batteryPencent = GUI_MIN(g_GUI_User.lastBatteryPencent, g_GUI_User.batteryPencent);
        }
        g_GUI_User.lastBatteryPencent = g_GUI_User.batteryPencent;

        /* 低压报警判断 */
        if (g_GUI_User.batteryVoltage < g_GUI_User.beepVoltage && g_GUI_User.voltageBeepFlag) { Beep_Play(200, 300, 1); }
        if (g_GUI_User.rtcSetFlag == 0) { RTC_ReadTime(); }

        /* 蜂鸣器状态判断 */
        if (g_GUI_User.beepEnableFlag != 0) { Beep_Enable(); }
        else {  Beep_Disable(); }
        
        /* 待机时间设置 */
        if (g_GUI_User.standbyTime < 30) { g_GUI_User.standbyTime = 30; }
        PWR_SetPowerDownTime(g_GUI_User.standbyTime);

        /* 数据输出状态处理 */
        uint8_t hasDataOutputPort = FALSE;
        for (UartPort_T port = COM1; port < COM_COUNT; port++)
        {
            if ((g_CMD.comBoardCast & (0x01 << port)) != 0 || g_CMD.dataOutputShowFlag[port] != 0)
            {
                xSemaphoreGive(xDataOutputSemaphore);
                break;
            }
        }
        
        /* 延时50ms */
        vTaskDelay(50);
    }
}

/**
 * @brief 激光雷达解算循环任务
 */
void Lidar_Task(void *pvParameters)
{
    uint32_t lastTick = HAL_GetTick(); 
    while (1)
    {
        // 读取激光雷达数据
        Lidar_ProcessBuffer();
        
        // 检测激光雷达类型
        if (g_LidarState.currentLidarType == LIDAR_TYPE_UNKNOWN || Timer_GetDiffMs(lastTick) > 2000)
        {
            g_LidarState.currentLidarType = LIDAR_TYPE_UNKNOWN;
            lastTick = HAL_GetTick();
            Lidar_AutoConnect();
            vTaskDelay(10);
            continue;
        }
        
        // 解析激光雷达数据
        if (xSemaphoreTake(xLidarDataSemaphore, pdMS_TO_TICKS(50)) == pdTRUE)
        {
            /* 激光雷达数据读取 */
            if (xSemaphoreTake(xLidarMutex, portMAX_DELAY) == pdTRUE)
            {
                LidarDataList_T *temp = Lidar_GetPoints();
                if (temp != NULL) { Memory_Copy(&g_LidarDataList, temp, sizeof(LidarDataList_T)); }
                xSemaphoreGive(xLidarMutex);
                g_LidarKdTreeUpdateFlag = 1;
            }
            g_LidarDataReadyFlag = 1;
            lastTick = HAL_GetTick();
        }
    }
}

/**
 * @brief 采集完成缓冲区回调函数
 */
void Lidar_FinishOneBufferCallback(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    xSemaphoreGiveFromISR(xLidarDataSemaphore, &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

/******************************************************************************************************/
/* 初始化函数 */
void ProgramTask_Init(void)
{
    /* 创建任务 */
    xTaskCreate((TaskFunction_t)Main_Task,
                (const char *)"Main_Task",
                (uint16_t)MAIN_STK_SIZE,
                (void *)NULL,
                (UBaseType_t)MAIN_TASK_PRIO,
                (TaskHandle_t *)&MainTask_Handler);
    
    xTaskCreate((TaskFunction_t)Condition_Task,
                (const char *)"Condition_Task",
                (uint16_t)CONDITION_STK_SIZE,
                (void *)NULL,
                (UBaseType_t)CONDITION_TASK_PRIO,
                (TaskHandle_t *)&ConditionTask_Handler);

    xTaskCreate((TaskFunction_t)Lidar_Task,
                (const char *)"Lidar_Task",
                (uint16_t)LIDAR_STK_SIZE,
                (void *)NULL,
                (UBaseType_t)LIDAR_TASK_PRIO,
                (TaskHandle_t *)&LidarTask_Handler);

    xTaskCreate((TaskFunction_t)BluetoothInit_Task,
                (const char *)"BluetoothInit_Task",
                (uint16_t)BLUETOOTH_STK_SIZE,
                (void *)NULL,
                (UBaseType_t)BLUETOOTH_TASK_PRIO,
                (TaskHandle_t *)&BluetoothInitTask_Handler);

    xTaskCreate((TaskFunction_t)ESP8266Init_Task,
                (const char *)"ESP8266Init_Task",
                (uint16_t)ESP8266_STK_SIZE,
                (void *)NULL,
                (UBaseType_t)ESP8266_TASK_PRIO,
                (TaskHandle_t *)&ESP8266InitTask_Handler);

    xTaskCreate((TaskFunction_t)GUI_Task,
                (const char *)"GUI_Task",
                (uint16_t)GUI_STK_SIZE,
                (void *)NULL,
                (UBaseType_t)GUI_TASK_PRIO,
                (TaskHandle_t *)&GUITask_Handler);
                
    xTaskCreate((TaskFunction_t)UartRx_Task,
                (const char *)"UartRx_Task",
                (uint16_t)UART_RX_STK_SIZE,
                (void *)NULL,
                (UBaseType_t)UART_RX_TASK_PRIO,
                (TaskHandle_t *)&UartRxTask_Handler);
                
    xTaskCreate((TaskFunction_t)IMU_Task,
                (const char *)"IMU_Task",
                (uint16_t)IMU_STK_SIZE,
                (void *)NULL,
                (UBaseType_t)IMU_TASK_PRIO,
                (TaskHandle_t *)&IMUTask_Handler);
                
    xTaskCreate((TaskFunction_t)CS200A_Task,
                (const char *)"CS200A_Task",
                (uint16_t)CS200A_STK_SIZE,
                (void *)NULL,
                (UBaseType_t)CS200A_TASK_PRIO,
                (TaskHandle_t *)&CS200ATask_Handler);
                
#if UART_TX_USE_BUFFER
    xTaskCreate((TaskFunction_t)UartTx_Task,
                (const char *)"UartTx_Task",
                (uint16_t)UART_TX_STK_SIZE,
                (void *)NULL,
                (UBaseType_t)UART_TX_TASK_PRIO,
                (TaskHandle_t *)&UartTxTask_Handler);
#endif
                
    xTaskCreate((TaskFunction_t)NRF24L01_Task,
                (const char *)"NRF24L01_Task",
                (uint16_t)NRF24L01_STK_SIZE,
                (void *)NULL,
                (UBaseType_t)NRF24L01_TASK_PRIO,
                (TaskHandle_t *)&NRF24L01Task_Handler);
                
    xTaskCreate((TaskFunction_t)Lua_Task,
                (const char *)"Lua_Task",
                (uint16_t)LUA_STK_SIZE,
                (void *)NULL,
                (UBaseType_t)LUA_TASK_PRIO,
                (TaskHandle_t *)&LuaTask_Handler);
                
    xTaskCreate((TaskFunction_t)DataOutput_Task,
                (const char *)"DataOutput_Task",
                (uint16_t)DATA_OUTPUT_STK_SIZE,
                (void *)NULL,
                (UBaseType_t)DATA_OUTPUT_TASK_PRIO,
                (TaskHandle_t *)&DataOutput_Handler);
    
    /* 创建信号量 */
    xRxSemaphore = xSemaphoreCreateBinary();
    xTxSemaphore = xSemaphoreCreateBinary();
    xDataOutputSemaphore = xSemaphoreCreateBinary();
    xLuaSemaphore = xSemaphoreCreateBinary();
    xLidarDataSemaphore = xSemaphoreCreateBinary();
    xAtkRecevieSemaphore = xSemaphoreCreateBinary();
    xLcdSemaphore = xSemaphoreCreateBinary();
    xLidarMutex = xSemaphoreCreateMutex();
    xSoftI2cMutex = xSemaphoreCreateMutex();

    /* 创建队列 */
    xLuaMsgQueue = xQueueCreate(10, sizeof(LuaMsg_T));
    
    /* 添加串口处理任务 */
    for (UartPort_T port = COM1; port < COM_COUNT; port++)
    {
        UartBlock_T *block = UART_FindBlockByPort(port);
        UART_SetReceiveFinishCallback(port, UART_ReceiveFinishCallback);
#if UART_TX_USE_BUFFER
        UART_SetTransmitStartCallback(port, UART_TransmitStartCallback);
#endif
    }

    /* 初始化滤波器 */
    MedianFilt_Init(&g_FrontFilt, 5);
    MedianFilt_Init(&g_BackFilt, 5);
    
    /* 关闭灯光 */
    Light_TurnOff();
}

/**
 * @brief 空闲任务钩子函数
 */
void vApplicationIdleHook(void)
{
    static uint8_t SleepFlag = 0;
    
    /* 判断是否需要进入低功耗模式 */
    if (!SleepFlag && PWR_IsAlarm())
    {
        LCD_OFF();
        vTaskSuspend(GUITask_Handler);
        SleepFlag = 1;
    }
    
    /* 如果按下DOWN键，则退出低功耗模式 */
    if (SleepFlag && Key_IsAction(KEY_DOWN))
    {
        LCD_ON();
        vTaskResume(GUITask_Handler);
        Beep_Play(100, 200, 2);
        PWR_RecordTime();
        Key_ClearAll();
        SleepFlag = 0;
    }
    
    __WFI();
}

/**
 * @brief FreeRTOS栈溢出钩子函数
 */
void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    /* Run time stack overflow checking is performed if configCHECK_FOR_STACK_OVERFLOW is defined to 1 or 2.
    This hook function is called if a stack overflow is detected. */
    UART_PrintfImm(COM1, "任务：%s 溢出\r\n", pcTaskName);
}
