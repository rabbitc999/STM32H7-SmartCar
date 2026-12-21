#ifndef ARM_KINEMATICS_H
#define ARM_KINEMATICS_H
#ifdef __cplusplus
extern "C" {
#endif
#define ARM_DOF 7
/* Standard DH: Rz(q+offset) Tz(d) Tx(a) Rx(alpha).
 * Lengths: mm; all angles: radians. Rotation columns are tool axes in base. */
/**
 * @brief  机械臂各关节角度数组封装
 */
typedef struct { float a, d, alpha, offset, min, max; } ArmJoint;
/**
 * @brief  机械臂连杆长度与关节限位模型参数
 */
typedef struct {
    ArmJoint joint[ARM_DOF];
    float damping, orientation_scale, position_tolerance, rotation_tolerance;
    float max_step;
    unsigned iterations;
} ArmModel;
/**
 * @brief  机械臂末端位姿，含位置与姿态角
 */
typedef struct { float p[3], r[3][3]; } ArmPose;
/**
 * @brief  机械臂控制器状态码枚举
 */
typedef enum { ARM_OK, ARM_INVALID, ARM_NO_CONVERGENCE } ArmStatus;
/**
 * @brief  正解机械臂
 * @param  model 模型指针
 * @param  q 关节角数组
 * @param  pose 位姿指针
 * @return 机械臂操作状态，0 表示成功
 */
ArmStatus Arm_Forward(const ArmModel *model, const float q[ARM_DOF], ArmPose *pose);
/* Seed and result may alias. Result is written only on success. No hardware writes. */
/**
 * @brief  逆解机械臂
 * @param  model 模型指针
 * @param  target 目标位姿指针
 * @param  seed 迭代初值数组
 * @param  result 结果指针
 * @return 机械臂操作状态，0 表示成功
 */
ArmStatus Arm_Inverse(const ArmModel *model, const ArmPose *target,
                      const float seed[ARM_DOF], float result[ARM_DOF]);
#ifdef __cplusplus
}
#endif
#endif
