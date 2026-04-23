#include "wireless_task.h"

extern uint8_t g_LidarDataReadyFlag, g_ConditionBeepFlag, g_ConditionCancelFlag;
extern volatile float g_FrontUltraSonicDistance, g_BackUltraSonicDistance;
uint8_t g_WirelessControlFlag = 0;
uint8_t g_WirelessSetMode = NRF24L01_SET_MODE_SPEED, g_AvoidanceAutoFlag = 0;

#define LIMIT_UNSIGN(x) ((x) > 1 ? 1 : ((x) < 0 ? 0 : (x)))
#define LIMIT_SIGNED(x) ((x) > 1 ? 1 : ((x) < -1 ? -1 : (x)))

/**
 * @brief 遥控器控制解算任务
 */
void NRF24L01_Task(void *pvParameters)
{
    /* 设置模式 */
    static uint8_t clickCount[KEY_NUMBER] = { 0 }, pressFlag[KEY_NUMBER] = { 0 }, useFlag = 0, toggleFlag = 0;

    while (1)
    {
        /* 如果没有使能NRF24L01，则删除该任务 (跟初始化时的状态相关) */
        if ((g_ParamData.app_UseDevice & 0x03) == 0x02) { useFlag = 1; }
        if (!useFlag) { vTaskDelete(NULL); }
        
        /* 无线模块 */
        if (NRF24L01_Receive() == 1)  // 判断是否收到无线模块数据包
        {
            /* 得到遥控器数据 */
            int8_t LH = NRF24L01_RxPacket[1];
            int8_t LV = NRF24L01_RxPacket[2];
            int8_t RH = NRF24L01_RxPacket[3];
            int8_t RV = NRF24L01_RxPacket[4];
            uint8_t KEY0 = NRF24L01_RxPacket[5];
            uint8_t KEY1 = NRF24L01_RxPacket[6];

            /* 根据不同的设置模式设置相应传感器 */
            switch (g_WirelessSetMode)
            {
            case NRF24L01_SET_MODE_SERVO:
            {
                /* RV调节舵机A */
                if (LV < 0)
                {
                    if (g_ServoAngle[SERVO_1] < 90) { Servo_SetAngle(SERVO_1, g_ServoAngle[SERVO_1] + 10 * (float)abs(LV) / 100); }
                    else { Servo_SetAngle(SERVO_1, 90); }
                }
                if (LV > 0)
                {
                    if (g_ServoAngle[SERVO_1] > 0) { Servo_SetAngle(SERVO_1, g_ServoAngle[SERVO_1] - 10 * (float)abs(LV) / 100); }
                    else { Servo_SetAngle(SERVO_1, 0); }
                }
                /* RH调节舵机B */
                if (RV > 0)
                {
                    if (g_ServoAngle[SERVO_2] < 180) { Servo_SetAngle(SERVO_2, g_ServoAngle[SERVO_2] + 20 * (float)abs(RV) / 100); }
                    else { Servo_SetAngle(SERVO_2, 180); }
                }
                if (RV < 0)
                {
                    if (g_ServoAngle[SERVO_2] > 0) { Servo_SetAngle(SERVO_2, g_ServoAngle[SERVO_2] - 20 * (float)abs(RV) / 100); }
                    else { Servo_SetAngle(SERVO_2, 0); }
                }
                break;
            }
            case NRF24L01_SET_MODE_LIGHT:
            {
                /* RV调节前照灯 */
                if (RV < 0 && g_LightBrightness <= 100)
                {
                    Light_SetBrightness(g_LightBrightness - 5 * (float)abs(RV) / 100);
                }
                if (RV > 0 && g_LightBrightness >= 0)
                {
                    Light_SetBrightness(g_LightBrightness + 5 * (float)abs(RV) / 100);
                }
                break;
            }
            case NRF24L01_SET_MODE_SPEED:
            {
                if (g_Car.state != CAR_STATE_STOP)
                {
                    /* 设定目标速度 */
                    float SpeedX = LV / 100.0f * g_Car.remote.remoteMaxSpeedX;
                    float SpeedT = -RH / 100.0f * g_Car.remote.remoteMaxSpeedT;
                    Car_SetSpeed(SpeedX, SpeedT);
                }
                else
                {
                    /* 遥杆虚拟按键 */
                    if (LV > 80)
                    {
                        clickCount[KEY_UP]++;
                        pressFlag[KEY_UP] = 1;
                        toggleFlag = 1;
                    }
                    else
                    {
                        pressFlag[KEY_UP] = 0;
                    }
                    if (LV < -80)
                    {
                        clickCount[KEY_DOWN]++;
                        pressFlag[KEY_DOWN] = 1;
                        toggleFlag = 1;
                    }
                    else
                    {
                        pressFlag[KEY_DOWN] = 0;
                    }
                    if (RH > 80)
                    {
                        clickCount[KEY_ENTER]++;
                        pressFlag[KEY_ENTER] = 1;
                        toggleFlag = 1;
                    }
                    else
                    {
                        pressFlag[KEY_ENTER] = 0;
                    }
                    if (RH < -80)
                    {
                        clickCount[KEY_MODE]++;
                        pressFlag[KEY_MODE] = 1;
                        toggleFlag = 1;
                    }
                    else
                    {
                        pressFlag[KEY_MODE] = 0;
                    }
                    
                }
                break;
            }
            default:
                break;
            }

            /* 左边的按键分布
                    K1
                K3      K4
                    K2
            */
            if (!toggleFlag)
            {
                if (KEY0 & 0x01)  // 遥控器K1键按下
                {
                    clickCount[KEY_UP]++;
                    pressFlag[KEY_UP] = 1;
                }
                else
                {
                    pressFlag[KEY_UP] = 0;
                }
                if (KEY0 & 0x02)  // 遥控器K2键按下
                {
                    clickCount[KEY_DOWN]++;
                    pressFlag[KEY_DOWN] = 1;
                }
                else
                {
                    pressFlag[KEY_DOWN] = 0;
                }
                if (KEY0 & 0x04)  // 遥控器K3键按下
                {
                    clickCount[KEY_MODE]++;
                    pressFlag[KEY_MODE] = 1;
                }
                else
                {
                    pressFlag[KEY_MODE] = 0;
                }
                if (KEY0 & 0x08)  // 遥控器K4键按下
                {
                    clickCount[KEY_ENTER]++;
                    pressFlag[KEY_ENTER] = 1;
                }
                else
                {
                    pressFlag[KEY_ENTER] = 0;
                }
            }

            /* 按键状态检测 (除了双击检测，因为这个事件使用的极少) */
            for (uint8_t i = 0; i < KEY_NUMBER; i++)
            {
                if (clickCount[i] == 0) { continue; }

                if (clickCount[i] < 4 && pressFlag[i] == 0)
                {
                    Key_SetEvent(i, KEY_EVENT_CLICK);
                    clickCount[i] = 0;
                }
                if (clickCount[i] >= 4 && pressFlag[i] == 0)
                {
                    Key_SetEvent(i, KEY_EVENT_LONG_PRESS);
                    clickCount[i] = 0;
                }
                if (clickCount[i] >= 4 && pressFlag[i] == 1)
                {
                    Key_SetEvent(i, KEY_EVENT_REPEAT);
                    clickCount[i] = 4;
                }
            }
            
            toggleFlag = 0;

            /* 右边的按键分布
                    K5
                K7      K8
                    K6
            */
            if (KEY0 & 0x10)  // 遥控器K5键按下
            {
                Car_SetState(CAR_STATE_STOP);
            }
            if (KEY0 & 0x20)  // 遥控器K6键按下
            {
                g_ConditionBeepFlag = 0;
                g_ConditionCancelFlag ^= 1;
                g_AvoidanceAutoFlag ^= 1;

                /* 设置永真条件用于条件域触发 */
                if (g_AvoidanceAutoFlag == 1 && g_Car.state == CAR_STATE_AVOIDANCE) { Condition_Configure(0, "1=1", "min_x:=0.15", CONDITION_DOMAIN_INFINITE); }
                else
                {
                    Condition_Disable(0);
                    g_AvoidanceAutoFlag = 0;
                }
            }
            if (KEY0 & 0x40)  // 遥控器K7键按下
            {
                Car_SetState(CAR_STATE_AVOIDANCE);
            }
            if (KEY0 & 0x80)  // 遥控器K8键按下
            {
                Car_SetState(CAR_STATE_REMOTE);
            }
            if (KEY1 & 0x02)  // 遥控器K10键按下
            {
                g_WirelessSetMode = (g_WirelessSetMode + 1) % NRF24L01_SET_MODE_COUNT;
            }

            /* 设置标志为50，也就是50次未连接后，小车认为没有连接上无线遥控器 */
            g_WirelessControlFlag = 50;
            PWR_RecordTime();
        }
        else
        {
            if (g_WirelessControlFlag > 0)
            {
                g_WirelessControlFlag -= 1;
            }
            else
            {
                pressFlag[KEY_ENTER] = 0;
                pressFlag[KEY_MODE] = 0;
                pressFlag[KEY_UP] = 0;
                pressFlag[KEY_DOWN] = 0;
            }
        }

        /* 写入相关的状态信息 */
        if (g_WirelessControlFlag > 0)
        {
            uint8_t sendFlag = (g_WirelessSetMode & 0x03) | ((g_Car.state & 0x03) << 2) | ((g_ConditionBeepFlag & 0x01) << 4) | ((g_ConditionCancelFlag & 0x01) << 5);

            /* 灯光 / 标志位 */
            NRF24L01_TxPacket[0] = g_LightBrightness;  // 0
            NRF24L01_TxPacket[1] = sendFlag;           // 1
            NRF24L01_TxPacket[2] = 0;                  // 2

            /* 以下数据小端方式传输 */
            NRF24L01_TxPacket[3] = LIMIT_UNSIGN(g_GUI_User.batteryVoltage / 24) * 255.0f;                   // 3
            *(int16_t *)&NRF24L01_TxPacket[4] = LIMIT_UNSIGN(g_ServoAngle[SERVO_1] / 180.0f) * 32767;       // 4 5
            *(int16_t *)&NRF24L01_TxPacket[6] = LIMIT_UNSIGN(g_ServoAngle[SERVO_2] / 180.0f) * 32767;       // 6 7
            *(int16_t *)&NRF24L01_TxPacket[8] = LIMIT_SIGNED(g_IMU.Yaw / 180.0f) * 32767;                   // 8 9
            *(int16_t *)&NRF24L01_TxPacket[10] = LIMIT_SIGNED(g_IMU.Pitch / 90.0f) * 32767;                 // 10 11
            *(int16_t *)&NRF24L01_TxPacket[12] = LIMIT_SIGNED(g_IMU.Roll / 180.0f) * 32767;                 // 12 13
            *(int16_t *)&NRF24L01_TxPacket[14] = LIMIT_SIGNED(g_Car.remote.actualSpeedT / 300.0f) * 32767;  // 14 15
            *(int16_t *)&NRF24L01_TxPacket[16] = LIMIT_SIGNED(g_Car.remote.actualSpeedX / 2.0f) * 32767;    // 16 17

            *(float *)&NRF24L01_TxPacket[18] = g_IMU.LocationX;       // 18 19 20 21
            *(float *)&NRF24L01_TxPacket[22] = g_IMU.LocationY;       // 22 23 24 25
            *(int32_t *)&NRF24L01_TxPacket[26] = RTC_GetTimestamp();  // 26 27 28 29

            NRF24L01_TxPacket[30] = LIMIT_UNSIGN(g_FrontUltraSonicDistance / 300) * 255.0f;  // 30
            NRF24L01_TxPacket[31] = LIMIT_UNSIGN(g_BackUltraSonicDistance / 300) * 255.0f;   // 31

            /* 发送状态信息给遥控器，以便在遥控器上观察小车状态 */
            NRF24L01_Send();
        }
        
        vTaskDelay(100);
    }
}