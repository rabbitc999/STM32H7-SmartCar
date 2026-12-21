#ifndef ARM_CONTROL_H
#define ARM_CONTROL_H
#include "arm_kinematics.h"
#ifdef __cplusplus
extern "C" {
#endif
/**
 * @brief  单个舵机的中值与方向校准参数
 */
typedef struct {
    float zero_deg, direction, min_deg, max_deg;
    float pulse_min_us, pulse_max_us;
} ArmServoCalibration;
/* Call after board initialization. Does not move joints or change PCA frequency.
 * calibration[0..6]: joints; calibration[7]: camera pitch. */
/**
 * @brief  控制Enable
 * @param  calibration calibration 输入参数
 * @return 机械臂操作状态，0 表示成功
 */
ArmStatus ArmControl_Enable(const ArmServoCalibration calibration[8]);
/**
 * @brief  控制Disable
 * @return 无返回值
 */
void ArmControl_Disable(void);
/**
 * @brief  控制IsEnabled
 * @return 返回状态码，0 表示成功
 */
int ArmControl_IsEnabled(void);
/**
 * @brief  控制WriteJoints
 * @param  q 关节角数组
 * @return 机械臂操作状态，0 表示成功
 */
ArmStatus ArmControl_WriteJoints(const float q[7]);
/**
 * @brief  控制Set相机Pitch
 * @param  radians 弧度值
 * @return 机械臂操作状态，0 表示成功
 */
ArmStatus ArmControl_SetCameraPitch(float radians);
#ifdef __cplusplus
}
#endif
#endif
