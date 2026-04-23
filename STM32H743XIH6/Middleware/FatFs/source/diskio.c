/*-----------------------------------------------------------------------*/
/* Low level disk I/O module SKELETON for FatFs     (C)ChaN, 2025        */
/*-----------------------------------------------------------------------*/
/* If a working storage control module is available, it should be        */
/* attached to the FatFs via a glue function rather than modifying it.   */
/* This is an example of glue functions to attach various exsisting      */
/* storage control modules to the FatFs module with a defined API.       */
/*-----------------------------------------------------------------------*/

#include "ff.h"     /* Basic definitions of FatFs */
#include "diskio.h" /* Declarations FatFs MAI */

/* Example: Declarations of the platform and disk functions in the project */
#include "bsp_system.h"

/* Example: Mapping of physical drive number for each drive */
#define DEV_FLASH                     0 /* Map W25Q64 to physical drive 0 */
#define DEV_SDCARD                    1 /* Map SDCARD to physical drive 1 */

#define W25Q64_SPI_DEFAULT_BLOCK_SIZE 4096
#define SDCARD_DEFAULT_BLOCK_SIZE     512

/*-----------------------------------------------------------------------*/
/* Get Drive Status                                                      */
/*-----------------------------------------------------------------------*/
DSTATUS disk_status(
    BYTE pdrv /* Physical drive nmuber to identify the drive */
)
{
    switch (pdrv)
    {
    case DEV_FLASH:
    {
        if (W25QXX_ReadId() == W25QXX_FLASH_ID) { return RES_OK; }
        return RES_ERROR;
    }
    case DEV_SDCARD:
    {
        if (SDMMC_GetCardInfo() == HAL_OK)
        { 
            if (g_SdCardInfoHandle.LogBlockNbr)
            {
                return RES_OK;
            }
        }
        return RES_ERROR;
    }
    }
    return RES_PARERR;
}

/*-----------------------------------------------------------------------*/
/* Inidialize a Drive                                                    */
/*-----------------------------------------------------------------------*/
DSTATUS disk_initialize(
    BYTE pdrv /* Physical drive nmuber to identify the drive */
)
{
    switch (pdrv)
    {
    case DEV_FLASH:
    {
        if (W25QXX_ReadId() == W25QXX_FLASH_ID) { return RES_OK; }
        return RES_ERROR;
    }
    case DEV_SDCARD:
    {
        if (SDMMC_GetCardInfo() == HAL_OK)
        { 
            if (g_SdCardInfoHandle.LogBlockNbr)
            {
                return RES_OK;
            }
        }
        return RES_ERROR;
    }
    }
    return RES_PARERR;
}

/*-----------------------------------------------------------------------*/
/* Read Sector(s)                                                        */
/*-----------------------------------------------------------------------*/
DRESULT disk_read(
    BYTE pdrv,    /* Physical drive nmuber to identify the drive */
    BYTE *buff,   /* Data buffer to store read data */
    LBA_t sector, /* Start sector in LBA */
    UINT count    /* Number of sectors to read */
)
{
    switch (pdrv)
    {
    case DEV_FLASH:
    {
        uint32_t read_addr = QSPI_DISK_START_ADDRESS + (sector << 12);
        if (W25QXX_ReadBuffer(buff, read_addr, count << 12) == W25QXX_OK)   /* 以4K字节为单位 */
        {
            return RES_OK;
        }
        return RES_ERROR;
    }
    case DEV_SDCARD:
    {
        if (SDMMC_ReadDisk(buff, sector, count) == HAL_OK)
        {
            return RES_OK;
        }
        return RES_ERROR;
    }
    }

    return RES_PARERR;
}

/*-----------------------------------------------------------------------*/
/* Write Sector(s)                                                       */
/*-----------------------------------------------------------------------*/
#if FF_FS_READONLY == 0

DRESULT disk_write(
    BYTE pdrv,        /* Physical drive nmuber to identify the drive */
    const BYTE *buff, /* Data to be written */
    LBA_t sector,     /* Start sector in LBA */
    UINT count        /* Number of sectors to write */
)
{
    switch (pdrv)
    {
    case DEV_FLASH:
    {
        uint32_t total_bytes = count * 4096;  /* 总字节数(假设扇区大小为4096字节) */
        uint32_t write_addr = QSPI_DISK_START_ADDRESS + (sector << 12);   /* 计算实际写入地址 */
        uint32_t current_addr = write_addr;
        uint32_t remaining_bytes = total_bytes;

        /* 循环处理所有需要擦除的块 */
        while (remaining_bytes > 0)
        {
            /* 优先尝试64K擦除(对齐且剩余字节≥64K) */
            if ((current_addr % (64 * 1024)) == 0 && remaining_bytes >= (64 * 1024))
            {
                W25QXX_BlockErase64k(current_addr);
                current_addr += (64 * 1024);
                remaining_bytes -= (64 * 1024);
            }
            /* 其次尝试32K擦除(对齐且剩余字节≥32K) */
            else if ((current_addr % (32 * 1024)) == 0 && remaining_bytes >= (32 * 1024))
            {
                W25QXX_BlockErase32k(current_addr);
                current_addr += (32 * 1024);
                remaining_bytes -= (32 * 1024);
            }
            /* 最后使用4K扇区擦除 */
            else
            {
                uint32_t sector_size = 4 * 1024;
                /* 确保不会超额擦除 */
                if (remaining_bytes < sector_size)
                {
                    sector_size = remaining_bytes;
                }
                W25QXX_SectorErase(current_addr);
                current_addr += sector_size;
                remaining_bytes -= sector_size;
            }
        }

        /* 执行实际写入操作 */
        if (W25QXX_WriteBuffer((uint8_t *)buff, write_addr, total_bytes) == W25QXX_OK)
        {
            return RES_OK;
        }
        return RES_ERROR;
    }
    case DEV_SDCARD:
    {
        if (SDMMC_WriteDisk((uint8_t *)buff, sector, count) == HAL_OK)
        {
            return RES_OK;
        }
        return RES_ERROR;
    }
    }

    return RES_PARERR;
}

#endif

/*-----------------------------------------------------------------------*/
/* Miscellaneous Functions                                               */
/*-----------------------------------------------------------------------*/
DRESULT disk_ioctl(
    BYTE pdrv, /* Physical drive nmuber (0..) */
    BYTE cmd,  /* Control code */
    void *buff /* Buffer to send/receive control data */
)
{
    switch (pdrv)
    {
    case DEV_FLASH:
    {
        switch (cmd)
        {
        case CTRL_SYNC:
            return RES_OK;

        case GET_SECTOR_COUNT:
            *(DWORD *)buff = QSPI_DISK_SECTOR_COUNT;  /* 总的扇区数 */
            return RES_OK;

        case GET_SECTOR_SIZE:
            *(WORD *)buff = QSPI_SECTOR_SIZE;  /* 定义一个扇区大小为4K */
            return RES_OK;

        case GET_BLOCK_SIZE:
            *(DWORD *)buff = W25Q64_SPI_DEFAULT_BLOCK_SIZE;
            return RES_OK;

        default:
            return RES_ERROR;
        }
    }
    case DEV_SDCARD:
    {
        if (SDMMC_GetCardInfo() != HAL_OK) { return RES_ERROR; }
        switch (cmd)
        {
        case CTRL_SYNC:
            return RES_OK;

        case GET_SECTOR_COUNT:
            *(DWORD *)buff = g_SdCardInfoHandle.LogBlockNbr;  /* 总的扇区数 */
            return RES_OK;

        case GET_SECTOR_SIZE:
            *(WORD *)buff = 512;  /* 定义一个扇区大小为4K */
            return RES_OK;

        case GET_BLOCK_SIZE:
            *(DWORD *)buff = g_SdCardInfoHandle.LogBlockSize;
            return RES_OK;

        default:
            return RES_ERROR;
        }
    }
    }

    return RES_ERROR;
}
