#ifndef __FREERTOS_TASK_H
#define __FREERTOS_TASK_H

#include "bsp_system.h"
#include "gui.h"
#include "cmd.h"
#include "imu.h"
#include "car.h"
#include "store.h"

#include "fast_math.h"
#include "expression.h"
#include "condition_task.h"
#include "algorithm.h"

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"

/******************************************************************************************************/
/* 消息结构体定义 */
typedef enum tagNRF24L01_SetMode_T
{ 
	NRF24L01_SET_MODE_SERVO,
	NRF24L01_SET_MODE_LIGHT,
	NRF24L01_SET_MODE_SPEED,
	NRF24L01_SET_MODE_COUNT
} NRF24L01_SetMode_T;

/* MAIN_TASK 任务 配置 */
#define MAIN_TASK_PRIO 4
#define MAIN_STK_SIZE  256
extern TaskHandle_t MainTask_Handler;
void Main_Task(void *pvParameters);

/* LIDAR_TASK 任务 配置 */
#define LIDAR_TASK_PRIO 6
#define LIDAR_STK_SIZE  512
extern TaskHandle_t LidarTask_Handler;
void Lidar_Task(void *pvParameters);

/* UART_RX_TASK 任务 配置 */
#define UART_RX_TASK_PRIO 5
#define UART_RX_STK_SIZE  1024
extern TaskHandle_t UartRxTask_Handler;
void UartRx_Task(void *pvParameters);

/* UART_TX_TASK 任务 配置 */
#define UART_TX_TASK_PRIO 5
#define UART_TX_STK_SIZE  512
extern TaskHandle_t UartTxTask_Handler;
void UartTx_Task(void *pvParameters);

/* DATA_OUTPUT_TASK 任务 配置 */
#define DATA_OUTPUT_TASK_PRIO 4
#define DATA_OUTPUT_STK_SIZE  512
extern TaskHandle_t DataOutput_Handler;
void DataOutput_Task(void *pvParameters);

/* IMU_TASK 任务 配置 */
#define IMU_TASK_PRIO 6
#define IMU_STK_SIZE  512
extern TaskHandle_t IMUTask_Handler;
void IMU_Task(void *pvParameters);

/* BLUETOOTH_TASK 任务 配置 */
#define BLUETOOTH_TASK_PRIO 2
#define BLUETOOTH_STK_SIZE  512
extern TaskHandle_t BluetoothInitTask_Handler;
void BluetoothInit_Task(void *pvParameters);

/* ESP8266_TASK 任务 配置 */
#define ESP8266_TASK_PRIO 2
#define ESP8266_STK_SIZE  512
extern TaskHandle_t ESP8266InitTask_Handler;
void ESP8266Init_Task(void *pvParameters);

/* CS200A_TASK 任务 配置 */
#define CS200A_TASK_PRIO 3
#define CS200A_STK_SIZE  512
extern TaskHandle_t CS200ATask_Handler;
void CS200A_Task(void *pvParameters);

/* NRF24L01_TASK 任务 配置 */
#define NRF24L01_TASK_PRIO 4
#define NRF24L01_STK_SIZE  512
extern TaskHandle_t NRF24L01Task_Handler;
void NRF24L01_Task(void *pvParameters);

/* GUI_TASK 任务 配置 */
#define GUI_TASK_PRIO 1
#define GUI_STK_SIZE  1024
extern TaskHandle_t GUITask_Handler;
void GUI_Task(void *pvParameters);

/* CONDITION_TASK 任务 配置 */
#define CONDITION_TASK_PRIO 4
#define CONDITION_STK_SIZE  1024
extern TaskHandle_t ConditionTask_Handler;
void Condition_Task(void *pvParameters);

/* LUA_TASK 任务 配置 */
#define LUA_TASK_PRIO 1
#define LUA_STK_SIZE  4096
extern TaskHandle_t LuaTask_Handler;
void Lua_Task(void *pvParameters);

void ProgramTask_Init(void);
extern volatile float g_FrontUltraSonicDistance, g_BackUltraSonicDistance;

#endif
