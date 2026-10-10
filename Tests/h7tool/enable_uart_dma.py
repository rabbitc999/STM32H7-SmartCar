from pathlib import Path
root=Path('STM32H743XIH6/Board/Hardware')
p=root/'bsp_uart.h';s=p.read_bytes().decode('latin1');s=s.replace('    /* '+s.split('    /* ')[1] if False else '    volatile uint32_t RxDmaPosition;', '''    DMA_HandleTypeDef TxDMA_IRQnHandle;
    IRQn_Type TxDMA_IRQnIrqn;
    uint16_t TxDMA_Request;
    volatile uint32_t TxBytes, TxErrors, TxDroppedBytes, TxCompleteEvents;
    uint16_t TxPendingLength;

    volatile uint32_t RxDmaPosition;''');s=s.replace('    uint8_t TxBusyFlag;','    volatile uint8_t TxBusyFlag;');p.write_bytes(s.encode('latin1'))
p=root/'bsp_uart.c';s=p.read_bytes().decode('latin1')
for port in range(1,6):
 s=s.replace(f's_Uart{port}TxTempBuffer[UART{port}_TX_TEMP_BUFFER_SIZE];',f's_Uart{port}TxTempBuffer[UART{port}_TX_TEMP_BUFFER_SIZE] __attribute__((aligned(32)));')
 controller,stream=(1,port+4) if port<=3 else (2,port-3)
 req='USART'+str(port) if port<=3 else 'UART'+str(port)
 marker=f'    .UART_Handle.Instance = {req},'
 s=s.replace(marker,marker+f'\n    .TxDMA_IRQnHandle.Instance = DMA{controller}_Stream{stream},\n    .TxDMA_IRQnIrqn = DMA{controller}_Stream{stream}_IRQn,\n    .TxDMA_Request = DMA_REQUEST_{req}_TX,')
for port,stream,dev in [(6,3,'USART6'),(7,4,'UART7')]:
 marker=f'    .UART_Handle.Instance = {dev},'
 s=s.replace(marker,marker+f'\n    .RxDMA_IRQnHandle.Instance = DMA2_Stream{stream},\n    .RxDMA_IRQnIrqn = DMA2_Stream{stream}_IRQn,')
s=s.replace('    FIFO_WriteBuffer(&block->TxFIFO, array, size);','''    uint32_t written = FIFO_WriteBuffer(&block->TxFIFO, array, size);
    block->TxDroppedBytes += size - written;''')
s=s.replace('    uint16_t dataLength = FIFO_ReadBuffer(&block->TxFIFO, block->TxTempBuffer, block->TxTempBufferSize);','''    if (block->TxPendingLength == 0)
    {
        block->TxPendingLength = FIFO_ReadBuffer(&block->TxFIFO, block->TxTempBuffer, block->TxTempBufferSize);
    }
    uint16_t dataLength = block->TxPendingLength;''')
s=s.replace('        HAL_StatusTypeDef status = HAL_UART_Transmit_IT(&block->UART_Handle, block->TxTempBuffer, dataLength);','''        SCB_CleanDCache_by_Addr((uint32_t *)block->TxTempBuffer, (dataLength + 31U) & ~31U);
        HAL_StatusTypeDef status = HAL_UART_Transmit_DMA(&block->UART_Handle, block->TxTempBuffer, dataLength);''')
s=s.replace('        if (status == HAL_OK)\r\n        {','''        if (status == HAL_OK)
        {
            block->TxBytes += dataLength;
            block->TxPendingLength = 0;
            __HAL_DMA_DISABLE_IT(&block->TxDMA_IRQnHandle, DMA_IT_HT);''')
s=s.replace('            block->TxBusyFlag = FALSE;\r\n            return UART_TX_STATE_ERROR;','''            block->TxBusyFlag = FALSE;
            block->TxErrors++;
            return UART_TX_STATE_HAS_DATA;''')
marker='    /* RX DMA'
a=s.index(marker)
s=s[:a]+'''    /* TX uses normal DMA: only queued bytes are sent, with no repetition. */
    if (block->TxEnable && block->TxDMA_IRQnHandle.Instance != NULL)
    {
        __HAL_RCC_DMA1_CLK_ENABLE();
        __HAL_RCC_DMA2_CLK_ENABLE();
        DMA_HandleTypeDef *dma = &block->TxDMA_IRQnHandle;
        dma->Init.Request = block->TxDMA_Request;
        dma->Init.Direction = DMA_MEMORY_TO_PERIPH;
        dma->Init.PeriphInc = DMA_PINC_DISABLE;
        dma->Init.MemInc = DMA_MINC_ENABLE;
        dma->Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
        dma->Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
        dma->Init.Mode = DMA_NORMAL;
        dma->Init.Priority = DMA_PRIORITY_LOW;
        dma->Init.FIFOMode = DMA_FIFOMODE_DISABLE;
        if (HAL_DMA_Init(dma) != HAL_OK) Assert_Failed(__FILE__, __LINE__);
        __HAL_LINKDMA(&block->UART_Handle, hdmatx, block->TxDMA_IRQnHandle);
        BSP_NVIC_Init(block->TxDMA_IRQnIrqn, 7, 0);
    }

'''+s[a:]
s=s.replace('        HAL_DMA_DeInit(&block->RxDMA_IRQnHandle);','        __HAL_RCC_DMA1_CLK_ENABLE();\n        __HAL_RCC_DMA2_CLK_ENABLE();\n        HAL_DMA_DeInit(&block->RxDMA_IRQnHandle);')
s=s.replace('    block->TxBusyFlag = FALSE;\r\n}\r\n#endif','    block->TxCompleteEvents++;\n    block->TxBusyFlag = FALSE;\n}\n#endif')
for port in range(1,8):
 if port<=5:
  controller,stream=(1,port+4) if port<=3 else (2,port-3);kind='Tx'
 else:controller,stream,kind=2,port-3,'Rx'
 s+=f'''
#if defined(UART{port}_ENABLE) && UART{port}_ENABLE != 0
void DMA{controller}_Stream{stream}_IRQHandler(void)
{{
    HAL_DMA_IRQHandler(&s_Uart{port}Block.{kind}DMA_IRQnHandle);
}}
#endif
'''
p.write_bytes(s.replace('\r\n','\n').replace('\n','\r\n').encode('latin1'))
