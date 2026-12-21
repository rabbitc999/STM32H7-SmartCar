#ifndef __NRF24L01_H
#define __NRF24L01_H

#include "bsp_system.h"
#include "bsp_nrf24L01_define.h"

/*外部可调用全局数组***********/

extern uint8_t NRF24L01_TxAddress[];
extern uint8_t NRF24L01_TxPacket[];

extern uint8_t NRF24L01_RxAddress[];
extern uint8_t NRF24L01_RxPacket[];

/***********外部可调用全局数组*/

/*函数声明*********************/

/*指令实现*/
/**
  * @brief  NRF24L01读取寄存器（一个字节）
  * @param  RegAddress 指定寄存器地址，范围：0x00~0x1F
  * @return 返回处理结果
  */
uint8_t NRF24L01_ReadReg(uint8_t RegAddress);
/**
  * @brief  NRF24L01读取寄存器（多个字节）
  * @param  RegAddress 指定寄存器地址，范围：0x00~0x1F
  * @param  DataArray 读取得到的数据数组，输出参数
  * @param  Count 指定读取的数量，范围：0~5
  * @return 无返回值
  */
void NRF24L01_ReadRegs(uint8_t RegAddress, uint8_t *DataArray, uint8_t Count);
/**
  * @brief  NRF24L01写入寄存器（一个字节）
  * @param  RegAddress 指定寄存器地址，范围：0x00~0x1F
  * @param  Data 要写入的一个字节数据，范围：0x00~0xFF
  * @return 无返回值
  */
void NRF24L01_WriteReg(uint8_t RegAddress, uint8_t Data);
/**
  * @brief  NRF24L01写入寄存器（多个字节）
  * @param  RegAddress 指定寄存器地址，范围：0x00~0x1F
  * @param  DataArray 要写入的数据数组，输入参数
  * @param  Count 指定写入的数量，范围：0~5
  * @return 无返回值
  */
void NRF24L01_WriteRegs(uint8_t RegAddress, uint8_t *DataArray, uint8_t Count);
/**
  * @brief  NRF24L01读取Rx有效载荷
  * @param  DataArray 读取得到的数据数组，输出参数
  * @param  Count 指定读取的数量，范围：0~32
  * @return 无返回值
  */
void NRF24L01_ReadRxPayload(uint8_t *DataArray, uint8_t Count);
/**
  * @brief  NRF24L01写入Tx有效载荷
  * @param  DataArray 要写入的数据数组，输入参数
  * @param  Count 指定写入的数量，范围：0~32
  * @return 无返回值
  */
void NRF24L01_WriteTxPayload(uint8_t *DataArray, uint8_t Count);
/**
  * @brief  NRF24L01清空Tx FIFO的所有数据
  * @return 无返回值
  */
void NRF24L01_FlushTx(void);
/**
  * @brief  NRF24L01清空Rx FIFO的所有数据
  * @return 无返回值
  */
void NRF24L01_FlushRx(void);
/**
  * @brief  NRF24L01读取状态寄存器
  * @return 返回处理结果
  */
uint8_t NRF24L01_ReadStatus(void);
/**
  * @brief  NRF24L01引脚初始化
  * @return 无返回值
  */
void NRF24L01_GPIO_Init(void);

/*功能函数*/
/**
  * @brief  NRF24L01进入掉电模式（CE = 0，PWR_UP = 0）
  * @return 无返回值
  */
void NRF24L01_PowerDown(void);
/**
  * @brief  NRF24L01进入待机模式1（CE = 0，PWR_UP = 1）
  * @return 无返回值
  */
void NRF24L01_StandbyI(void);
/**
  * @brief  NRF24L01进入接收模式（CE = 1，PWR_UP = 1，PRIM_RX = 1）
  * @return 无返回值
  */
void NRF24L01_Rx(void);
/**
  * @brief  NRF24L01进入发送模式（CE = 1，PWR_UP = 1，PRIM_RX = 0）
  * @return 无返回值
  */
void NRF24L01_Tx(void);

/**
  * @brief  NRF24L01初始化
  * @return 无返回值
  */
void NRF24L01_Init(void);
/**
  * @brief  NRF24L01发送数据包
  * @return 返回处理结果
  */
uint8_t NRF24L01_Send(void);
/**
  * @brief  NRF24L01接收数据包
  * @return 返回处理结果
  */
uint8_t NRF24L01_Receive(void);
/**
  * @brief  NRF24L01更新接收地址
  * @return 无返回值
  */
void NRF24L01_UpdateRxAddress(void);

/*********************函数声明*/


#endif


/*****************江协科技|版权所有****************/
/*****************jiangxiekeji.com*****************/
