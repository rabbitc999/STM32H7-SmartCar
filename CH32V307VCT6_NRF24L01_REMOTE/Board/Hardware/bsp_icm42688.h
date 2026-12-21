/*
 * ICM42688.h
 *
 *  Created on: 2026年5月1日
 *      Author: rabbitc
 */

#ifndef HARDWARE_BSP_ICM42688_H_
#define HARDWARE_BSP_ICM42688_H_

#include "bsp_periph.h"

#include "../../Library/inc/ch32v30x.h"

/* ICM42688Bank0内部地址 */
#define ICM42688_DEV_ADDR             0x69
#define ICM42688_DEVICE_CONFIG        0x11
#define ICM42688_DRIVE_CONFIG         0x13
#define ICM42688_INT_CONFIG           0x14
#define ICM42688_FIFO_CONFIG          0x16
#define ICM42688_TEMP_DATA1           0x1D
#define ICM42688_TEMP_DATA0           0x1E
#define ICM42688_ACCEL_DATA_X1        0x1F
#define ICM42688_ACCEL_DATA_X0        0x20
#define ICM42688_ACCEL_DATA_Y1        0x21
#define ICM42688_ACCEL_DATA_Y0        0x22
#define ICM42688_ACCEL_DATA_Z1        0x23
#define ICM42688_ACCEL_DATA_Z0        0x24
#define ICM42688_GYRO_DATA_X1         0x25
#define ICM42688_GYRO_DATA_X0         0x26
#define ICM42688_GYRO_DATA_Y1         0x27
#define ICM42688_GYRO_DATA_Y0         0x28
#define ICM42688_GYRO_DATA_Z1         0x29
#define ICM42688_GYRO_DATA_Z0         0x2A
#define ICM42688_TMST_FSYNCH          0x2B
#define ICM42688_TMST_FSYNCL          0x2C
#define ICM42688_INT_STATUS           0x2D
#define ICM42688_FIFO_COUNTH          0x2E
#define ICM42688_FIFO_COUNTL          0x2F
#define ICM42688_FIFO_DATA            0x30
#define ICM42688_APEX_DATA0           0x31
#define ICM42688_APEX_DATA1           0x32
#define ICM42688_APEX_DATA2           0x33
#define ICM42688_APEX_DATA3           0x34
#define ICM42688_APEX_DATA4           0x35
#define ICM42688_APEX_DATA5           0x36
#define ICM42688_INT_STATUS2          0x37
#define ICM42688_INT_STATUS3          0x38
#define ICM42688_SIGNAL_PATH_RESET    0x4B
#define ICM42688_INTF_CONFIG0         0x4C
#define ICM42688_INTF_CONFIG1         0x4D
#define ICM42688_PWR_MGMT0            0x4E
#define ICM42688_GYRO_CONFIG0         0x4F
#define ICM42688_ACCEL_CONFIG0        0x50
#define ICM42688_GYRO_CONFIG1         0x51
#define ICM42688_GYRO_ACCEL_CONFIG0   0x52
#define ICM42688_ACCEL_CONFIG1        0x53
#define ICM42688_TMST_CONFIG          0x54
#define ICM42688_APEX_CONFIG0         0x56
#define ICM42688_SMD_CONFIG           0x57
#define ICM42688_FIFO_CONFIG1         0x5F
#define ICM42688_FIFO_CONFIG2         0x60
#define ICM42688_FIFO_CONFIG3         0x61
#define ICM42688_FSYNC_CONFIG         0x62
#define ICM42688_INT_CONFIG0          0x63
#define ICM42688_INT_CONFIG1          0x64
#define ICM42688_INT_SOURCE0          0x65
#define ICM42688_INT_SOURCE1          0x66
#define ICM42688_INT_SOURCE3          0x68
#define ICM42688_INT_SOURCE4          0x69
#define ICM42688_FIFO_LOST_PKT0       0x6C
#define ICM42688_FIFO_LOST_PKT1       0x6D
#define ICM42688_SELF_TEST_CONFIG     0x70
#define ICM42688_WHO_AM_I             0x75
#define ICM42688_REG_BANK_SEL         0x76 /* Banks */
#define ICM42688_SENSOR_CONFIG0       0x03
#define ICM42688_GYRO_CONFIG_STATIC2  0x0B
#define ICM42688_GYRO_CONFIG_STATIC3  0x0C
#define ICM42688_GYRO_CONFIG_STATIC4  0x0D
#define ICM42688_GYRO_CONFIG_STATIC5  0x0E
#define ICM42688_GYRO_CONFIG_STATIC6  0x0F
#define ICM42688_GYRO_CONFIG_STATIC7  0x10
#define ICM42688_GYRO_CONFIG_STATIC8  0x11
#define ICM42688_GYRO_CONFIG_STATIC9  0x12
#define ICM42688_GYRO_CONFIG_STATIC10 0x13
#define ICM42688_XG_ST_DATA           0x5F
#define ICM42688_YG_ST_DATA           0x60
#define ICM42688_ZG_ST_DATA           0x61
#define ICM42688_TMSTVAL0             0x62
#define ICM42688_TMSTVAL1             0x63
#define ICM42688_TMSTVAL2             0x64
#define ICM42688_INTF_CONFIG4         0x7A
#define ICM42688_INTF_CONFIG5         0x7B
#define ICM42688_INTF_CONFIG6         0x7C

#ifdef __cplusplus
extern "C" {
#endif

/* 量程枚举 */
typedef enum
{
    ICM42688_AFS_16G, /* default */
    ICM42688_AFS_8G,
    ICM42688_AFS_4G,
    ICM42688_AFS_2G,
    NUM_ICM42688__AFS
} ICM42688_AccelRange;

typedef enum
{
    ICM42688_GFS_2000DPS, /* default */
    ICM42688_GFS_1000DPS,
    ICM42688_GFS_500DPS,
    ICM42688_GFS_250DPS,
    ICM42688_GFS_125DPS,
    ICM42688_GFS_62_5DPS,
    ICM42688_GFS_31_25DPS,
    ICM42688_GFS_15_625DPS,
    NUM_ICM42688_GFS
} ICM42688_GyroRange;

/* IMU设备结构体 */
typedef struct tagImuDevice_T
{
    /* 测量值 */
    int16_t accelX;
    int16_t accelY;
    int16_t accelZ;
    int16_t gyroX;
    int16_t gyroY;
    int16_t gyroZ;
    float temperature;

    /* 默认设备地址 */
    uint8_t deviceAddress;

    /* 修正系数 */
    float gyroInv;
    float accelInv;

    /* 数据操作函数 */
    uint8_t InitFlag;
} ImuDevice_T;

extern ImuDevice_T g_ImuDevice;

/* 函数声明 */
/**
 * @brief ICM42688初始化。
 * @return 函数执行结果。
 */
uint8_t ICM42688_Init(void);
/**
 * @brief ICM42688GetData。
 * @return 无返回值
 */
void ICM42688_GetData(void);
/**
 * @brief ICM42688SetRange。
 * @param accRange 输入参数。
 * @param gyroRange 输入参数。
 * @return 无返回值
 */
void ICM42688_SetRange(ICM42688_AccelRange accRange, ICM42688_GyroRange gyroRange);

#ifdef __cplusplus
}
#endif

#endif /* HARDWARE_BSP_ICM42688_H_ */
