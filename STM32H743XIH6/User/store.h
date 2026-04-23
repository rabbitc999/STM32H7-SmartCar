#ifndef __BSP_STORE_H
#define __BSP_STORE_H

#include "bsp_system.h"
#include "bsp_qspi_w25q64.h"
#include "car.h"
#include "imu.h"

#include <string.h>

#define PARAM_FILE_PATH    "0:/setting.bin"
#define PARAM_MAGIC_NUMBER 0x20260423
#define PARAM_MAX_PATH     256

#ifdef __cplusplus
extern "C" {
#endif

/* 存储结构体 */
typedef struct tagParamData_T
{
    /* 文件标识头 */
    uint32_t magicNumber;

    /* 输出偏移和输入死区 */
    float remote_inputDeadZone;
    float removed_remote_outputOffset;

    /* 电池与界面设置 */
    float gui_beepVoltage;
    int32_t gui_voltageCoff;
    uint8_t gui_voltageBeepFlag;
    uint8_t gui_beepEnableFlag;

    /* 底盘参数、车轮PID */
    float remote_wheelBase;
    float remote_locationMaxSpeedX;
    float remote_locationMaxSpeedT;
    float remote_wheelDiameter;
    PidParam_T remote_pidSpeedX;
    PidParam_T remote_pidSpeedY;
    PidParam_T remote_pidSpeedT;
    PidParam_T remote_pidMotor;
    ChassisType_T remote_chassisType;
    uint32_t remote_encoderPerRev;

    /* 电机-编码器映射 */
    RemoteMapper_T remote_motorMapper[REMOTE_MAX_INDEX];
    RemoteMapper_T remote_encoderMapper[REMOTE_MAX_INDEX];
    RemoteIndex_T remote_useServoIndex;

    /* 外环控制参数 */
    PidParam_T remote_pidYaw;                            /* 偏航方向外环PID参数 */
    uint8_t remote_enableOuterLoop;                      /* 外环控制使能标志 */
    float remote_motorIntSepThreshold[REMOTE_MAX_INDEX]; /* 积分分离阈值 */

    /* 串口信息广播 */
    uint8_t uart_comBoardCast;

    /* 串口模式 */
    uint8_t uart_hexStrictMode;
    uint8_t uart_cmdReceiveMode;
    uint16_t uart_boardCastDeltaTime[COM_COUNT];

    /* 外部设备选择 */
    uint8_t app_UseDevice;

    /* 串口硬件配置 */
    uint32_t cmd_baudRate[COM_COUNT]; /* 波特率选项索引 */
    uint32_t cmd_parity[COM_COUNT];   /* 奇偶校验 */
    uint32_t cmd_stopBits[COM_COUNT]; /* 停止位 */

    /* 激光雷达与避障模式 */
    float lidar_frontBackAngleCheckThreshold;
    float lidar_sideAngleCheckThreshold;
    float avoidance_frontAngleRange;
    float avoidance_obstacleDistanceThreshold;
    float avoidance_ultraSonicThreshold;
    float avoidance_ctrlSpeedTGain;
    
    /* 打滑检测系数 */
    float remote_slipK1;
    float remote_slipK2;
    float remote_slipTheta;

    /* 串口字符串数据接收模式 */
    uint8_t uart_comStringReceiveMode;
    
    /* 待机时间 */
    uint32_t pwr_standbyTime;
    
    /* Lua自启动配置 */
    int8_t lua_autoBootEnabled;      /* 自启动使能标志 */
    char lua_autoBootPath[128];      /* 自启动脚本路径 */
    
    /* 字符串参数 */
    char info_guiMainTitle[32];
    char info_guiMainWinProjectTitle[32];
    char info_guiMainWinProjectName[32];
    char info_guiMainWinExtraTitle[32];
    char info_guiMainWinExtraName[32];
    char info_guiMenuShowAnother[32];
    char info_guiMenuShowProject[32];
    char info_guiMenuShowVerision[32];
    char info_guiMenuShowOrganization1[32];
    char info_guiMenuShowOrganization2[32];
    char info_guiMenuShowExtraInfo[32];
    
    /* ESP8266参数 */
    const char esp8266_wifiSsid[32];
    const char esp8266_wifiPassword[32];
    const char esp8266_protocol[5];
    const char esp8266_serverIp[17];
    const char esp8266_serverPort[6];
    const char esp8266_serverLocalPort[6];
    const char esp8266_clientId[32];
    const char esp8266_mqttUser[32];
    const char esp8266_mqttPass[32];
    
    /* 蓝牙参数 */
    const char bluetooth_name[32];
    const char bluetooth_pin[32];
    const char bluetooth_role[9];
} ParamData_T;

void Param_Init(void);
void Param_Save(void);
void Param_Clear(void);

extern ParamData_T g_ParamData;
#ifdef __cplusplus
}
#endif

#endif
