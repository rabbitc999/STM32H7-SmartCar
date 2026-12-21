#ifndef __BSP_JPEG_DECODE_H
#define __BSP_JPEG_DECODE_H

/* 头文件引用 */
#include "stm32h7xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

/* 宏定义 */
#define CHUNK_SIZE_IN  ((uint32_t)(64 * 1024)) /* 单次解码输入数据最大长度 */
#define CHUNK_SIZE_OUT ((uint32_t)(64 * 1024)) /* 单次解码输出数据最大长度 */

/* 枚举类型 */
/**
  * @brief  枚举类型
  */
typedef enum tagJpegDecodeStatus_T
{
    JPEG_DECODE_START = 0,   /* 解码开始 */
    JPEG_DECODE_COMPLETE = 1 /* 解码完成 */
} JpegDecodeStatus_T;

/* 函数声明 */
/**
  * @brief  JPEG底层初始化、MDMA初始化以及中断配置
  * @param  hJpeg JPEG句柄
  * @return 无返回值
  */
void Jpeg_MspInit(JPEG_HandleTypeDef *hJpeg);
/**
  * @brief  JPEG解码器初始化
  * @return 无返回值
  */
void Jpeg_Init(void);
/**
  * @brief  开始JPEG硬件解码，使用DMA传输数据
  * @param  sourceAddress JPG图片源地址
  * @param  frameSize JPG图片大小
  * @param  destAddress 解码输出区地址
  * @return 无返回值
  */
void Jpeg_StartDecode(uint32_t sourceAddress, uint32_t frameSize, uint32_t destAddress);
/**
  * @brief  等待硬件JPEG解码结束
  * @return 返回处理结果
  */
uint8_t Jpeg_WaitDecodeEnd(void);
/**
  * @brief  数据获取回调函数，当图片数据过多时，需要分包读取
  * @param  hJpeg JPEG句柄
  * @param  nbDecodedData 要操作的数据长度
  * @return 无返回值
  */
void Jpeg_GetDataCallback(JPEG_HandleTypeDef *hJpeg, uint32_t nbDecodedData);
/**
  * @brief  数据更新回调函数，因为每次最大输出长度为 CHUNK_SIZE_OUT ，当图片数据过多时，需要分多次解码
  * @param  hJpeg JPEG句柄
  * @param  pDataOut 输出缓冲区地址
  * @param  outDataLength 要操作的数据长度
  * @return 无返回值
  */
void Jpeg_DataReadyCallback(JPEG_HandleTypeDef *hJpeg, uint8_t *pDataOut, uint32_t outDataLength);
/**
  * @brief  解码出错回调函数，当解码发生错误时，会进入该函数
  * @param  hJpeg JPEG句柄
  * @return 无返回值
  */
void Jpeg_ErrorCallback(JPEG_HandleTypeDef *hJpeg);
/**
  * @brief  JPEG解码结束回调函数，解码结束后，会进入该中断
  * @param  hJpeg JPEG句柄
  * @return 无返回值
  */
void Jpeg_DecodeCpltCallback(JPEG_HandleTypeDef *hJpeg);
/**
  * @brief  JPEG中断处理函数
  * @return 无返回值
  */
void JPEG_IRQHandler(void);
/**
  * @brief  MDMA中断处理函数
  * @return 无返回值
  */
void MDMA_IRQHandler(void);

/* 外部变量声明 */
extern JPEG_HandleTypeDef g_hJpeg;    /* JPEG句柄 */
extern uint32_t g_frameBufferAddress; /* 解码输出缓冲区地址 */
extern uint32_t g_jpegSourceAddress;  /* JPG图片源地址 */
extern uint32_t g_inputFrameSize;     /* 当前输入缓冲区地址 */
extern uint32_t g_inputFrameIndex;    /* 地址索引 */

#ifdef __cplusplus
}
#endif

#endif /* __BSP_JPEG_DECODE_H */
