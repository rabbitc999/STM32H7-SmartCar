/*
 * ICM42688.c
 *
 *  Created on: 2026年5月2日
 *      Author: rabbitc
 */

#include "bsp_icm42688.h"

/* SPI配置 */
#define IMU_SPI_CS_PIN       GPIO_Pin_10
#define IMU_SPI_CS_PORT      GPIOC
#define IMU_SPI_SCK_PIN      GPIO_Pin_3
#define IMU_SPI_SCK_PORT     GPIOB
#define IMU_SPI_MISO_PIN     GPIO_Pin_4
#define IMU_SPI_MISO_PORT    GPIOB
#define IMU_SPI_MOSI_PIN     GPIO_Pin_5
#define IMU_SPI_MOSI_PORT    GPIOB

ImuDevice_T g_ImuDevice;

/**
 * @brief 选择或取消选择SPI设备
 * @param state 1表示选择设备，0表示取消选择设备
 */
static inline void MPU_SPI_WR_CS(uint8_t state)
{
    BSP_GPIO_WritePin(IMU_SPI_CS_PORT, IMU_SPI_CS_PIN, state);
}

/**
 * @brief 读取SPI设备的MISO引脚状态
 * @return 1表示MISO引脚为高电平，0表示为低电平
 */
static inline uint8_t MPU_SPI_RD_MISO(void)
{
    return BSP_GPIO_ReadPin(IMU_SPI_MISO_PORT, IMU_SPI_MISO_PIN);
}

/**
 * @brief 通过SPI向MPU寄存器写入单个字节
 * @param state 1表示升高，0表示降低
 */
static inline void MPU_SPI_WR_CLK(uint8_t state)
{
    BSP_GPIO_WritePin(IMU_SPI_SCK_PORT, IMU_SPI_SCK_PIN, state);
}

/**
 * @brief 通过SPI向MPU寄存器写入单个字节
 * @param state 1表示升高，0表示降低
 */
static inline void MPU_SPI_WR_MOSI(uint8_t state)
{
    BSP_GPIO_WritePin(IMU_SPI_MOSI_PORT, IMU_SPI_MOSI_PIN, state);
}

/**
 * @brief 软件SPI传输1个字节
 * @param txData 要发送的数据
 * @return 接收到的数据
 */
static uint8_t MPU_SPI_TransferByte(uint8_t txData)
{
    uint8_t rxData = 0;

    for (uint8_t i = 0; i < 8; i++)
    {
        /* 在时钟上升沿之前设置MOSI数据(CPHA=1要求数据在第一个边沿有效) */
        MPU_SPI_WR_MOSI(txData & 0x80);
        txData <<= 1;

        /* 产生上升沿(从低到高) */
        MPU_SPI_WR_CLK(1); /* 上升沿(此时从机采样数据) */
        Delay_Us(1);


        /* 在时钟高电平期间读取MISO */
        rxData <<= 1;
        if (MPU_SPI_RD_MISO()) rxData |= 0x01;

        /* 产生下降沿(从高到低) */
        MPU_SPI_WR_CLK(0); /* 下降沿(准备下一位数据) */
        Delay_Us(1);
    }
    return rxData;
}

/**
 * @brief 通过SPI向MPU寄存器写入单个字节
 * @param reg 寄存器地址
 * @param data 要写入的数据
 */
static void MPU_SPI_WriteRegister(uint8_t reg, uint8_t data)
{
    MPU_SPI_WR_CS(0);
    MPU_SPI_TransferByte(reg & 0x7F); /* 写命令 */
    MPU_SPI_TransferByte(data);
    MPU_SPI_WR_CS(1);
}

/**
 * @brief 通过SPI从MPU寄存器读取单个字节
 * @param reg 寄存器地址
 * @return 读取到的数据
 */
static uint8_t MPU_SPI_ReadRegister(uint8_t reg)
{
    uint8_t rxData;

    MPU_SPI_WR_CS(0);
    MPU_SPI_TransferByte(reg | 0x80);    /* 读命令 */
    rxData = MPU_SPI_TransferByte(0x00); /* 发送dummy字节 */
    MPU_SPI_WR_CS(1);

    return rxData;
}

/**
 * @brief 通过SPI从MPU读取多个寄存器的数据
 * @param reg 起始寄存器地址
 * @param data 数据缓冲区指针
 * @param len 要读取的数据长度
 */
static void MPU_SPI_ReadBuffer(uint8_t reg, uint8_t *data, uint16_t len)
{
    MPU_SPI_WR_CS(0);
    MPU_SPI_TransferByte(reg | 0x80); /* 读命令 */
    for (uint16_t i = 0; i < len; i++)
    {
        data[i] = MPU_SPI_TransferByte(0x00); /* 发送dummy字节 */
    }
    MPU_SPI_WR_CS(1);
}

/**
 * @brief ICM42688 自检
 * @return uint8_t 1-自检失败 0-自检成功
 */
uint8_t ICM42688_SelfCheck(void)
{
    uint8_t timeout = 0;
    uint8_t dat = MPU_SPI_ReadRegister(ICM42688_WHO_AM_I);
    while(dat != 0x47) {
        if(timeout++ > 20) return 1;
        dat = MPU_SPI_ReadRegister(ICM42688_WHO_AM_I);
    }
    return 0;
}

/**
 * @brief ICM42688 初始化
 * @param accRange 加速度计量程
 * @param gyroRange 陀螺仪量程
 * @return uint8_t 1-初始化失败 0-初始化成功
 */
uint8_t ICM42688_Init(void)
{
    ICM42688_AccelRange accRange = ICM42688_AFS_2G;
    ICM42688_GyroRange gyroRange = ICM42688_GFS_500DPS;

    /* 配置SCK和MOSI为输出 */
    BSP_GPIO_Init(IMU_SPI_SCK_PORT, IMU_SPI_SCK_PIN, OUT_PP);
    BSP_GPIO_Init(IMU_SPI_MOSI_PORT, IMU_SPI_MOSI_PIN, OUT_PP);

    /* 配置MISO为输入 */
    BSP_GPIO_Init(IMU_SPI_MISO_PORT, IMU_SPI_MISO_PIN, IN_F);

    /* 配置CS引脚 */
    BSP_GPIO_Init(IMU_SPI_CS_PORT, IMU_SPI_CS_PIN, OUT_PP);

    /* 初始化时钟引脚状态 */
    MPU_SPI_WR_CS(1); /* 模式3空闲时为低电平 */

    /* 初始化设备地址 */
    g_ImuDevice.accelInv = 1;
    g_ImuDevice.gyroInv = 1;
    Delay_Ms(100);

    /* 复位设备 */
    MPU_SPI_WriteRegister(ICM42688_PWR_MGMT0, 0x00);
    Delay_Ms(20);

    /* 设置默认量程 (4G, 500DPS) */
    ICM42688_SetRange(accRange, gyroRange);

    /* 启用低噪声模式 */
    MPU_SPI_WriteRegister(ICM42688_PWR_MGMT0, 0x0F);
    Delay_Ms(20);

    g_ImuDevice.InitFlag = 1;

    return ICM42688_SelfCheck();
}

/**
 * @brief 设置ICM42688的量程
 * @param accRange 加速度计量程
 * @param gyroRange 陀螺仪量程
 */
void ICM42688_SetRange(ICM42688_AccelRange accRange, ICM42688_GyroRange gyroRange)
{
    /* 设置加速度计量程 */
    MPU_SPI_WriteRegister(ICM42688_ACCEL_CONFIG0, (accRange << 5) + 8);

    /* 设置陀螺仪量程 */
    MPU_SPI_WriteRegister(ICM42688_GYRO_CONFIG0, (gyroRange << 5) + 8);

    /* 设置转换系数 */
    switch (accRange)
    {
    case ICM42688_AFS_2G:
        g_ImuDevice.accelInv = 2.0f / 32768.0f; /* 加速度计量程为:±2g */
        break;
    case ICM42688_AFS_4G:
        g_ImuDevice.accelInv = 4.0f / 32768.0f; /* 加速度计量程为:±4g */
        break;
    case ICM42688_AFS_8G:
        g_ImuDevice.accelInv = 8.0f / 32768.0f; /* 加速度计量程为:±8g */
        break;
    case ICM42688_AFS_16G:
        g_ImuDevice.accelInv = 16.0f / 32768.0f; /* 加速度计量程为:±16g */
        break;
    default:
        g_ImuDevice.accelInv = 1; /* 不转化为实际数据 */
        break;
    }
    switch (gyroRange)
    {
    case ICM42688_GFS_15_625DPS:
        g_ImuDevice.gyroInv = 15.625f / 32768.0f; /* 陀螺仪量程为:±15.625dps */
        break;
    case ICM42688_GFS_31_25DPS:
        g_ImuDevice.gyroInv = 31.25f / 32768.0f; /* 陀螺仪量程为:±31.25dps */
        break;
    case ICM42688_GFS_62_5DPS:
        g_ImuDevice.gyroInv = 62.5f / 32768.0f; /* 陀螺仪量程为:±62.5dps */
        break;
    case ICM42688_GFS_125DPS:
        g_ImuDevice.gyroInv = 125.0f / 32768.0f; /* 陀螺仪量程为:±125dps */
        break;
    case ICM42688_GFS_250DPS:
        g_ImuDevice.gyroInv = 250.0f / 32768.0f; /* 陀螺仪量程为:±250dps */
        break;
    case ICM42688_GFS_500DPS:
        g_ImuDevice.gyroInv = 500.0f / 32768.0f; /* 陀螺仪量程为:±500dps */
        break;
    case ICM42688_GFS_1000DPS:
        g_ImuDevice.gyroInv = 1000.0f / 32768.0f; /* 陀螺仪量程为:±1000dps */
        break;
    case ICM42688_GFS_2000DPS:
        g_ImuDevice.gyroInv = 2000.0f / 32768.0f; /* 陀螺仪量程为:±2000dps */
        break;
    default:
        g_ImuDevice.gyroInv = 1; /* 不转化为实际数据 */
        break;
    }

    g_ImuDevice.gyroInv *= 2; /* 不知道这里为什么是2倍... */
}

/**
 * @brief 获取ICM42688数据
 */
void ICM42688_GetData(void)
{
    uint8_t buffer[12];

    /* 读取加速度计数据 (6字节) */
    MPU_SPI_ReadBuffer(ICM42688_ACCEL_DATA_X1, buffer, 6);
    g_ImuDevice.accelX = (int16_t)((buffer[0] << 8) | buffer[1]);
    g_ImuDevice.accelY = (int16_t)((buffer[2] << 8) | buffer[3]);
    g_ImuDevice.accelZ = (int16_t)((buffer[4] << 8) | buffer[5]);

    /* 读取陀螺仪数据 (6字节) */
    MPU_SPI_ReadBuffer(ICM42688_GYRO_DATA_X1, buffer, 6);
    g_ImuDevice.gyroX = (int16_t)((buffer[0] << 8) | buffer[1]);
    g_ImuDevice.gyroY = (int16_t)((buffer[2] << 8) | buffer[3]);
    g_ImuDevice.gyroZ = (int16_t)((buffer[4] << 8) | buffer[5]);

    /* 温度读取 */
    MPU_SPI_ReadBuffer(ICM42688_TEMP_DATA1, buffer, 2);
    int16_t rawTemp = (buffer[0] << 8) | buffer[1];
    g_ImuDevice.temperature = (rawTemp / 132.48f) + 25.0f; /* 根据数据手册公式 */
}
