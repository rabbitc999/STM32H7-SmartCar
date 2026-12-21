#include "bsp_uart.h"
/* Current scheduler serializes UART producers. Keep that ownership in the RTOS port. */
/**
 * @brief  发送对数端口
 * @param  port 端口
 * @param  data 数据指针
 * @param  length 缓冲区长度
 * @return 返回状态码，0 表示成功
 */
uint8_t Log_PortSend(uint8_t port, const char *data, uint16_t length)
{
    UartBlock_T *block = UART_FindBlockByPort((UartPort_T)port);
    if (!block || !block->TxEnable || FIFO_GetRemain(&block->TxFIFO) < length) return 0;
    UART_SendArray((UartPort_T)port, (uint8_t *)data, length);
    return 1;
}
/**
 * @brief  对数端口Reply处理
 * @param  port 端口
 * @param  text text 字符串指针
 * @return 无返回值
 */
void Log_PortReply(uint8_t port, const char *text)
{
    UART_SendString((UartPort_T)port, text);
}
