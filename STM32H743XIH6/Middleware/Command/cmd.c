#include "cmd.h"

static struct __CmdState {
    CmdState_T frameState;
    uint16_t frameStart;
    uint8_t commandId , funcId;
    uint16_t dataLength;
    uint32_t receivedCrc;
    char frameBuffer[CMD_STR_BUFFER_SIZE];
    uint16_t frameIndex;
} s_CmdState[CMD_COM_COUNT];

/**
 * @brief 初始化命令
 */
void CMD_Init(void)
{
    CMD_HexProcInit();
    CMD_StringProcInit();
    
    g_CMD.receiveMode |= 0x01;   // 默认COM1可接收数据
}

/**
 * @brief 解析十六进制命令协议数据
 * 
 * 使用状态机解析接收到的十六进制格式命令数据。协议格式：
 * 帧头(0x55 0xAA) + 命令ID + 功能ID + 数据长度 + 数据 + 校验码 + 帧尾(0xFF 0xFE)
 * 
 * @param comX 串口号，标识数据来源的通信接口
 * @param rxData 接收数据缓冲区指针
 * @param rxDataLength 接收数据的长度
 * @param strictMode 严格模式，会校验最后数据与校验位是否严格匹配
 * @return 是否解析到一个完整的HEX数据
 * @note 校验失败时会自动发送错误响应
 */
uint8_t CMD_ProcessDFA(uint8_t comX, uint8_t *rxData, uint16_t rxDataLength, uint8_t strictMode)
{
    CmdHexDataPacket_T packet;
    uint8_t hasCmd = 0;
    struct __CmdState *CmdState = &s_CmdState[comX];

    /* 进行协议解析 */
    for (uint16_t i = 0; i < rxDataLength; i++)
    {
        uint8_t ch = rxData[i];

        /* 状态机协议处理 */
        switch (CmdState->frameState)
        {
        case CMD_STATE_HEX_IDLE:
        {
            if (ch == CMD_HEX_HEADER_1)  /* 命令开头帧 */
            {
                CmdState->frameState = CMD_STATE_HEX_START;  /* 命令/文本接收状态 */
                CmdState->dataLength = 0;
                hasCmd = 0;
            }
            else if (isalpha(ch) || ch == '_')
            {
                CmdState->frameIndex = 0;
                CmdState->frameBuffer[CmdState->frameIndex++] = ch;
                CmdState->frameState = CMD_STATE_STR_RECEIVE;
            }
            else
            {
                CMD_IDLE_Read(comX, ch);
            }
            break;
        }
        case CMD_STATE_HEX_START:  /* 等待帧头第二个字节 0xAA */
        {
            if (ch == CMD_HEX_HEADER_2)
            {
                CmdState->frameState = CMD_STATE_HEX_CMD_ID;
            }
            else
            {
                CmdState->frameState = CMD_STATE_HEX_IDLE;  /* 帧头错误，重置 */
            }
            break;
        }
        case CMD_STATE_HEX_CMD_ID:  /* 接收命令ID */
        {
            CmdState->commandId = ch;
            CmdState->frameState = CMD_STATE_HEX_FUNC_ID;
            break;
        }
        case CMD_STATE_HEX_FUNC_ID:          /* 接收功能ID */
        {
            CmdState->funcId = ch;
            CmdState->frameState = CMD_STATE_HEX_LEN_H;
            break;
        }
        case CMD_STATE_HEX_LEN_H:
        {
            CmdState->dataLength = ((uint16_t)ch) << 8; /* 暂存高位 */
            CmdState->frameState = CMD_STATE_HEX_LEN_L;
            break;
        }
        case CMD_STATE_HEX_LEN_L:
        {
            CmdState->dataLength |= (uint16_t)ch; /* 组合低位，得到完整长度 */
            CmdState->frameStart = i + 1; /* 数据开始位置 */

            if (CmdState->dataLength == 0)
            {
                CmdState->frameState = CMD_STATE_HEX_CRC_1; /* 无数据，直接跳到CRC接收 */
            }
            else
            {
                CmdState->frameState = CMD_STATE_HEX_DATA;
            }
            break;
        }
        case CMD_STATE_HEX_DATA:
        {
            /* 检查缓冲区剩余数据是否足够一个完整的数据段 */
            if ((i + CmdState->dataLength) > rxDataLength)
            {
                /* 数据不完整，重置状态机，等待后续数据 */
                CmdState->frameState = CMD_STATE_HEX_IDLE;
            }
            else
            {
                /* 数据完整，直接跳过整个数据段 */
                /* 将 i 指向数据段的最后一个字节 */
                i = CmdState->frameStart + CmdState->dataLength - 1;
                /* 设置下一个状态为接收CRC */
                CmdState->frameState = CMD_STATE_HEX_CRC_1;
            }
            break;
        }
        case CMD_STATE_HEX_CRC_1:
        {
            CmdState->receivedCrc = ((uint32_t)ch) << 24;
            CmdState->frameState = CMD_STATE_HEX_CRC_2;
            break;
        }
        case CMD_STATE_HEX_CRC_2:
        {
            CmdState->receivedCrc |= ((uint32_t)ch) << 16;
            CmdState->frameState = CMD_STATE_HEX_CRC_3;
            break;
        }
        case CMD_STATE_HEX_CRC_3:
        {
            CmdState->receivedCrc |= ((uint32_t)ch) << 8;
            CmdState->frameState = CMD_STATE_HEX_CRC_4;
            break;
        }
        case CMD_STATE_HEX_CRC_4:
        {
            CmdState->receivedCrc |= (uint32_t)ch;
            CmdState->frameState = CMD_STATE_HEX_END_1;
            break;
        }
        case CMD_STATE_HEX_END_1:  /* 等待帧尾第一个字节 0xFF */
        {
            if (ch == CMD_HEX_FOOTER_1)
            {
                CmdState->frameState = CMD_STATE_HEX_END_2;
            }
            else
            {
                CmdState->frameState = CMD_STATE_HEX_IDLE;  /* 帧尾错误，重置 */
            }
            break;
        }
        case CMD_STATE_HEX_END_2:  /* 等待帧尾第二个字节 0xFE */
        {
            if (ch == CMD_HEX_FOOTER_2)
            {
                uint8_t checkPassed = TRUE;
                uint32_t calculatedCrc = 0;
                
                if (strictMode)
                {
                    static uint8_t crcCalcBuffer[4096]; // 假设最大数据长度不超过4096字节
                    uint16_t crcDataLength = 4 + CmdState->dataLength; // 命令ID+功能ID+数据长度+数据
                    
                    // 填充缓冲区：命令ID + 功能ID + 数据长度 + 数据
                    crcCalcBuffer[0] = CmdState->commandId;
                    crcCalcBuffer[1] = CmdState->funcId;
                    crcCalcBuffer[2] = (CmdState->dataLength >> 8) & 0xFF; // 大端序
                    crcCalcBuffer[3] = CmdState->dataLength & 0xFF;
                    
                    // 复制数据部分
                    if (CmdState->dataLength > 0) {
                        Memory_Copy(&crcCalcBuffer[4], &rxData[CmdState->frameStart], CmdState->dataLength);
                    }
                    
                    calculatedCrc = CMD_CalcCRC32(crcCalcBuffer, crcDataLength);
                    
                    checkPassed = (calculatedCrc == CmdState->receivedCrc);
                }
                
                /* 判断CRC校验是否成立，或者是否处于非严格模式 */
                if (checkPassed)
                {
                    /* HEX帧接收完成，调用回调函数 */
                    packet.commandId = CmdState->commandId;
                    packet.funcId = CmdState->funcId;
                    packet.data = &rxData[CmdState->frameStart];
                    packet.dataLength = CmdState->dataLength;
                    CMD_HexProcess(comX, &packet);
                    hasCmd = 1;
                }
                else
                {
                    uint8_t data[9] = { 0 };
                    
                    packet.commandId = CmdState->commandId;
                    packet.funcId = CMD_HEX_CALLBACK_ERROR;
                    packet.data = data;
                    packet.dataLength = 9;
                    
                    CMD_HexWriteInt8(&packet, 0, CMD_HEX_CHECK_ERROR_CMD);
                    CMD_HexWriteInt32(&packet, 1, calculatedCrc);
                    CMD_HexWriteInt32(&packet, 5, CmdState->receivedCrc);
                    
                    CMD_SendHexData(comX, &packet);
                    CmdState->frameState = CMD_STATE_HEX_IDLE;
                }
            }
            /* 无论是否成功，都重置状态机 */
            CmdState->frameState = CMD_STATE_HEX_IDLE;
            break;
        }
        case CMD_STATE_STR_RECEIVE:
        {
            if (ch == '\n' || CmdState->frameIndex >= CMD_STR_BUFFER_SIZE) /* 命令帧尾为\r\n */
            {
                if (CmdState->frameBuffer[CmdState->frameIndex - 1] == '\r' || CmdState->frameIndex >= CMD_STR_BUFFER_SIZE) { CmdState->frameIndex--; }
                CmdState->frameBuffer[CmdState->frameIndex] = '\0'; /* 添加结束符便于处理字符串 */
                CMD_StrProcess(comX, CmdState->frameBuffer, CmdState->frameIndex);
                CmdState->frameState = CMD_STATE_HEX_IDLE;
            }
            else
            {
                CmdState->frameBuffer[CmdState->frameIndex++] = ch;
            }
            break;
        }
        default:
        {
            CmdState->frameState = CMD_STATE_HEX_IDLE;
            break;
        }
        }
    }
    
    return hasCmd;
}
