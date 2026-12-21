#ifndef __CMD_PORT_H
#define __CMD_PORT_H

#include "bsp_uart.h"

#define CMD_RECEIVE_DATA_BUFFER_SIZE 512

#ifdef __cplusplus
extern "C" {
#endif

/* 命令模式控制块 */
/**
 * @brief  描述CMD的数据结构
 */
typedef struct __CMD_T
{
    uint8_t dataOutputShowFlag[COM_COUNT];                      /* 数据输出标志位 */
    char receiveData[COM_COUNT][CMD_RECEIVE_DATA_BUFFER_SIZE];  /* 串口接收数据缓冲区 */
    uint16_t comBoardCastDeltaTime[COM_COUNT];                  /* 数据广播间隔时间 */
    uint8_t comBoardCast;                                       /* 数据广播标志位 */
    uint8_t hexStrictMode;                                      /* HEX严格模式标志位 */
    uint8_t receiveMode;                                        /* 命令接收模式标志位 */
    uint8_t lidarReceiveCom;                                    /* 雷达接收串口（默认为255） */
} CMD_T;

extern CMD_T g_CMD;

/**
 * @brief  发送数组
 * @param  comX 串口编号
 * @param  array array 数据指针
 * @param  length 缓冲区长度
 * @return 无返回值
 */
void CMD_SendArray(uint16_t comX, uint8_t *array, uint16_t length);
/**
 * @brief  CMDPrintf处理
 * @param  comX 串口编号
 * @param  format 格式化字符串
 * @return 无返回值
 */
void CMD_Printf(uint16_t comX, char *format, ...);
/**
 * @brief  CMD输出数据处理
 * @param  comX 串口编号
 * @return 无返回值
 */
void CMD_OutputData(uint8_t comX);
/**
 * @brief  读取CMDIDLE
 * @param  comX 串口编号
 * @param  ch ch 整数参数
 * @return 无返回值
 */
void CMD_IDLE_Read(UartPort_T comX, char ch);
/**
 * @brief  串口Raw数据ProtocolHandler处理
 * @param  comX 串口编号
 * @param  array array 数据指针
 * @param  size 元素个数或缓冲区大小
 * @return 无返回值
 */
void UART_RawDataProtocolHandler(UartPort_T comX, uint8_t *array, uint32_t size);

#ifdef __cplusplus
}
#endif

#endif
