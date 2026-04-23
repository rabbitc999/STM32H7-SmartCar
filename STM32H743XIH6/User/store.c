#include "store.h"

#include "bsp_memory.h"
#include "file.h"

ParamData_T g_ParamData = { 0 };

/**
 * @brief 初始化存储模块
 */
void Param_Init(void)
{
    uint32_t fileSize;
    uint32_t bytesRead;

    /* 先获取文件大小 */
    fileSize = FatFS_GetFileSize(PARAM_FILE_PATH);

    /* 文件不存在，直接创建新文件 */
    if (fileSize == 0)
    {
        Param_Clear();
        return;
    }

    /* 读取文件内容 */
    bytesRead = FatFS_ReadFile(PARAM_FILE_PATH, (uint8_t *)&g_ParamData, sizeof(ParamData_T));

    /* 分析文件大小与结构体大小的关系 */
    if (fileSize == sizeof(ParamData_T) && g_ParamData.magicNumber == PARAM_MAGIC_NUMBER)
    {
        return; /* 数据有效，直接返回 */
    }
    else if (fileSize <= sizeof(ParamData_T))
    {
        /* 文件大小小于结构体大小（参数升级，结构体变大） */
        DEBUG_PRINTF("警告：检测到参数结构体升级 (文件大小: %u, 期望大小: %u)\r\n", fileSize, (uint32_t)sizeof(ParamData_T));
        DEBUG_PRINTF("保留原有参数，新参数将使用默认值\r\n");

        /* 补充未读取部分为0 */
        if (bytesRead < sizeof(ParamData_T))
        {
            Memory_Set((uint8_t *)&g_ParamData + bytesRead, 0, sizeof(ParamData_T) - bytesRead);
        }
        return; /* 保留原有数据 */
    }
    else
    {
        /* 文件大小大于结构体大小（结构体变小） */
        if (g_ParamData.magicNumber == PARAM_MAGIC_NUMBER)
        {
            /* 魔数匹配，保留设置（临时调试） */
            DEBUG_PRINTF("警告：检测到参数结构体降级 (文件大小: %u, 期望大小: %u)\r\n", fileSize, (uint32_t)sizeof(ParamData_T));
            DEBUG_PRINTF("魔数匹配，保留原有设置\r\n");
            return;
        }
        else
        {
            /* 魔数不匹配，清理原有参数 */
            DEBUG_PRINTF("警告：检测到参数结构体降级 (文件大小: %u, 期望大小: %u)\r\n", fileSize, (uint32_t)sizeof(ParamData_T));
            DEBUG_PRINTF("清理原有参数，使用新结构体默认值\r\n");
            Param_Clear(); /* 清理并创建新文件 */
        }
    }
}

/**
 * @brief 保存数据到 SPI Flash
 */
void Param_Save(void)
{
    /* 设置标志位 */
    g_ParamData.magicNumber = PARAM_MAGIC_NUMBER;
    
    /* 设置默认数据 */
    g_ParamData.remote_inputDeadZone = 1.0;
    g_ParamData.removed_remote_outputOffset = 0.0;
    g_ParamData.gui_beepVoltage = 10.8;
    g_ParamData.gui_voltageCoff = 392;
    g_ParamData.gui_voltageBeepFlag = 1;
    g_ParamData.gui_beepEnableFlag = 1;
    g_ParamData.remote_wheelBase = 16.0;
    g_ParamData.remote_locationMaxSpeedX = 0.3;
    g_ParamData.remote_locationMaxSpeedT = 60.0;
    g_ParamData.remote_wheelDiameter = 6.5;
    g_ParamData.remote_pidSpeedX.Kp = 2.5;
    g_ParamData.remote_pidSpeedX.Ki = 15.0;
    g_ParamData.remote_pidSpeedX.Kd = 2.5;
    g_ParamData.remote_pidSpeedX.OutputLimit = 1000.0;
    g_ParamData.remote_pidSpeedX.IntegralLimit = 3500.0;
    g_ParamData.remote_pidSpeedY.Kp = 25.0;
    g_ParamData.remote_pidSpeedY.Ki = 45.0;
    g_ParamData.remote_pidSpeedY.Kd = 0.0;
    g_ParamData.remote_pidSpeedY.OutputLimit = 985.0;
    g_ParamData.remote_pidSpeedY.IntegralLimit = 2000.0;
    g_ParamData.remote_pidSpeedT.Kp = 410.0;
    g_ParamData.remote_pidSpeedT.Ki = 750.0;
    g_ParamData.remote_pidSpeedT.Kd = 1.5;
    g_ParamData.remote_pidSpeedT.OutputLimit = 2000.0;
    g_ParamData.remote_pidSpeedT.IntegralLimit = 2000.0;
    g_ParamData.remote_pidMotor.Kp = 10.0;
    g_ParamData.remote_pidMotor.Ki = 85.0;
    g_ParamData.remote_pidMotor.Kd = 1.0;
    g_ParamData.remote_pidMotor.OutputLimit = 980.0;
    g_ParamData.remote_pidMotor.IntegralLimit = 2000.0;
    g_ParamData.remote_chassisType = 1;
    g_ParamData.remote_encoderPerRev = 1250;
    g_ParamData.remote_motorMapper[0] = 4;
    g_ParamData.remote_motorMapper[1] = 2;
    g_ParamData.remote_motorMapper[2] = 7;
    g_ParamData.remote_motorMapper[3] = 5;
    g_ParamData.remote_encoderMapper[0] = 2;
    g_ParamData.remote_encoderMapper[1] = 7;
    g_ParamData.remote_encoderMapper[2] = 6;
    g_ParamData.remote_encoderMapper[3] = 3;
    g_ParamData.remote_useServoIndex = 0;
    g_ParamData.remote_pidYaw.Kp = 12.5;
    g_ParamData.remote_pidYaw.Ki = 0.15;
    g_ParamData.remote_pidYaw.Kd = 0.25;
    g_ParamData.remote_pidYaw.OutputLimit = 360.0;
    g_ParamData.remote_pidYaw.IntegralLimit = 360.0;
    g_ParamData.remote_enableOuterLoop = 200;
    g_ParamData.uart_comBoardCast = 0;
    g_ParamData.uart_hexStrictMode = 0;
    g_ParamData.uart_cmdReceiveMode = 0xFF;
    g_ParamData.remote_slipK1 = 0.0;
    g_ParamData.remote_slipK2 = 0.0;
    g_ParamData.remote_slipTheta = 0.0;
    g_ParamData.cmd_baudRate[COM2] = 115200;
    g_ParamData.cmd_baudRate[COM3] = 115200;
    g_ParamData.cmd_baudRate[COM5] = 115200;
    g_ParamData.cmd_baudRate[COM6] = 115200;
    g_ParamData.cmd_baudRate[COM7] = 115200;
    g_ParamData.cmd_parity[COM2] = USART_PARITY_NONE;
    g_ParamData.cmd_parity[COM3] = USART_PARITY_NONE;
    g_ParamData.cmd_parity[COM5] = USART_PARITY_NONE;
    g_ParamData.cmd_parity[COM6] = USART_PARITY_NONE;
    g_ParamData.cmd_parity[COM7] = USART_PARITY_NONE;
    g_ParamData.cmd_stopBits[COM2] = USART_STOPBITS_1;
    g_ParamData.cmd_stopBits[COM3] = USART_STOPBITS_1;
    g_ParamData.cmd_stopBits[COM5] = USART_STOPBITS_1;
    g_ParamData.cmd_stopBits[COM6] = USART_STOPBITS_1;
    g_ParamData.cmd_stopBits[COM7] = USART_STOPBITS_1;
    g_ParamData.uart_boardCastDeltaTime[COM2] = 10;
    g_ParamData.uart_boardCastDeltaTime[COM3] = 10;
    g_ParamData.uart_boardCastDeltaTime[COM5] = 10;
    g_ParamData.uart_boardCastDeltaTime[COM6] = 10;
    g_ParamData.uart_boardCastDeltaTime[COM7] = 10;
    g_ParamData.pwr_standbyTime = 30;
    g_ParamData.lua_autoBootEnabled = 0;
    g_ParamData.lidar_frontBackAngleCheckThreshold = 30;
    g_ParamData.lidar_sideAngleCheckThreshold = 25;
    g_ParamData.avoidance_frontAngleRange = 60;
    g_ParamData.avoidance_ultraSonicThreshold = 25;
    g_ParamData.avoidance_ctrlSpeedTGain = 1.0;
    
    
    String_Copy(g_ParamData.info_guiMainTitle, "智能小车开发板", 32);
    String_Copy(g_ParamData.info_guiMainWinProjectTitle, "项目:", 32);
    String_Copy(g_ParamData.info_guiMainWinProjectName, "基于STM32&K230的智能小车", 32);
    String_Copy(g_ParamData.info_guiMainWinExtraTitle, "视觉:", 32);
    String_Copy(g_ParamData.info_guiMainWinExtraName, "嘉立创K230开发板", 32);
    String_Copy(g_ParamData.info_guiMenuShowAnother, "作者:陈承岩", 32);
    String_Copy(g_ParamData.info_guiMenuShowProject, "项目:基于STM32&K230的智能小车", 32);
    String_Copy(g_ParamData.info_guiMenuShowVerision, "版本:V4.1.0", 32);
    String_Copy(g_ParamData.info_guiMenuShowOrganization1, "学校:安徽新华学院", 32);
    String_Copy(g_ParamData.info_guiMenuShowOrganization2, "学院:大数据与人工智能学院", 32);
    String_Copy(g_ParamData.info_guiMenuShowExtraInfo, "使用于2026年毕业设计", 32);
    

    /* 写入数据 */
    if (FatFS_WriteFile(PARAM_FILE_PATH, (uint8_t *)&g_ParamData, sizeof(ParamData_T)) != sizeof(ParamData_T))
    {
        /* 处理错误，例如输出日志 */
        DEBUG_PRINTF("存储保存失败\r\n");
    }
}

/**
 * @brief 清空存储数据
 */
void Param_Clear(void)
{
    /* 清空内存中的数据 */
    Memory_Set(&g_ParamData, 0, sizeof(ParamData_T));

    /* 保存清空后的数据 */
    Param_Save();
}
