/**
 ****************************************************************************************************
 * @file        sdmmc_sdcard.c
 * @author      正点原子团队(ALIENTEK)
 * @version     V1.0
 * @date        2022-09-06
 * @brief       SD卡 驱动代码
 * @license     Copyright (c) 2020-2032, 广州市星翼电子科技有限公司
 ****************************************************************************************************
 * @attention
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
#include "bsp_sdmmc_sdcard.h"
#include "bsp_periph.h"
#include "string.h"

/* SDMMC1的信号线: SD1_D0 ~ SD1_D3/SD1_CLK/SD1_CMD 引脚 定义
 * 如果你使用了其他引脚做SDMMC1的信号线,修改这里写定义即可适配.
 * 注意, 这里仅支持SDMMC1, 我们使用的也是SDMMC1. 不支持SDMMMC2.
 * 另外, 由于SDMMC1的IO口复用功能都是AF12, 这里就不独立再定义每个IO口的AF功能了
 */

#define SD1_D0_GPIO_PORT GPIOC
#define SD1_D0_GPIO_PIN  GPIO_PIN_8
#define SD1_D1_GPIO_PORT GPIOC
#define SD1_D1_GPIO_PIN  GPIO_PIN_9
#define SD1_D2_GPIO_PORT GPIOC
#define SD1_D2_GPIO_PIN  GPIO_PIN_10
#define SD1_D3_GPIO_PORT GPIOC
#define SD1_D3_GPIO_PIN  GPIO_PIN_11
#define SD1_CLK_GPIO_PORT GPIOC
#define SD1_CLK_GPIO_PIN  GPIO_PIN_12
#define SD1_CMD_GPIO_PORT GPIOD
#define SD1_CMD_GPIO_PIN  GPIO_PIN_2

SD_HandleTypeDef g_SdHandle;               /* SD卡句柄 */
HAL_SD_CardInfoTypeDef g_SdCardInfoHandle; /* SD卡信息结构体 */

/**
 * @brief       初始化SD卡
 * @param       无
 * @retval      返回值: HAL_OK 初始化正确；其他值，初始化错误
 */
uint8_t SDMMC_SD_Init(void)
{
    /* SD1_D0引脚模式设置 */
    BSP_GPIO_InitEx(SD1_D0_GPIO_PORT, SD1_D0_GPIO_PIN, OUT_AF_PP, GPIO_AF12_SDIO1);
    BSP_GPIO_InitEx(SD1_D1_GPIO_PORT, SD1_D1_GPIO_PIN, OUT_AF_PP, GPIO_AF12_SDIO1);
    BSP_GPIO_InitEx(SD1_D2_GPIO_PORT, SD1_D2_GPIO_PIN, OUT_AF_PP, GPIO_AF12_SDIO1);
    BSP_GPIO_InitEx(SD1_D3_GPIO_PORT, SD1_D3_GPIO_PIN, OUT_AF_PP, GPIO_AF12_SDIO1);
    BSP_GPIO_InitEx(SD1_CLK_GPIO_PORT, SD1_CLK_GPIO_PIN, OUT_AF_PP, GPIO_AF12_SDIO1);
    BSP_GPIO_InitEx(SD1_CMD_GPIO_PORT, SD1_CMD_GPIO_PIN, OUT_AF_PP, GPIO_AF12_SDIO1);
    
    /* 初始化外设时钟 */
    RCC_PeriphCLKInitTypeDef periphClkInitStruct = { 0 };
    periphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_SDMMC;
    periphClkInitStruct.SdmmcClockSelection = RCC_SDMMCCLKSOURCE_PLL; /* SDMMC时钟 */
    if (HAL_RCCEx_PeriphCLKConfig(&periphClkInitStruct) != HAL_OK)
    {
        Assert_Failed(__FILE__, __LINE__);
    }
    
    /* 开启SDMMC时钟 */
    __HAL_RCC_SDMMC1_CLK_ENABLE();
        
    /* 初始化SDMMC1实例 */
    g_SdHandle.Instance = SDMMC1;
    g_SdHandle.Init.ClockEdge = SDMMC_CLOCK_EDGE_RISING; /* 上升沿 */
    g_SdHandle.Init.ClockPowerSave = SDMMC_CLOCK_POWER_SAVE_DISABLE;          /* 空闲时不关闭时钟电源 */
    g_SdHandle.Init.BusWide = SDMMC_BUS_WIDE_4B; /* 4位数据线 */
    g_SdHandle.Init.HardwareFlowControl = SDMMC_HARDWARE_FLOW_CONTROL_DISABLE;         /* 关闭硬件流控 */
    g_SdHandle.Init.ClockDiv = SDMMC_NSpeed_CLK_DIV; /* SD传输时钟频率最大25MHZ */
    
    if (HAL_SD_Init(&g_SdHandle) != HAL_OK)
    {
        Assert_Failed(__FILE__, __LINE__);
        return HAL_ERROR;
    }

    if (HAL_SD_GetCardInfo(&g_SdHandle, &g_SdCardInfoHandle) != HAL_OK)
    {
        Assert_Failed(__FILE__, __LINE__);
        return HAL_ERROR;
    }

//    __HAL_RCC_SDMMC1_FORCE_RESET();
//    __HAL_RCC_SDMMC1_RELEASE_RESET();

    /* NVIC configuration for SDIO interrupts   */
    BSP_NVIC_Init(SDMMC1_IRQn, 14, 0);
    
    return HAL_OK;
}

/**
 * @brief       获取卡信息函数
 * @param       cardInfo:SD卡信息句柄
 * @retval      返回值:读取卡信息状态值
 */
uint8_t SDMMC_GetCardInfo(void)
{
    uint8_t state;
    state = HAL_SD_GetCardInfo(&g_SdHandle, &g_SdCardInfoHandle);
    return state;
}

/**
 * @brief       判断SD卡是否可以传输(读写)数据
 * @param       无
 * @retval      返回值: SD_TRANSFER_OK      传输完成，可以继续下一次传输
 *                      SD_TRANSFER_BUSY    SD卡正忙，不可以进行下一次传输
 */
uint8_t SDMMC_GetCardState(void)
{
    return ((HAL_SD_GetCardState(&g_SdHandle) == HAL_SD_CARD_TRANSFER) ? SD_TRANSFER_OK : SD_TRANSFER_BUSY);
}

/**
 * @brief       读SD卡(fatfs/usb调用)
 * @param       pBuf  : 数据缓存区
 * @param       sAddr : 扇区地址
 * @param       cnt   : 扇区个数
 * @retval      0, 正常;  其他, 错误代码(详见SD_Error定义);
 */
uint8_t SDMMC_ReadDisk(uint8_t *pBuf, uint32_t sAddr, uint32_t cnt)
{
    uint8_t state = HAL_OK;
    uint32_t timeOut = SD_TIMEOUT;
    long long lSector = sAddr;
    
    /* 多个sector的读操作 */
    state = HAL_SD_ReadBlocks(&g_SdHandle, (uint8_t *)pBuf, lSector, cnt, timeOut);

    /* 等待SD卡读完 */
    while (SDMMC_GetCardState() != SD_TRANSFER_OK)
    {
        if (timeOut-- == 0)
        {
            state = SD_TRANSFER_BUSY;
        }
    }
    
    return state;
}

/**
 * @brief       写SD卡(fatfs/usb调用)
 * @param       pBuf  : 数据缓存区
 * @param       sAddr : 扇区地址
 * @param       cnt   : 扇区个数
 * @retval      0, 正常;  其他, 错误代码(详见SD_Error定义);
 */
uint8_t SDMMC_WriteDisk(uint8_t *pBuf, uint32_t sAddr, uint32_t cnt)
{
    uint8_t state = HAL_OK;
    uint32_t timeOut = SD_TIMEOUT;
    long long lSector = sAddr;
    
    /* 多个sector的写操作 */
    state = HAL_SD_WriteBlocks(&g_SdHandle, (uint8_t *)pBuf, lSector, cnt, timeOut);

    /* 等待SD卡写完 */
    while (SDMMC_GetCardState() != SD_TRANSFER_OK)
    {
        if (timeOut-- == 0)
        {
            state = SD_TRANSFER_BUSY;
        }
    }
    
    return state;
}

/**
 * @brief SDMMC中断处理函数
 */
void SDMMC1_IRQHandler(void)
{
    HAL_SD_IRQHandler(&g_SdHandle);
}

/**
 * @brief       收集SD卡相关信息并写入指定缓冲区
 * @param       info : 输出缓冲区，用于存储SD卡信息字符串
 * @param       size : 输出缓冲区的最大容量（字节数），避免溢出
 * @retval      无
 * @note        信息格式与原串口打印一致，包含卡类型、制造商ID、容量等关键参数
 */
void SDMMC_GetInfo(char *info, uint32_t size)
{
    uint64_t cardCapacity; /* SD卡容量 */
    HAL_SD_CardCIDTypeDef sdCardCid;
    uint32_t writeLen = 0; /* 已写入缓冲区的长度，用于避免溢出 */

    /* 校验缓冲区有效性 */
    if (info == NULL || size == 0)
    {
        return;
    }

    /* 获取SD卡CID和详细信息 */
    HAL_SD_GetCardCID(&g_SdHandle, &sdCardCid);
    SDMMC_GetCardInfo();

    /* 拼接卡类型信息 */
    switch (g_SdCardInfoHandle.CardType)
    {
    case CARD_SDSC:
        if (g_SdCardInfoHandle.CardVersion == CARD_V1_X)
        {
            writeLen += snprintf(info + writeLen, size - writeLen, "Card Type:SDSC V1\r\n");
        }
        else if (g_SdCardInfoHandle.CardVersion == CARD_V2_X)
        {
            writeLen += snprintf(info + writeLen, size - writeLen, "Card Type:SDSC V2\r\n");
        }
        break;
    case CARD_SDHC_SDXC:
        writeLen += snprintf(info + writeLen, size - writeLen, "Card Type:SDHC\r\n");
        break;
    default:
        writeLen += snprintf(info + writeLen, size - writeLen, "Card Type:Unknown\r\n");
        break;
    }

    /* 计算SD卡总容量 */
    cardCapacity = (uint64_t)(g_SdCardInfoHandle.LogBlockNbr) * (uint64_t)(g_SdCardInfoHandle.LogBlockSize);

    /* 拼接剩余信息（制造商ID、RCA、逻辑块参数、容量、块大小） */
    writeLen += snprintf(info + writeLen, size - writeLen, "Card ManufacturerID:%d\r\n", sdCardCid.ManufacturerID);
    writeLen += snprintf(info + writeLen, size - writeLen, "Card RCA:%d\r\n", g_SdCardInfoHandle.RelCardAdd);
    writeLen += snprintf(info + writeLen, size - writeLen, "LogBlockNbr:%d \r\n", (uint32_t)(g_SdCardInfoHandle.LogBlockNbr));
    writeLen += snprintf(info + writeLen, size - writeLen, "LogBlockSize:%d \r\n", (uint32_t)(g_SdCardInfoHandle.LogBlockSize));
    writeLen += snprintf(info + writeLen, size - writeLen, "Card Capacity:%d MB\r\n", (uint32_t)(cardCapacity >> 20));
    writeLen += snprintf(info + writeLen, size - writeLen, "Card BlockSize:%d\r\n\r\n", g_SdCardInfoHandle.BlockSize);

    /* 确保缓冲区以字符串结束符结尾（避免乱码） */
    if (writeLen < size - 1)
    {
        info[writeLen] = '\0';
    }
    else if (size > 0)
    {
        info[size - 1] = '\0';
    }
}