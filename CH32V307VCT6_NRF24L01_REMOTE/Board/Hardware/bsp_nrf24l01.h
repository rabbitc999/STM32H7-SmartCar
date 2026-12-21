#ifndef __NRF24L01_H
#define __NRF24L01_H

#include "bsp_nrf24l01_define.h"
#include "bsp_periph.h"
#include <stdint.h>

#include "../../Library/inc/ch32v30x.h"

/*外部可调用全局数组***********/

extern uint8_t NRF24L01_TxAddress[];
extern uint8_t NRF24L01_TxPacket[];

extern uint8_t NRF24L01_RxAddress[];
extern uint8_t NRF24L01_RxPacket[];

/***********外部可调用全局数组*/


/*函数声明*********************/

/*指令实现*/
/**
 * @brief NRF24L01ReadReg。
 * @param RegAddress 输入参数。
 * @return 函数执行结果。
 */
uint8_t NRF24L01_ReadReg(uint8_t RegAddress);
/**
 * @brief NRF24L01ReadRegs。
 * @param RegAddress 输入参数。
 * @param DataArray 输入参数。
 * @param Count 输入参数。
 * @return 无返回值
 */
void NRF24L01_ReadRegs(uint8_t RegAddress, uint8_t *DataArray, uint8_t Count);
/**
 * @brief NRF24L01WriteReg。
 * @param RegAddress 输入参数。
 * @param Data 输入参数。
 * @return 无返回值
 */
void NRF24L01_WriteReg(uint8_t RegAddress, uint8_t Data);
/**
 * @brief NRF24L01WriteRegs。
 * @param RegAddress 输入参数。
 * @param DataArray 输入参数。
 * @param Count 输入参数。
 * @return 无返回值
 */
void NRF24L01_WriteRegs(uint8_t RegAddress, uint8_t *DataArray, uint8_t Count);
/**
 * @brief NRF24L01ReadRxPayload。
 * @param DataArray 输入参数。
 * @param Count 输入参数。
 * @return 无返回值
 */
void NRF24L01_ReadRxPayload(uint8_t *DataArray, uint8_t Count);
/**
 * @brief NRF24L01WriteTxPayload。
 * @param DataArray 输入参数。
 * @param Count 输入参数。
 * @return 无返回值
 */
void NRF24L01_WriteTxPayload(uint8_t *DataArray, uint8_t Count);
/**
 * @brief NRF24L01FlushTx。
 * @return 无返回值
 */
void NRF24L01_FlushTx(void);
/**
 * @brief NRF24L01FlushRx。
 * @return 无返回值
 */
void NRF24L01_FlushRx(void);
/**
 * @brief NRF24L01ReadStatus。
 * @return 函数执行结果。
 */
uint8_t NRF24L01_ReadStatus(void);

/*功能函数*/
/**
 * @brief NRF24L01PowerDown。
 * @return 无返回值
 */
void NRF24L01_PowerDown(void);
/**
 * @brief NRF24L01StandbyI。
 * @return 无返回值
 */
void NRF24L01_StandbyI(void);
/**
 * @brief NRF24L01Rx。
 * @return 无返回值
 */
void NRF24L01_Rx(void);
/**
 * @brief NRF24L01Tx。
 * @return 无返回值
 */
void NRF24L01_Tx(void);

/**
 * @brief NRF24L01初始化。
 * @return 无返回值
 */
void NRF24L01_Init(void);
/**
 * @brief NRF24L01发送。
 * @return 函数执行结果。
 */
uint8_t NRF24L01_Send(void);
/**
 * @brief NRF24L01接收。
 * @return 函数执行结果。
 */
uint8_t NRF24L01_Receive(void);
/**
 * @brief NRF24L01UpdateRxAddress。
 * @return 无返回值
 */
void NRF24L01_UpdateRxAddress(void);

/*********************函数声明*/


#endif


/*****************江协科技|版权所有****************/
/*****************jiangxiekeji.com*****************/
