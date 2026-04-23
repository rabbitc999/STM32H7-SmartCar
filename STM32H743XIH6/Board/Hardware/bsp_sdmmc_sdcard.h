/**
 ****************************************************************************************************
 * @file        sdmmc_sdcard.h
 * @author      正点原子团队(ALIENTEK)
 * @version     V1.0
 * @date        2022-09-06
 * @brief       SD卡 驱动代码
 * @license     Copyright (c) 2020-2032, 广州市星翼电子科技有限公司
 ****************************************************************************************************
 * @attention
 *
 * 实验平台:正点原子 阿波罗 H743开发板
 * 在线视频:www.yuanzige.com
 * 技术论坛:www.openedv.com
 * 公司网址:www.alientek.com
 * 购买地址:openedv.taobao.com
 *
 * 修改说明
 * V1.0 20220906
 * 第一次发布
 *
 ****************************************************************************************************
 */

#ifndef __SDMMC_SDCARD_H
#define __SDMMC_SDCARD_H

#include "bsp_system.h"

/******************************************************************************************/

#define SD_TIMEOUT                     ((uint32_t)0000010000) /* 超时时间 */
#define SD_TRANSFER_OK                 ((uint8_t)0x00)       /* 传输完成 */
#define SD_TRANSFER_BUSY               ((uint8_t)0x01)       /* 卡正忙 */

/* 根据 SD_HandleTypeDef 定义的宏，用于快速计算容量 */
#define SD_TOTAL_SIZE_BYTE(__Handle__) (((uint64_t)((__Handle__)->SdCard.LogBlockNbr) * ((__Handle__)->SdCard.LogBlockSize)) >> 0)
#define SD_TOTAL_SIZE_KB(__Handle__)   (((uint64_t)((__Handle__)->SdCard.LogBlockNbr) * ((__Handle__)->SdCard.LogBlockSize)) >> 10)
#define SD_TOTAL_SIZE_MB(__Handle__)   (((uint64_t)((__Handle__)->SdCard.LogBlockNbr) * ((__Handle__)->SdCard.LogBlockSize)) >> 20)
#define SD_TOTAL_SIZE_GB(__Handle__)   (((uint64_t)((__Handle__)->SdCard.LogBlockNbr) * ((__Handle__)->SdCard.LogBlockSize)) >> 30)

extern SD_HandleTypeDef g_SdHandle;                 /* SD卡句柄 */
extern HAL_SD_CardInfoTypeDef g_SdCardInfoHandle;   /* SD卡信息结构体 */

/******************************************************************************************/

uint8_t SDMMC_SD_Init(void);
uint8_t SDMMC_GetCardInfo(void);
uint8_t SDMMC_GetCardState(void);
uint8_t SDMMC_ReadDisk(uint8_t *pBuf, uint32_t sAddr, uint32_t cnt);
uint8_t SDMMC_WriteDisk(uint8_t *pBuf, uint32_t sAddr, uint32_t cnt);

#endif
