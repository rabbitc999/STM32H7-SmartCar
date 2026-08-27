#include "bsp_uart.h"
#include "bsp_periph.h"

/* 串口使能定义 */
#define UART1_ENABLE  1
#define UART2_ENABLE  1
#define UART3_ENABLE  1
#define UART4_ENABLE  1
#define UART5_ENABLE  1
#define UART6_ENABLE  1
#define UART7_ENABLE  1

/* 串口信息定义 */
#if defined(UART1_ENABLE) && UART1_ENABLE != 0
#define UART1_RX_BUFFER_SIZE      2 * 1024   /* 缓冲区大小 */
#define UART1_RX_TEMP_BUFFER_SIZE 1 * 1024   /* 临时缓冲区大小 */
#define UART1_TX_BUFFER_SIZE      2 * 1024   /* 缓冲区大小 */
#define UART1_TX_TEMP_BUFFER_SIZE 1 * 1024   /* 临时缓冲区大小 */
#define UART1_TX_PORT             GPIOA
#define UART1_TX_PIN              GPIO_PIN_9
#define UART1_RX_PORT             GPIOA
#define UART1_RX_PIN              GPIO_PIN_10
#endif

#if defined(UART2_ENABLE) && UART2_ENABLE != 0
#define UART2_RX_BUFFER_SIZE      2 * 1024 /* 缓冲区大小 */
#define UART2_RX_TEMP_BUFFER_SIZE 1 * 1024 /* 临时缓冲区大小 */
#define UART2_TX_BUFFER_SIZE      2 * 1024  /* 缓冲区大小 */
#define UART2_TX_TEMP_BUFFER_SIZE 1 * 1024  /* 临时缓冲区大小 */
#define UART2_TX_PORT             GPIOD
#define UART2_TX_PIN              GPIO_PIN_5
#define UART2_RX_PORT             GPIOD
#define UART2_RX_PIN              GPIO_PIN_6
#endif

#if defined(UART3_ENABLE) && UART3_ENABLE != 0
#define UART3_RX_BUFFER_SIZE      4 * 1024   /* 缓冲区大小 */
#define UART3_RX_TEMP_BUFFER_SIZE 2 * 1024   /* 临时缓冲区大小 */
#define UART3_TX_BUFFER_SIZE      256        /* 缓冲区大小 */
#define UART3_TX_TEMP_BUFFER_SIZE 256        /* 临时缓冲区大小 */
#define UART3_TX_PORT             GPIOB
#define UART3_TX_PIN              GPIO_PIN_10
#define UART3_RX_PORT             GPIOB
#define UART3_RX_PIN              GPIO_PIN_11
#endif

#if defined(UART4_ENABLE) && UART4_ENABLE != 0
#define UART4_RX_BUFFER_SIZE      2 * 1024   /* 缓冲区大小 */
#define UART4_RX_TEMP_BUFFER_SIZE 1 * 1024   /* 临时缓冲区大小 */
#define UART4_TX_BUFFER_SIZE      2 * 1024   /* 缓冲区大小 */
#define UART4_TX_TEMP_BUFFER_SIZE 1 * 1024   /* 临时缓冲区大小 */
#define UART4_TX_PORT             GPIOH
#define UART4_TX_PIN              GPIO_PIN_13
#define UART4_RX_PORT             GPIOH
#define UART4_RX_PIN              GPIO_PIN_14
#endif

#if defined(UART5_ENABLE) && UART5_ENABLE != 0
#define UART5_RX_BUFFER_SIZE      1024   /* 缓冲区大小 */
#define UART5_RX_TEMP_BUFFER_SIZE 1024   /* 临时缓冲区大小 */
#define UART5_TX_BUFFER_SIZE      1024   /* 缓冲区大小 */
#define UART5_TX_TEMP_BUFFER_SIZE 1024   /* 临时缓冲区大小 */
#define UART5_TX_PORT             GPIOC
#define UART5_TX_PIN              GPIO_PIN_12
#define UART5_RX_PORT             GPIOB
#define UART5_RX_PIN              GPIO_PIN_12
#endif

#if defined(UART6_ENABLE) && UART6_ENABLE != 0
#define UART6_RX_BUFFER_SIZE      2 * 1024  /* 缓冲区大小 */
#define UART6_RX_TEMP_BUFFER_SIZE 1 * 1024  /* 临时缓冲区大小 */
#define UART6_TX_BUFFER_SIZE      0         /* 缓冲区大小 */
#define UART6_TX_TEMP_BUFFER_SIZE 0         /* 临时缓冲区大小 */
#define UART6_RX_PORT             GPIOG
#define UART6_RX_PIN              GPIO_PIN_9
#endif

#if defined(UART7_ENABLE) && UART7_ENABLE != 0
#define UART7_RX_BUFFER_SIZE      2 * 1024   /* 缓冲区大小 */
#define UART7_RX_TEMP_BUFFER_SIZE 1 * 1024   /* 临时缓冲区大小 */
#define UART7_TX_BUFFER_SIZE      0          /* 缓冲区大小 */
#define UART7_TX_TEMP_BUFFER_SIZE 0          /* 临时缓冲区大小 */
#define UART7_RX_PORT             GPIOA
#define UART7_RX_PIN              GPIO_PIN_8
#endif

/* H7 D-Cache按32字节缓存行管理，DMA接收缓冲区必须独立对齐 */
#define UART_DMA_BUFFER_ALIGN __attribute__((aligned(32)))

#if defined(UART1_ENABLE) && UART1_ENABLE != 0
static uint8_t s_Uart1RxBuffer[UART1_RX_BUFFER_SIZE];
static uint8_t s_Uart1RxTempBuffer[UART1_RX_TEMP_BUFFER_SIZE] UART_DMA_BUFFER_ALIGN;
static uint8_t s_Uart1RxTempBuffer2[UART1_RX_TEMP_BUFFER_SIZE] UART_DMA_BUFFER_ALIGN;
#if UART_TX_USE_BUFFER
static uint8_t s_Uart1TxBuffer[UART1_TX_BUFFER_SIZE];
static uint8_t s_Uart1TxTempBuffer[UART1_TX_TEMP_BUFFER_SIZE];
#endif
static UartBlock_T s_Uart1Block = {
    .UART_Handle.Instance = USART1,
    .RxDMA_IRQnHandle.Instance = DMA1_Stream0,
    .RxDMA_IRQnIrqn = DMA1_Stream0_IRQn,
    .RxDMA_Request = DMA_REQUEST_USART1_RX,
    .PortNumber = COM1,
    .RxFIFO.buffer = s_Uart1RxBuffer,
    .RxFIFO.size = UART1_RX_BUFFER_SIZE,
    .RxTempBuffer = s_Uart1RxTempBuffer,
    .RxTempBuffer2 = s_Uart1RxTempBuffer2,
    .RxTempBufferSize = UART1_RX_TEMP_BUFFER_SIZE,
#if UART_TX_USE_BUFFER
    .TxTempBuffer = s_Uart1TxTempBuffer,
    .TxTempBufferSize = UART1_TX_TEMP_BUFFER_SIZE,
    .TxFIFO.buffer = s_Uart1TxBuffer,
    .TxFIFO.size = UART1_TX_BUFFER_SIZE,
    .TxFIFO.esize = 1,
#endif
    .RxFIFO.esize = 1,
    .UART_IRQn = USART1_IRQn,
    .TxEnable = TRUE,
    .RxEnable = TRUE,
};
#endif

#if defined(UART2_ENABLE) && UART2_ENABLE != 0
static uint8_t s_Uart2RxBuffer[UART2_RX_BUFFER_SIZE];
static uint8_t s_Uart2RxTempBuffer[UART2_RX_TEMP_BUFFER_SIZE] UART_DMA_BUFFER_ALIGN;
static uint8_t s_Uart2RxTempBuffer2[UART2_RX_TEMP_BUFFER_SIZE] UART_DMA_BUFFER_ALIGN;
#if UART_TX_USE_BUFFER
static uint8_t s_Uart2TxBuffer[UART2_TX_BUFFER_SIZE];
static uint8_t s_Uart2TxTempBuffer[UART2_TX_TEMP_BUFFER_SIZE];
#endif
static UartBlock_T s_Uart2Block = {
    .UART_Handle.Instance = USART2,
    .RxDMA_IRQnHandle.Instance = DMA1_Stream1,
    .RxDMA_IRQnIrqn = DMA1_Stream1_IRQn,
    .RxDMA_Request = DMA_REQUEST_USART2_RX,
    .PortNumber = COM2,
    .RxFIFO.buffer = s_Uart2RxBuffer,
    .RxFIFO.size = UART2_RX_BUFFER_SIZE,
    .RxTempBuffer = s_Uart2RxTempBuffer,
    .RxTempBuffer2 = s_Uart2RxTempBuffer2,
    .RxTempBufferSize = UART2_RX_TEMP_BUFFER_SIZE,
#if UART_TX_USE_BUFFER
    .TxTempBuffer = s_Uart2TxTempBuffer,
    .TxTempBufferSize = UART2_TX_TEMP_BUFFER_SIZE,
    .TxFIFO.buffer = s_Uart2TxBuffer,
    .TxFIFO.size = UART2_TX_BUFFER_SIZE,
    .TxFIFO.esize = 1,
#endif
    .RxFIFO.esize = 1,
    .UART_IRQn = USART2_IRQn,
    .TxEnable = TRUE,
    .RxEnable = TRUE,
};
#endif

#if defined(UART3_ENABLE) && UART3_ENABLE != 0
static uint8_t s_Uart3RxBuffer[UART3_RX_BUFFER_SIZE];
static uint8_t s_Uart3RxTempBuffer[UART3_RX_TEMP_BUFFER_SIZE] UART_DMA_BUFFER_ALIGN;
static uint8_t s_Uart3RxTempBuffer2[UART3_RX_TEMP_BUFFER_SIZE] UART_DMA_BUFFER_ALIGN;
#if UART_TX_USE_BUFFER
static uint8_t s_Uart3TxBuffer[UART3_TX_BUFFER_SIZE];
static uint8_t s_Uart3TxTempBuffer[UART3_TX_TEMP_BUFFER_SIZE];
#endif
//static UartBlock_T s_Uart3Block = {
UartBlock_T s_Uart3Block = {
    .UART_Handle.Instance = USART3,
    .RxDMA_Request = DMA_REQUEST_USART3_RX,
    .RxDMA_IRQnHandle.Instance = DMA1_Stream2,
    .RxDMA_IRQnIrqn = DMA1_Stream2_IRQn,
    .PortNumber = COM3,
    .RxFIFO.buffer = s_Uart3RxBuffer,
    .RxFIFO.size = UART3_RX_BUFFER_SIZE,
    .RxTempBuffer = s_Uart3RxTempBuffer,
    .RxTempBuffer2 = s_Uart3RxTempBuffer2,
    .RxTempBufferSize = UART3_RX_TEMP_BUFFER_SIZE,
#if UART_TX_USE_BUFFER
    .TxTempBuffer = s_Uart3TxTempBuffer,
    .TxTempBufferSize = UART3_TX_TEMP_BUFFER_SIZE,
    .TxFIFO.buffer = s_Uart3TxBuffer,
    .TxFIFO.size = UART3_TX_BUFFER_SIZE,
    .TxFIFO.esize = 1,
#endif
    .RxFIFO.esize = 1,
    .UART_IRQn = USART3_IRQn,
    .TxEnable = TRUE,
    .RxEnable = TRUE,
};
#endif

#if defined(UART4_ENABLE) && UART4_ENABLE != 0
static uint8_t s_Uart4RxBuffer[UART4_RX_BUFFER_SIZE];
static uint8_t s_Uart4RxTempBuffer[UART4_RX_TEMP_BUFFER_SIZE] UART_DMA_BUFFER_ALIGN;
static uint8_t s_Uart4RxTempBuffer2[UART4_RX_TEMP_BUFFER_SIZE] UART_DMA_BUFFER_ALIGN;
#if UART_TX_USE_BUFFER
static uint8_t s_Uart4TxBuffer[UART4_TX_BUFFER_SIZE];
static uint8_t s_Uart4TxTempBuffer[UART4_TX_TEMP_BUFFER_SIZE];
#endif
static UartBlock_T s_Uart4Block = {
    .UART_Handle.Instance = UART4,
    .RxDMA_Request = DMA_REQUEST_UART4_RX,
    .RxDMA_IRQnHandle.Instance = DMA1_Stream3,
    .RxDMA_IRQnIrqn = DMA1_Stream3_IRQn,
    .PortNumber = COM4,
    .RxFIFO.buffer = s_Uart4RxBuffer,
    .RxFIFO.size = UART4_RX_BUFFER_SIZE,
    .RxTempBuffer = s_Uart4RxTempBuffer,
    .RxTempBuffer2 = s_Uart4RxTempBuffer2,
    .RxTempBufferSize = UART4_RX_TEMP_BUFFER_SIZE,
#if UART_TX_USE_BUFFER
    .TxTempBuffer = s_Uart4TxTempBuffer,
    .TxTempBufferSize = UART4_TX_TEMP_BUFFER_SIZE,
    .TxFIFO.buffer = s_Uart4TxBuffer,
    .TxFIFO.size = UART4_TX_BUFFER_SIZE,
    .TxFIFO.esize = 1,
#endif
    .RxFIFO.esize = 1,
    .UART_IRQn = UART4_IRQn,
    .TxEnable = TRUE,
    .RxEnable = TRUE,
};
#endif

#if defined(UART5_ENABLE) && UART5_ENABLE != 0
static uint8_t s_Uart5RxBuffer[UART5_RX_BUFFER_SIZE];
static uint8_t s_Uart5RxTempBuffer[UART5_RX_TEMP_BUFFER_SIZE] UART_DMA_BUFFER_ALIGN;
static uint8_t s_Uart5RxTempBuffer2[UART5_RX_TEMP_BUFFER_SIZE] UART_DMA_BUFFER_ALIGN;
#if UART_TX_USE_BUFFER
static uint8_t s_Uart5TxBuffer[UART5_TX_BUFFER_SIZE];
static uint8_t s_Uart5TxTempBuffer[UART5_TX_TEMP_BUFFER_SIZE];
#endif
// static UartBlock_T s_Uart5Block = {
UartBlock_T s_Uart5Block = {
    .UART_Handle.Instance = UART5,
    .RxDMA_Request = DMA_REQUEST_UART5_RX,
    .RxDMA_IRQnHandle.Instance = DMA1_Stream4,
    .RxDMA_IRQnIrqn = DMA1_Stream4_IRQn,
    .PortNumber = COM5,
    .RxFIFO.buffer = s_Uart5RxBuffer,
    .RxFIFO.size = UART5_RX_BUFFER_SIZE,
    .RxTempBuffer = s_Uart5RxTempBuffer,
    .RxTempBuffer2 = s_Uart5RxTempBuffer2,
    .RxTempBufferSize = UART5_RX_TEMP_BUFFER_SIZE,
#if UART_TX_USE_BUFFER
    .TxTempBuffer = s_Uart5TxTempBuffer,
    .TxTempBufferSize = UART5_TX_TEMP_BUFFER_SIZE,
    .TxFIFO.buffer = s_Uart5TxBuffer,
    .TxFIFO.size = UART5_TX_BUFFER_SIZE,
    .TxFIFO.esize = 1,
#endif
    .RxFIFO.esize = 1,
    .UART_IRQn = UART5_IRQn,
    .TxEnable = TRUE,
    .RxEnable = TRUE,
};
#endif

#if defined(UART6_ENABLE) && UART6_ENABLE != 0
static uint8_t s_Uart6RxBuffer[UART6_RX_BUFFER_SIZE];
static uint8_t s_Uart6RxTempBuffer[UART6_RX_TEMP_BUFFER_SIZE];
#if UART_TX_USE_BUFFER
static uint8_t s_Uart6TxBuffer[UART6_TX_BUFFER_SIZE];
static uint8_t s_Uart6TxTempBuffer[UART5_TX_TEMP_BUFFER_SIZE];
#endif
static UartBlock_T s_Uart6Block = {
    .UART_Handle.Instance = USART6,
    .RxDMA_Request = DMA_REQUEST_USART6_RX,
    .PortNumber = COM6,
    .RxFIFO.buffer = s_Uart6RxBuffer,
    .RxFIFO.size = UART6_RX_BUFFER_SIZE,
    .RxTempBuffer = s_Uart6RxTempBuffer,
    .RxTempBufferSize = UART6_RX_TEMP_BUFFER_SIZE,
#if UART_TX_USE_BUFFER
    .TxTempBuffer = s_Uart6TxTempBuffer,
    .TxTempBufferSize = UART6_TX_TEMP_BUFFER_SIZE,
    .TxFIFO.buffer = s_Uart6TxBuffer,
    .TxFIFO.size = UART6_TX_BUFFER_SIZE,
    .TxFIFO.esize = 1,
#endif
    .RxFIFO.esize = 1,
    .UART_IRQn = USART6_IRQn,
    .TxEnable = FALSE,
    .RxEnable = TRUE,
};
#endif

#if defined(UART7_ENABLE) && UART7_ENABLE != 0
static uint8_t s_Uart7RxBuffer[UART7_RX_BUFFER_SIZE];
static uint8_t s_Uart7RxTempBuffer[UART7_RX_TEMP_BUFFER_SIZE];
#if UART_TX_USE_BUFFER
static uint8_t s_Uart7TxBuffer[UART7_TX_BUFFER_SIZE];
static uint8_t s_Uart7TxTempBuffer[UART5_TX_TEMP_BUFFER_SIZE];
#endif
static UartBlock_T s_Uart7Block = {
    .UART_Handle.Instance = UART7,
    .RxDMA_Request = DMA_REQUEST_UART7_RX,
    .PortNumber = COM7,
    .RxFIFO.buffer = s_Uart7RxBuffer,
    .RxFIFO.size = UART7_RX_BUFFER_SIZE,
    .RxTempBuffer = s_Uart7RxTempBuffer,
    .RxTempBufferSize = UART7_RX_TEMP_BUFFER_SIZE,
#if UART_TX_USE_BUFFER
    .TxTempBuffer = s_Uart7TxTempBuffer,
    .TxTempBufferSize = UART7_TX_TEMP_BUFFER_SIZE,
    .TxFIFO.buffer = s_Uart7TxBuffer,
    .TxFIFO.size = UART7_TX_BUFFER_SIZE,
    .TxFIFO.esize = 1,
#endif
    .RxFIFO.esize = 1,
    .UART_IRQn = UART7_IRQn,
    .TxEnable = FALSE,
    .RxEnable = TRUE,
};
#endif

/* 串口接收缓存 */
static uint8_t s_UartBuffer[UART_BUFFER_SIZE];

/**
  * @brief  根据串口号查找对应的控制块结构体
  * @param  comX 目标串口号
  * @retval 返回对应的串口控制块指针，若找不到返回NULL
  */
UartBlock_T *UART_FindBlockByPort(UartPort_T comX)
{
    /* 寻找具体串口的控制块 */
#if defined(UART1_ENABLE) && UART1_ENABLE != 0
    if (comX == COM1)
    {
        return &s_Uart1Block;
    }
#endif
#if defined(UART2_ENABLE) && UART2_ENABLE != 0
    if (comX == COM2)
    {
        return &s_Uart2Block;
    }
#endif
#if defined(UART3_ENABLE) && UART3_ENABLE != 0
    if (comX == COM3)
    {
        return &s_Uart3Block;
    }
#endif
#if defined(UART4_ENABLE) && UART4_ENABLE != 0
    if (comX == COM4)
    {
        return &s_Uart4Block;
    }
#endif
#if defined(UART5_ENABLE) && UART5_ENABLE != 0
    if (comX == COM5)
    {
        return &s_Uart5Block;
    }
#endif
#if defined(UART6_ENABLE) && UART6_ENABLE != 0
    if (comX == COM6)
    {
        return &s_Uart6Block;
    }
#endif
#if defined(UART7_ENABLE) && UART7_ENABLE != 0
    if (comX == COM7)
    {
        return &s_Uart7Block;
    }
#endif
    return NULL;
}

static void UART_DmaConsume(UartBlock_T *block);
static void UART_DmaConsumeTo(UartBlock_T *block, uint32_t writeIndex);
static void UART_DmaInvalidateCache(volatile uint8_t *buffer, uint32_t offset, uint32_t length);
static void UART_DmaM0CompleteCallback(DMA_HandleTypeDef *hdma);
static void UART_DmaM1CompleteCallback(DMA_HandleTypeDef *hdma);
static void UART_DmaM0HalfCompleteCallback(DMA_HandleTypeDef *hdma);
static void UART_DmaM1HalfCompleteCallback(DMA_HandleTypeDef *hdma);
static void UART_DmaErrorCallback(DMA_HandleTypeDef *hdma);
static void UART_ReceiveToIdle(UartBlock_T *block);

/**
  * @brief  获取DMA双缓冲当前写入位置
  * @param  block 串口控制块指针
  * @retval DMA环形缓冲区中的写入位置
  */
static uint32_t UART_DmaGetWriteIndex(UartBlock_T *block)
{
    DMA_Stream_TypeDef *stream = (DMA_Stream_TypeDef *)block->RxDMA_IRQnHandle.Instance;
    uint32_t bufferIndex;
    uint32_t nextBufferIndex;
    uint32_t remaining;
    uint32_t bufferSize = block->RxTempBufferSize;

    do
    {
        bufferIndex = ((stream->CR & DMA_SxCR_CT) != 0U) ? 1U : 0U;
        remaining = stream->NDTR;
        nextBufferIndex = ((stream->CR & DMA_SxCR_CT) != 0U) ? 1U : 0U;
    } while ((remaining != stream->NDTR) || (bufferIndex != nextBufferIndex));

    if (remaining > bufferSize)
    {
        remaining = bufferSize;
    }

    return (bufferIndex * bufferSize + (bufferSize - remaining)) % (bufferSize * 2U);
}

/**
  * @brief  使DMA接收区对应的D-Cache失效
  * @param  buffer DMA接收缓冲区指针
  * @param  offset 缓冲区内偏移
  * @param  length 需要读取的数据长度
  */
static void UART_DmaInvalidateCache(volatile uint8_t *buffer, uint32_t offset, uint32_t length)
{
    uint32_t address;
    uint32_t alignedAddress;
    uint32_t alignedLength;

    if (length == 0U)
    {
        return;
    }

    address = (uint32_t)(uintptr_t)(buffer + offset);
    alignedAddress = address & ~(__SCB_DCACHE_LINE_SIZE - 1U);
    alignedLength = ((address + length + __SCB_DCACHE_LINE_SIZE - 1U) & ~(__SCB_DCACHE_LINE_SIZE - 1U)) - alignedAddress;
    SCB_InvalidateDCache_by_Addr((uint32_t *)alignedAddress, (int32_t)alignedLength);
    __DMB();
}

/**
  * @brief  将DMA已接收数据提交到软件FIFO
  * @param  block 串口控制块指针
  */
static void UART_DmaConsume(UartBlock_T *block)
{
    uint32_t writeIndex = UART_DmaGetWriteIndex(block);

    UART_DmaConsumeTo(block, writeIndex);
}

/**
  * @brief  将DMA接收数据提交到指定逻辑边界
  * @param  block 串口控制块指针
  * @param  writeIndex DMA环形缓冲区逻辑写入边界
  */
static void UART_DmaConsumeTo(UartBlock_T *block, uint32_t writeIndex)
{
    uint32_t bufferSize = block->RxTempBufferSize;
    uint32_t totalSize = bufferSize * 2U;
    uint32_t readIndex;
    uint32_t available;

    if ((block->RxDmaRunning == 0U) || (bufferSize == 0U))
    {
        return;
    }

    __DMB();
    writeIndex %= totalSize;
    readIndex = block->RxDmaReadIndex;
    available = (writeIndex + totalSize - readIndex) % totalSize;

    /* 半传输/完成事件可能在IDLE事件之后到达，避免回退边界重复提交 */
    if ((available == 0U) || (available > (totalSize / 2U)))
    {
        return;
    }

    while (available > 0U)
    {
        uint32_t contiguous = totalSize - readIndex;
        volatile uint8_t *sourceBuffer;
        uint32_t sourceOffset;
        uint32_t writeSize;
        void (*callback)(UartPort_T comX, uint8_t *buffer, uint32_t length);

        if (contiguous > available)
        {
            contiguous = available;
        }

        sourceBuffer = (readIndex < bufferSize) ? block->RxTempBuffer : block->RxTempBuffer2;
        sourceOffset = (readIndex < bufferSize) ? readIndex : (readIndex - bufferSize);
        UART_DmaInvalidateCache(sourceBuffer, sourceOffset, contiguous);
        writeSize = FIFO_WriteOrMove(&block->RxFIFO, (void *)(uintptr_t)(sourceBuffer + sourceOffset), contiguous);
        callback = block->receiveFinishCallback;
        if ((writeSize > 0U) && (callback != NULL))
        {
            callback(block->PortNumber, (uint8_t *)(sourceBuffer + sourceOffset), writeSize);
        }

        readIndex = (readIndex + contiguous) % totalSize;
        available -= contiguous;
    }

    block->RxDmaReadIndex = readIndex;
    block->RxSendTick = HAL_GetTick();
}

/**
  * @brief  启动UART循环双缓冲DMA接收
  * @param  block 串口控制块指针
  * @retval HAL状态
  */
static HAL_StatusTypeDef UART_StartDmaReceive(UartBlock_T *block)
{
    UART_HandleTypeDef *huart = &block->UART_Handle;
    DMA_HandleTypeDef *hdma = &block->RxDMA_IRQnHandle;
    uint32_t bufferSize = block->RxTempBufferSize;

    if ((block->RxTempBuffer2 == NULL) || (bufferSize < 2U))
    {
        return HAL_ERROR;
    }

    huart->pRxBuffPtr = (uint8_t *)block->RxTempBuffer;
    huart->RxXferSize = (uint16_t)bufferSize;
    huart->RxXferCount = (uint16_t)bufferSize;
    huart->ErrorCode = HAL_UART_ERROR_NONE;
    huart->RxState = HAL_UART_STATE_BUSY_RX;
    huart->ReceptionType = HAL_UART_RECEPTION_TOIDLE;
    hdma->XferCpltCallback = UART_DmaM0CompleteCallback;
    hdma->XferM1CpltCallback = UART_DmaM1CompleteCallback;
    hdma->XferHalfCpltCallback = UART_DmaM0HalfCompleteCallback;
    hdma->XferM1HalfCpltCallback = UART_DmaM1HalfCompleteCallback;
    hdma->XferErrorCallback = UART_DmaErrorCallback;
    hdma->XferAbortCallback = NULL;
    block->RxDmaReadIndex = 0U;
    block->RxDmaRunning = 1U;

    if (HAL_DMAEx_MultiBufferStart_IT(hdma,
                                      (uint32_t)&huart->Instance->RDR,
                                      (uint32_t)block->RxTempBuffer,
                                      (uint32_t)block->RxTempBuffer2,
                                      bufferSize) != HAL_OK)
    {
        huart->ErrorCode = HAL_UART_ERROR_DMA;
        huart->RxState = HAL_UART_STATE_READY;
        block->RxDmaRunning = 0U;
        return HAL_ERROR;
    }

    if (huart->Init.Parity != UART_PARITY_NONE)
    {
        ATOMIC_SET_BIT(huart->Instance->CR1, USART_CR1_PEIE);
    }
    ATOMIC_SET_BIT(huart->Instance->CR3, USART_CR3_EIE | USART_CR3_DMAR);
    ATOMIC_SET_BIT(huart->Instance->CR1, USART_CR1_IDLEIE);
    block->RxSendTick = HAL_GetTick();
    return HAL_OK;
}

/**
  * @brief  处理DMA内存0传输完成中断
  * @param  hdma DMA句柄
  */
static void UART_DmaM0CompleteCallback(DMA_HandleTypeDef *hdma)
{
    UartBlock_T *block = (UartBlock_T *)hdma->Parent;
    if (block != NULL)
    {
        UART_DmaConsumeTo(block, block->RxTempBufferSize);
    }
}

/**
  * @brief  处理DMA内存1传输完成中断
  * @param  hdma DMA句柄
  */
static void UART_DmaM1CompleteCallback(DMA_HandleTypeDef *hdma)
{
    UartBlock_T *block = (UartBlock_T *)hdma->Parent;
    if (block != NULL)
    {
        UART_DmaConsumeTo(block, block->RxTempBufferSize * 2U);
    }
}

/**
  * @brief  处理DMA内存0过半传输中断
  * @param  hdma DMA句柄
  */
static void UART_DmaM0HalfCompleteCallback(DMA_HandleTypeDef *hdma)
{
    UartBlock_T *block = (UartBlock_T *)hdma->Parent;
    if (block != NULL)
    {
        UART_DmaConsumeTo(block, block->RxTempBufferSize / 2U);
    }
}

/**
  * @brief  处理DMA内存1过半传输中断
  * @param  hdma DMA句柄
  */
static void UART_DmaM1HalfCompleteCallback(DMA_HandleTypeDef *hdma)
{
    UartBlock_T *block = (UartBlock_T *)hdma->Parent;
    if (block != NULL)
    {
        UART_DmaConsumeTo(block, block->RxTempBufferSize + (block->RxTempBufferSize / 2U));
    }
}

/**
  * @brief  处理DMA错误中断
  * @param  hdma DMA句柄
  */
static void UART_DmaErrorCallback(DMA_HandleTypeDef *hdma)
{
    UartBlock_T *block = (UartBlock_T *)hdma->Parent;
    if (block != NULL)
    {
        block->RxDmaRunning = 0U;
        UART_ReceiveToIdle(block);
    }
}

/**
  * @brief  串口接收数据
  * @param  block 串口控制块指针
  */
static void UART_ReceiveToIdle(UartBlock_T *block)
{
    LL_USART_EnableIT_IDLE(block->UART_Handle.Instance);

    if (block->RxDMA_IRQnHandle.Instance == NULL)
    {
        block->RxSendTick = HAL_GetTick();
        HAL_UARTEx_ReceiveToIdle_IT(&block->UART_Handle, (uint8_t *)block->RxTempBuffer, block->RxTempBufferSize - 1);
    }
    else
    {
        if (block->RxDmaRunning != 0U)
        {
            block->RxSendTick = HAL_GetTick();
            return;
        }
        if (UART_StartDmaReceive(block) != HAL_OK)
        {
            block->RxDmaRunning = 0U;
        }
    }
}

/**
  * @brief  设置指定UART端口的波特率
  * @param  comX 目标UART端口号
  * @param  newBaud 期望设置的波特率值
  * @note   该函数会先禁用目标UART外设，重新计算并设置波特率参数，同时固定停止位为1位，最后重新启用UART外设。
  * 1. USART1/6使用独立的时钟源，其他USART使用另一组时钟源
  * 2. 设置前会自动读取当前UART的预分频器(Prescaler)配置
  * 3. 函数内部会自动禁用/启用UART，无需外部操作
  * 4. 波特率设置期间UART无法收发数据，建议在空闲时调用
  */
void UART_SetBaudRate(UartPort_T comX, uint32_t newBaud)
{
    uint32_t usartClk = 0;
    UartBlock_T *block = UART_FindBlockByPort(comX);
    if (block == NULL) { return; }
    if (block->RxDMA_IRQnHandle.Instance != NULL)
    {
        block->RxDmaRunning = 0U;
        HAL_UART_DMAStop(&block->UART_Handle);
    }
    USART_TypeDef *USARTx = block->UART_Handle.Instance;
    
    /* 获取USART时钟源频率 */
    if (USARTx == USART1 || USARTx == USART6)
    {
        usartClk = LL_RCC_GetUSARTClockFreq(LL_RCC_USART16_CLKSOURCE);
    }
    else
    {
        usartClk = LL_RCC_GetUSARTClockFreq(LL_RCC_USART234578_CLKSOURCE);
    }
    
    /* 获取当前Prescaler */
    uint32_t prescaler = LL_USART_GetPrescaler(USARTx);

    /* 必须先Disable */
    LL_USART_Disable(USARTx);
    
    /* 设置新波特率 */
    block->UART_Handle.Init.BaudRate = newBaud;
    LL_USART_SetBaudRate(USARTx, usartClk, prescaler, LL_USART_OVERSAMPLING_16, newBaud);
    LL_USART_Enable(USARTx);

    /* 重新启动接收 */
    UART_ReceiveToIdle(block);
}

/**
  * @brief  设置指定UART端口的校验位模式
  * @param  comX 目标UART端口号
  * @param  parity 期望设置的校验位类型（UART_PARITY_ODD/EVEN/NONE）
  * @note   该函数会先禁用目标UART外设，根据指定的校验位类型更新配置，并同步更新句柄中的校验位配置，最后重新启用UART外设。
  * 1. 校验位设置会影响UART帧格式，需与通信对端保持一致
  * 2. 函数内部会自动禁用/启用UART，无需外部操作
  * 3. 非法的校验位参数会被忽略，保持原有配置
  * 4. 校验位更改期间UART无法收发数据
  * 5. 启用校验位后，数据位会自动调整为7位，无校验时为8位(硬件默认)
  */
void UART_SetParity(UartPort_T comX, uint32_t parity)
{
    UartBlock_T *block = UART_FindBlockByPort(comX);
    if (block == NULL) { return; }
    if (block->RxDMA_IRQnHandle.Instance != NULL)
    {
        block->RxDmaRunning = 0U;
        HAL_UART_DMAStop(&block->UART_Handle);
    }
    USART_TypeDef *USARTx = block->UART_Handle.Instance;
    
    /* 必须先Disable */
    LL_USART_Disable(USARTx);
    block->UART_Handle.Init.Parity = parity;
    switch(parity)
    {
        case UART_PARITY_ODD: LL_USART_SetParity(USARTx, LL_USART_PARITY_ODD); break;
        case UART_PARITY_EVEN: LL_USART_SetParity(USARTx, LL_USART_PARITY_EVEN); break;
        case UART_PARITY_NONE: LL_USART_SetParity(USARTx, LL_USART_PARITY_NONE); break;
        default: break;
    }
    LL_USART_Enable(USARTx);

    /* 重新启动接收 */
    UART_ReceiveToIdle(block);
}

/**
  * @brief  设置指定UART端口的停止位长度
  * @param  comX 目标UART端口号
  * @param  stopBits 期望设置的停止位长度（UART_STOPBITS_0_5/1/1_5/2）
  * @note   该函数会先禁用目标UART外设，根据指定的停止位长度更新配置，并同步更新句柄中的停止位配置，最后重新启用UART外设。
  * 1. 停止位长度需与通信对端保持一致，否则会导致数据解析错误
  * 2. 函数内部会自动禁用/启用UART，无需外部操作
  * 3. 非法的停止位参数会被忽略，保持原有配置
  * 4. 停止位更改期间UART无法收发数据
  * 5. 0.5/1.5位停止位仅在USART工作在智能卡模式下有效(常规串口不推荐使用)
  */
void UART_SetStopBits(UartPort_T comX, uint32_t stopBits)
{
    UartBlock_T *block = UART_FindBlockByPort(comX);
    if (block == NULL) { return; }
    if (block->RxDMA_IRQnHandle.Instance != NULL)
    {
        block->RxDmaRunning = 0U;
        HAL_UART_DMAStop(&block->UART_Handle);
    }
    USART_TypeDef *USARTx = block->UART_Handle.Instance;
    
    /* 必须先Disable */
    LL_USART_Disable(USARTx);
    block->UART_Handle.Init.StopBits = stopBits;
    switch(stopBits)
    {
        case UART_STOPBITS_0_5: LL_USART_SetStopBitsLength(USARTx, LL_USART_STOPBITS_0_5); break;
        case UART_STOPBITS_1: LL_USART_SetStopBitsLength(USARTx, LL_USART_STOPBITS_1); break;
        case UART_STOPBITS_1_5: LL_USART_SetStopBitsLength(USARTx, LL_USART_STOPBITS_1_5); break;
        case UART_STOPBITS_2: LL_USART_SetStopBitsLength(USARTx, LL_USART_STOPBITS_2); break;
        default: break;
    }
    LL_USART_Enable(USARTx);

    /* 重新启动接收 */
    UART_ReceiveToIdle(block);
}

/**
  * @brief  根据串口外设地址查找对应的控制块结构体
  * @param  usartX 目标串口外设地址
  * @retval 返回对应的串口控制块指针，若找不到返回NULL
  */
static UartBlock_T *UART_FindBlockByDevice(USART_TypeDef *usartX)
{
    /* 寻找具体串口的控制块 */
    if (usartX == USART1)
    {
#if defined(UART1_ENABLE) && UART1_ENABLE != 0
        return &s_Uart1Block;
#else
        return NULL;
#endif
    }
    if (usartX == USART2)
    {
#if defined(UART2_ENABLE) && UART2_ENABLE != 0
        return &s_Uart2Block;
#else
        return NULL;
#endif
    }
    if (usartX == USART3)
    {
#if defined(UART3_ENABLE) && UART3_ENABLE != 0
        return &s_Uart3Block;
#else
        return NULL;
#endif
    }
    if (usartX == UART4)
    {
#if defined(UART4_ENABLE) && UART4_ENABLE != 0
        return &s_Uart4Block;
#else
        return NULL;
#endif
    }
    if (usartX == UART5)
    {
#if defined(UART5_ENABLE) && UART5_ENABLE != 0
        return &s_Uart5Block;
#else
        return NULL;
#endif
    }
    if (usartX == USART6)
    {
#if defined(UART6_ENABLE) && UART6_ENABLE != 0
        return &s_Uart6Block;
#else
        return NULL;
#endif
    }
    if (usartX == UART7)
    {
#if defined(UART7_ENABLE) && UART7_ENABLE != 0
        return &s_Uart7Block;
#else
        return NULL;
#endif
    }
    return NULL;
}

/**
  * @brief  设置UART开始接收回调函数
  * @param  comX UART端口号
  * @param  finishCallback 接收完成回调函数指针
  */
void UART_SetTransmitStartCallback(UartPort_T comX, void (*finishCallback)(UartPort_T comX))
{
    UartBlock_T *block = UART_FindBlockByPort(comX);
    if (block == NULL) { return; }
    block->transmitStartCallback = finishCallback;
}

/**
  * @brief  设置UART接收完成回调函数
  * @param  comX UART端口号
  * @param  finishCallback 接收完成回调函数指针
  */
void UART_SetReceiveFinishCallback(UartPort_T comX, void (*finishCallback)(UartPort_T comX, uint8_t *buffer, uint32_t length))
{
    UartBlock_T *block = UART_FindBlockByPort(comX);
    if (block == NULL) { return; }
    block->receiveFinishCallback = finishCallback;
}

/**
  * @brief  设置UART发送完成回调函数
  * @param  comX UART端口号
  * @param  finishCallback 发送完成回调函数指针
  * @note   回调函数会在中断上下文中执行，应保持简短，避免耗时操作。传入NULL可取消之前设置的回调函数。
  */
void UART_SetTransmitFinishCallback(UartPort_T comX, void (*finishCallback)(UartPort_T comX))
{
    UartBlock_T *block = UART_FindBlockByPort(comX);
    if (block == NULL) { return; }
    block->transmitFinishCallback = finishCallback;
}

/**
  * @brief  发送字节数组
  * @param  comX 目标串口号
  * @param  array 待发送数组指针
  * @param  size 数据大小(字节)
  */
void UART_SendArray(UartPort_T comX, uint8_t *array, uint16_t size)
{
    UartBlock_T *block = UART_FindBlockByPort(comX);
    if (block == NULL) { return; }
    if (!block->TxEnable) { return; }
    
#if UART_TX_USE_BUFFER
    /* 处理写入缓冲区 */
    FIFO_WriteBuffer(&block->TxFIFO, array, size);

    /* 调用串口接收回调函数 */
    if (block->transmitStartCallback != NULL)
    {
        block->transmitStartCallback(comX);
    }
#else
    USART_TypeDef *USARTx = block->UART_Handle.Instance;
    
    /* 调用串口接收回调函数 */
    if (block->transmitStartCallback != NULL)
    {
        block->transmitStartCallback(comX);
    }
    
    /* 使用LL库传输串口内容 */
    for (uint16_t i = 0; i < size; i++)
    {
        LL_USART_TransmitData8(USARTx, array[i]);

        /* Wait for transmission complete */
        while(LL_USART_IsActiveFlag_TC(USARTx) == 0);
    }
    
    /* 调用串口接收回调函数 */
    if (block->transmitFinishCallback != NULL)
    {
        block->transmitFinishCallback(comX);
    }
#endif
}

/**
  * @brief  发送C字符串
  * @param  comX 目标串口号
  * @param  string 待发送的C字符串(以'\0'结尾)
  * @note   自动计算字符串长度(不包含终止符)
  */
void UART_SendString(UartPort_T comX, const char *string)
{
    uint32_t length = strnlen(string, UART_BUFFER_SIZE);   /* 获取有效字符长度 */
    UART_SendArray(comX, (uint8_t *)string, length);       /* 类型转换后发送 */
}

/**
  * @brief  格式化输出（类似printf）
  * @param  comX 目标串口号
  * @param  format 格式化字符串
  */
void UART_Printf(UartPort_T comX, const char *format, ...)
{
    /* 创建临时缓冲区(足够大的静态缓冲区) */
    va_list arg;           /* 可变参数列表对象 */
    va_start(arg, format); /* 初始化可变参数 */
    uint16_t sendLength = vsnprintf((char*)s_UartBuffer, UART_BUFFER_SIZE, format, arg);
    if (sendLength > 0 && sendLength < UART_BUFFER_SIZE)
    {
        UART_SendArray(comX, s_UartBuffer, sendLength);
    }
    va_end(arg); /* 清理可变参数 */
}

/**
  * @brief  发送字节数组（立即发送，不使用缓冲区）
  * @param  comX 目标串口号
  * @param  array 待发送数组指针
  * @param  size 数据大小(字节)
  */
void UART_SendArrayImm(UartPort_T comX, uint8_t *array, uint16_t size)
{
    BSP_DISABLE_INT();
    
    // 1. 清除可能挂起的中断和标志
    UartBlock_T *block = UART_FindBlockByPort(comX);
    LL_USART_ClearFlag_TC(block->UART_Handle.Instance);
    FIFO_Clear(&block->TxFIFO);

    // 2. 确保USART使能并处于活动状态
    LL_USART_Enable(block->UART_Handle.Instance);
    
    // 3. 发送缓冲区数据
    for (uint8_t i = 0; i < size; i++)
    {
        LL_USART_TransmitData8(block->UART_Handle.Instance, array[i]);
        while(LL_USART_IsActiveFlag_TC(block->UART_Handle.Instance) == 0);
    }
    BSP_ENABLE_INT();
}

/**
  * @brief  发送C字符串（立即发送，不使用缓冲区）
  * @param  comX 目标串口号
  * @param  string 待发送的C字符串(以'\0'结尾)
  * @note   自动计算字符串长度(不包含终止符)
  */
void UART_SendStringImm(UartPort_T comX, const char *string)
{
    uint32_t length = strnlen(string, UART_BUFFER_SIZE);        /* 获取有效字符长度 */
    UART_SendArrayImm(comX, (uint8_t *)string, length);         /* 类型转换后发送 */
}

/**
  * @brief  格式化输出（立即发送，不使用缓冲区）
  * @param  comX 目标串口号
  * @param  format 格式化字符串
  */
void UART_PrintfImm(UartPort_T comX, const char *format, ...)
{
    /* 创建临时缓冲区(足够大的静态缓冲区) */
    va_list arg;           /* 可变参数列表对象 */
    va_start(arg, format); /* 初始化可变参数 */
    uint16_t sendLength = vsnprintf((char*)s_UartBuffer, UART_BUFFER_SIZE, format, arg);
    if (sendLength > 0 && sendLength < UART_BUFFER_SIZE)
    {
        UART_SendArrayImm(comX, s_UartBuffer, sendLength);
    }
    va_end(arg); /* 清理可变参数 */
}

/**
  * @brief  格式化输出(可提供参数列表)
  * @param  comX 目标串口号
  * @param  format 格式化字符串
  * @param  arg 可变参数列表
  */
void UART_VaListPrintf(UartPort_T comX, const char *format, va_list arg)
{
    /* 创建临时缓冲区(足够大的静态缓冲区) */
    uint16_t sendLength = vsnprintf((char*)s_UartBuffer, UART_BUFFER_SIZE, format, arg);
    if (sendLength > 0 && sendLength < UART_BUFFER_SIZE)
    {
        UART_SendArray(comX, s_UartBuffer, sendLength);
    }
}

/**
  * @brief  清空指定串口的接收FIFO
  * @param  comX 目标串口号
  */
void UART_ClearRxFIFO(UartPort_T comX)
{
    /* 获取串口控制块 */
    UartBlock_T *block = UART_FindBlockByPort(comX);
    if (block == NULL || block->RxFIFO.size == 0) { return; }

    FIFO_Clear(&block->RxFIFO);
}

/**
  * @brief  清空指定串口的发送FIFO
  * @param  comX 目标串口号
  */
void UART_ClearTxFIFO(UartPort_T comX)
{
    /* 获取串口控制块 */
    UartBlock_T *block = UART_FindBlockByPort(comX);
    if (block == NULL || block->RxFIFO.size == 0) { return; }

    FIFO_Clear(&block->TxFIFO);
}

#if UART_TX_USE_BUFFER
/**
  * @brief  处理发送的数据
  * @param  comX 目标串口号
  * @retval 发送状态
  */
UartTxState_T UART_ProcessTx(UartPort_T comX)
{
    /* 获取串口控制块 */
    UartBlock_T *block = UART_FindBlockByPort(comX);
    if (block == NULL || block->RxFIFO.size == 0) { return UART_TX_STATE_ERROR; }

    /* 检查串口是否正在发送 */
    if (block->TxBusyFlag)
    {
        /* 串口忙，但检查FIFO中是否还有数据 */
        if (FIFO_GetLength(&block->TxFIFO) > 0)
        {
            return UART_TX_STATE_HAS_DATA; /* 还有数据等待发送 */
        }
        return UART_TX_STATE_BUSY; /* 仅忙，无待发数据 */
    }

    /* 尝试从FIFO读取数据 */
    uint16_t dataLength = FIFO_ReadBuffer(&block->TxFIFO, block->TxTempBuffer, block->TxTempBufferSize);

    if (dataLength > 0)
    {
        /* 有数据需要发送，启动发送 */
        block->TxBusyFlag = TRUE;
        HAL_StatusTypeDef status = HAL_UART_Transmit_IT(&block->UART_Handle, block->TxTempBuffer, dataLength);

        /* 发送完成处理 */
        if (status == HAL_OK)
        {
            /* 检查FIFO中是否还有剩余数据 */
            if (FIFO_GetLength(&block->TxFIFO) > 0)
            {
                return UART_TX_STATE_HAS_DATA; /* 本次发送已启动，但还有更多数据 */
            }
            return UART_TX_STATE_BUSY; /* 本次发送已启动，无更多数据 */
        }
        else
        {
            /* 发送启动失败，重置标志 */
            block->TxBusyFlag = FALSE;
            return UART_TX_STATE_ERROR;
        }
    }
    else
    {
        /* 调用串口接收回调函数 */
        if (block->transmitFinishCallback != NULL)
        {
            block->transmitFinishCallback(comX);
        }

        /* FIFO中没有数据 */
        return UART_TX_STATE_COMPLETE;
    }
}
#endif

/**
  * @brief  处理接收的数据
  * @param  comX 目标串口号
  * @retval 接收状态
  */
UartRxState_T UART_ProcessRx(UartPort_T comX)
{
    /* 获取串口控制块 */
    UartBlock_T *block = UART_FindBlockByPort(comX);
    if (block == NULL || block->RxFIFO.size == 0) { return UART_RX_STATE_ERROR; }

    /* 判断数据长度，只有在有数据时才进行接收 */
    HAL_NVIC_DisableIRQ(block->UART_IRQn);
    if (block->RxDMA_IRQnHandle.Instance != NULL)
    {
        HAL_NVIC_DisableIRQ(block->RxDMA_IRQnIrqn);
    }
    uint16_t dataLength = FIFO_ReadBuffer(&block->RxFIFO, s_UartBuffer, UART_BUFFER_SIZE);
    if (block->RxDMA_IRQnHandle.Instance != NULL)
    {
        HAL_NVIC_EnableIRQ(block->RxDMA_IRQnIrqn);
    }
    HAL_NVIC_EnableIRQ(block->UART_IRQn);

    /* 调用原始数据回调 */
    if (dataLength > 0)
    {
        UART_RawDataProtocolHandler(block->PortNumber, s_UartBuffer, dataLength);
        if (FIFO_GetLength(&block->RxFIFO) > 0) { return UART_RX_STATE_HAS_DATA; }
        else { return UART_RX_STATE_COMPLETE; }
    }

    /* 未接收到数据，判断接收超时时间，如果超时则重新接收 */
    if ((Timer_GetDiffMs(block->RxSendTick)) > UART_RX_TIMEOUT)
    {
        UART_ReceiveToIdle(block);
        return UART_RX_STATE_ERROR;
    }
    
    return UART_RX_STATE_COMPLETE;
}

/**
  * @brief  检查接收FIFO中是否包含指定字节数组
  * @param  comX 目标串口号
  * @param  array 待查找的字节数组指针
  * @param  size 数组长度
  * @retval 1表示已收到，0表示未收到
  */
uint8_t UART_IsReceivedArray(UartPort_T comX, uint8_t *array, uint16_t size)
{
    /* 获取串口控制块 */
    UartBlock_T *block = UART_FindBlockByPort(comX);
    if (block == NULL || block->RxFIFO.size == 0) { return 0; }

    /* 使用KMP算法查找字节串 */
    return FIFO_IsContains(&block->RxFIFO, array, size);
}

/**
  * @brief  检查接收FIFO中是否包含指定字符串
  * @param  comX 目标串口号
  * @param  string 待查找的C字符串
  * @retval 1表示已收到，0表示未收到
  */
uint8_t UART_IsReceivedString(UartPort_T comX, const char *string)
{
    uint32_t length = strnlen(string, UART_BUFFER_SIZE);
    return UART_IsReceivedArray(comX, (uint8_t*)string, length);
}

/**
  * @brief  串口基础初始化函数
  * @param  comX 目标串口号
  */
void UART_BaseInit(UartPort_T comX)
{
    UartBlock_T *block = UART_FindBlockByPort(comX);
    if (block == NULL) { return; }
    
    /* 停止串口中断 */
    HAL_NVIC_DisableIRQ(block->UART_IRQn);
    if (block->RxDMA_IRQnHandle.Instance != NULL)
    {
        HAL_NVIC_DisableIRQ(block->RxDMA_IRQnIrqn);
    }
    
    /* 停止当前传输 */
    block->RxDmaRunning = 0U;
    HAL_UART_DMAStop(&block->UART_Handle);
    HAL_UART_Abort(&block->UART_Handle);
    
    /* 反初始化 */
    HAL_UART_DeInit(&block->UART_Handle);
    
    /* USART硬件参数配置 */
    block->UART_Handle.Instance = block->UART_Handle.Instance;
    block->UART_Handle.Init.BaudRate = 115200;
    block->UART_Handle.Init.WordLength = UART_WORDLENGTH_8B;
    block->UART_Handle.Init.StopBits = UART_STOPBITS_1;
    block->UART_Handle.Init.Parity = UART_PARITY_NONE;
    
    if (block->RxEnable && !block->TxEnable)
    {
        block->UART_Handle.Init.Mode = UART_MODE_RX;
    }
    else if (block->TxEnable && !block->RxEnable)
    {
        block->UART_Handle.Init.Mode = UART_MODE_TX;
    }
    else
    {
        block->UART_Handle.Init.Mode = UART_MODE_TX_RX;
    }
    
    block->UART_Handle.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    block->UART_Handle.Init.OverSampling = UART_OVERSAMPLING_16;
    block->UART_Handle.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
    block->UART_Handle.Init.ClockPrescaler = UART_PRESCALER_DIV1;
    block->UART_Handle.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
    block->receiveFinishCallback = NULL;
    if (HAL_UART_Init(&block->UART_Handle) != HAL_OK)
    {
        Assert_Failed(__FILE__, __LINE__);
    }
    if (HAL_UARTEx_SetTxFifoThreshold(&block->UART_Handle, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
    {
        Assert_Failed(__FILE__, __LINE__);
    }
    if (HAL_UARTEx_SetRxFifoThreshold(&block->UART_Handle, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
    {
        Assert_Failed(__FILE__, __LINE__);
    }
    if (HAL_UARTEx_DisableFifoMode(&block->UART_Handle) != HAL_OK)
    {
        Assert_Failed(__FILE__, __LINE__);
    }

    /* 使能中断 */
    LL_USART_EnableIT_IDLE(block->UART_Handle.Instance);

    /* RX DMA初始化 */
    if (block->RxDMA_IRQnHandle.Instance != NULL)
    {
        HAL_DMA_DeInit(&block->RxDMA_IRQnHandle);
        
        block->RxDMA_IRQnHandle.Init.Request = block->RxDMA_Request;
        block->RxDMA_IRQnHandle.Init.Direction = DMA_PERIPH_TO_MEMORY;
        block->RxDMA_IRQnHandle.Init.PeriphInc = DMA_PINC_DISABLE;
        block->RxDMA_IRQnHandle.Init.MemInc = DMA_MINC_ENABLE;
        block->RxDMA_IRQnHandle.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
        block->RxDMA_IRQnHandle.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
        block->RxDMA_IRQnHandle.Init.Mode = DMA_CIRCULAR;
        block->RxDMA_IRQnHandle.Init.Priority = DMA_PRIORITY_VERY_HIGH;
        block->RxDMA_IRQnHandle.Init.FIFOMode = DMA_FIFOMODE_ENABLE;
        block->RxDMA_IRQnHandle.Init.FIFOThreshold = DMA_FIFO_THRESHOLD_FULL;
        block->RxDMA_IRQnHandle.Init.MemBurst = DMA_MBURST_SINGLE;
        block->RxDMA_IRQnHandle.Init.PeriphBurst = DMA_PBURST_SINGLE;

        if (HAL_DMA_Init(&block->RxDMA_IRQnHandle) != HAL_OK)
        {
            Assert_Failed(__FILE__, __LINE__);
        }
        __HAL_LINKDMA(&block->UART_Handle, hdmarx, block->RxDMA_IRQnHandle);
        /* DMA回调需要直接取得串口控制块 */
        block->RxDMA_IRQnHandle.Parent = block;
        
        BSP_NVIC_Init(block->RxDMA_IRQnIrqn, 7, 0);
    }
    
    block->UART_Handle.Instance->ICR = 0xFFFFFFFF;

    /* 开启串口中断 */
    BSP_NVIC_Init(block->UART_IRQn, 7, 0);
    
    /* 接收串口数据 */
    UART_ReceiveToIdle(block);
    block->InitFlag = 1;
}

/**
  * @brief  初始化所有串口
  */
void UART_Init(void)
{
    RCC_PeriphCLKInitTypeDef periphClkInitStruct = { 0 };

    __HAL_RCC_DMA1_CLK_ENABLE();
    __HAL_RCC_USART1_CLK_ENABLE();
    __HAL_RCC_USART2_CLK_ENABLE();
    __HAL_RCC_USART3_CLK_ENABLE();
    __HAL_RCC_UART4_CLK_ENABLE();
    __HAL_RCC_UART5_CLK_ENABLE();
    __HAL_RCC_USART6_CLK_ENABLE();
    __HAL_RCC_UART7_CLK_ENABLE();

    periphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_USART1 | RCC_PERIPHCLK_USART2 | RCC_PERIPHCLK_USART3 |
                                               RCC_PERIPHCLK_UART4 | RCC_PERIPHCLK_UART5 | RCC_PERIPHCLK_USART6 | 
                                               RCC_PERIPHCLK_UART7;
    periphClkInitStruct.Usart16ClockSelection = RCC_USART16CLKSOURCE_D2PCLK2;
    periphClkInitStruct.Usart234578ClockSelection = RCC_USART234578CLKSOURCE_D2PCLK1;
    if (HAL_RCCEx_PeriphCLKConfig(&periphClkInitStruct) != HAL_OK)
    {
        Assert_Failed(__FILE__, __LINE__);
    }
    
    periphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_USART1;
    periphClkInitStruct.Usart16ClockSelection = RCC_USART16CLKSOURCE_D2PCLK2;
    if (HAL_RCCEx_PeriphCLKConfig(&periphClkInitStruct) != HAL_OK)
    {
        Assert_Failed(__FILE__, __LINE__);
    }
    
#if defined(UART1_ENABLE) && UART1_ENABLE != 0
    BSP_GPIO_InitEx(UART1_TX_PORT, UART1_TX_PIN, OUT_AF_PP, GPIO_AF7_USART1);
    BSP_GPIO_InitEx(UART1_RX_PORT, UART1_RX_PIN, OUT_AF_PP, GPIO_AF7_USART1);
    UART_BaseInit(COM1);
#endif
    
#if defined(UART2_ENABLE) && UART2_ENABLE != 0
    BSP_GPIO_InitEx(UART2_TX_PORT, UART2_TX_PIN, OUT_AF_PP, GPIO_AF7_USART2);
    BSP_GPIO_InitEx(UART2_RX_PORT, UART2_RX_PIN, OUT_AF_PP, GPIO_AF7_USART2);
    UART_BaseInit(COM2);
#endif

#if defined(UART3_ENABLE) && UART3_ENABLE != 0
    BSP_GPIO_InitEx(UART3_TX_PORT, UART3_TX_PIN, OUT_AF_PP, GPIO_AF7_USART3);
    BSP_GPIO_InitEx(UART3_RX_PORT, UART3_RX_PIN, OUT_AF_PP, GPIO_AF7_USART3);
    UART_BaseInit(COM3);
#endif

#if defined(UART4_ENABLE) && UART4_ENABLE != 0
    BSP_GPIO_InitEx(UART4_TX_PORT, UART4_TX_PIN, OUT_AF_PP, GPIO_AF8_UART4);
    BSP_GPIO_InitEx(UART4_RX_PORT, UART4_RX_PIN, OUT_AF_PP, GPIO_AF8_UART4);
    UART_BaseInit(COM4);
#endif

#if defined(UART5_ENABLE) && UART5_ENABLE != 0
    BSP_GPIO_InitEx(UART5_TX_PORT, UART5_TX_PIN, OUT_AF_PP, GPIO_AF8_UART5);
    BSP_GPIO_InitEx(UART5_RX_PORT, UART5_RX_PIN, OUT_AF_PP, GPIO_AF14_UART5);
    UART_BaseInit(COM5);
#endif

#if defined(UART6_ENABLE) && UART6_ENABLE != 0
    BSP_GPIO_InitEx(UART6_RX_PORT, UART6_RX_PIN, OUT_AF_PP, GPIO_AF7_USART6);
    UART_BaseInit(COM6);
#endif

#if defined(UART7_ENABLE) && UART7_ENABLE != 0
    BSP_GPIO_InitEx(UART7_RX_PORT, UART7_RX_PIN, OUT_AF_PP, GPIO_AF11_UART7);
    UART_BaseInit(COM7);
#endif
}

/**
  * @brief  接收事件回调函数(在使用高级接收服务后调用的Rx事件通知)
  * @param  huart UART句柄
  * @param  size 应用接收缓冲区中可用的数据量
  */
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t size)
{
    UartBlock_T *block = UART_FindBlockByDevice(huart->Instance);

    if (block == NULL) { return; }
    if (block->RxDmaRunning != 0U)
    {
        /* 循环DMA不停止，仅根据DMA当前位置补交IDLE期间的字节 */
        UART_DmaConsume(block);
        LL_USART_ClearFlag_IDLE(block->UART_Handle.Instance);
        return;
    }

    if (block->RxDMA_IRQnHandle.Instance != NULL)
    {
        UART_ReceiveToIdle(block);
        return;
    }

    LL_USART_ClearFlag_IDLE(block->UART_Handle.Instance);
    FIFO_WriteOrMove(&block->RxFIFO, (void *)(uintptr_t)block->RxTempBuffer, size);
    if (block->receiveFinishCallback != NULL)
    {
        block->receiveFinishCallback(block->PortNumber, (uint8_t *)block->RxTempBuffer, size);
    }
    UART_ReceiveToIdle(block);
}

#if UART_TX_USE_BUFFER
/**
  * @brief  发送事件回调函数(在使用发送服务后调用的Tx事件通知)
  * @param  huart UART句柄
  */
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
    UartBlock_T *block = UART_FindBlockByDevice(huart->Instance);
    if (block == NULL) { return; }
    block->TxBusyFlag = FALSE;
}
#endif

/**
  * @brief  事件错误回调函数
  * @param  huart UART句柄
  */
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    UartBlock_T *block = UART_FindBlockByDevice(huart->Instance);
    if (block == NULL) { return; }
    if (block->RxDmaRunning == 0U)
    {
        UART_ReceiveToIdle(block);
    }
    LL_USART_ClearFlag_ORE(huart->Instance);
}

/**
  * @brief  清空标志位
  * @param  huart UART句柄
  */
void UART_ClearFlagIrq(UART_HandleTypeDef *huart)
{
    LL_USART_ClearFlag_TXFE(huart->Instance);
}

/* 以下为中断处理函数 */
#if defined(UART1_ENABLE) && UART1_ENABLE != 0
/**
  * @brief  USART1全局中断处理函数
  */
void USART1_IRQHandler(void)
{
    HAL_UART_IRQHandler(&s_Uart1Block.UART_Handle);
    UART_ClearFlagIrq(&s_Uart1Block.UART_Handle);
}

/**
  * @brief  DMA1_Stream0全局中断处理函数
  */
void DMA1_Stream0_IRQHandler(void)
{
    HAL_DMA_IRQHandler(&s_Uart1Block.RxDMA_IRQnHandle);
}
#endif

#if defined(UART2_ENABLE) && UART2_ENABLE != 0
/**
  * @brief  USART2全局中断处理函数
  */
void USART2_IRQHandler(void)
{
    HAL_UART_IRQHandler(&s_Uart2Block.UART_Handle);
    UART_ClearFlagIrq(&s_Uart2Block.UART_Handle);
}

/**
  * @brief  DMA1_Stream1全局中断处理函数
  */
void DMA1_Stream1_IRQHandler(void)
{
    HAL_DMA_IRQHandler(&s_Uart2Block.RxDMA_IRQnHandle);
}
#endif

#if defined(UART3_ENABLE) && UART3_ENABLE != 0
/**
  * @brief  USART3全局中断处理函数
  */
void USART3_IRQHandler(void)
{
    HAL_UART_IRQHandler(&s_Uart3Block.UART_Handle);
    UART_ClearFlagIrq(&s_Uart3Block.UART_Handle);
}

/**
  * @brief  DMA1_Stream2全局中断处理函数
  */
void DMA1_Stream2_IRQHandler(void)
{
    HAL_DMA_IRQHandler(&s_Uart3Block.RxDMA_IRQnHandle);
}
#endif

#if defined(UART4_ENABLE) && UART4_ENABLE != 0
/**
  * @brief  UART4全局中断处理函数
  */
void UART4_IRQHandler(void)
{
    HAL_UART_IRQHandler(&s_Uart4Block.UART_Handle);
    UART_ClearFlagIrq(&s_Uart4Block.UART_Handle);
}

/**
  * @brief  DMA1_Stream3全局中断处理函数
  */
void DMA1_Stream3_IRQHandler(void)
{
    HAL_DMA_IRQHandler(&s_Uart4Block.RxDMA_IRQnHandle);
}
#endif

#if defined(UART5_ENABLE) && UART5_ENABLE != 0
/**
  * @brief  UART5全局中断处理函数
  */
void UART5_IRQHandler(void)
{
    HAL_UART_IRQHandler(&s_Uart5Block.UART_Handle);
    UART_ClearFlagIrq(&s_Uart5Block.UART_Handle);
}

/**
  * @brief  DMA1_Stream4全局中断处理函数
  */
void DMA1_Stream4_IRQHandler(void)
{
    HAL_DMA_IRQHandler(&s_Uart5Block.RxDMA_IRQnHandle);
}
#endif

#if defined(UART6_ENABLE) && UART6_ENABLE != 0
/**
  * @brief  USART6全局中断处理函数
  */
void USART6_IRQHandler(void)
{
    HAL_UART_IRQHandler(&s_Uart6Block.UART_Handle);
    UART_ClearFlagIrq(&s_Uart6Block.UART_Handle);
}
#endif

#if defined(UART7_ENABLE) && UART7_ENABLE != 0
/**
  * @brief  UART7全局中断处理函数
  */
void UART7_IRQHandler(void)
{
    HAL_UART_IRQHandler(&s_Uart7Block.UART_Handle);
    UART_ClearFlagIrq(&s_Uart7Block.UART_Handle);
}
#endif
