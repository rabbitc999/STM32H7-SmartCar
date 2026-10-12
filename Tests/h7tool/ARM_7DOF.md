# 七自由度机械臂与摄像头 Pitch

依据《小车主控开发板硬件手册》V4.1 第 6 页原理图，8 个物理接口分配如下：

| 功能 | 插座 | 输出 |
| --- | --- | --- |
| 关节 1 | H27 / SER1 | PCA9685 LED0 |
| 关节 2 | H30 / SER2 | PCA9685 LED1 |
| 关节 3 | H32 / SER3 | PCA9685 LED2 |
| 关节 4 | H34 / SER4 | PCA9685 LED3 |
| 关节 5 | H28 / SER5 | PCA9685 LED4 |
| 关节 6 | H31 / SER6 | PCA9685 LED5 |
| 关节 7 | H33 | PB14 / TIM1_CH2N / SERVO_1 |
| 摄像头 Pitch | H35 | PB15 / TIM1_CH3N / SERVO_2 |

这里 7 个自由度均指旋转关节，摄像头不参与机械臂运动学。夹爪若另需舵机，需要额外输出；若你所说的 7 自由度包含夹爪，应按真实机构重新建立模型。

## 模型与单位

`User/arm_kinematics.h` 是无 HAL 依赖的 C11 模块。使用标准 DH：
`Rz(q + offset) Tz(d) Tx(a) Rx(alpha)`。
长度为毫米，关节角、DH 扭角、相机角均为弧度。末端位姿的 `p` 为基坐标位置，`r` 的列是工具坐标轴在基坐标系中的方向。目标旋转矩阵必须正交且行列式为 +1。模型末端为第七节 DH 坐标系；有工具偏置时应先转换目标。

必须填写真实的 7 组 DH 参数、关节上下限及舵机零位、方向和脉宽。没有默认机械臂尺寸，也不会开机自动移动。

建议求解初始设置：`damping=1`、`orientation_scale=100`（毫米/弧度）、`position_tolerance=0.5` 毫米、`rotation_tolerance=0.01` 弧度、`max_step=0.1` 弧度、`iterations=200`。应按臂长和控制周期调参。`max_step` 仅限制数值迭代步幅，不是实际舵机速度限制。

## 调用顺序

1. 在板级初始化后配置 `ArmModel model` 和 `ArmServoCalibration calibration[8]`。
2. 调用 `ArmControl_Enable(calibration)` 接管舵机。此函数不输出动作；启用后原无线遥控和串口舵机命令不再写这两路 STM32 PWM。
3. 以最近的关节命令为 `seed`，调用 `Arm_Inverse(&model, &target, seed, solution)`。
4. 仅返回 `ARM_OK` 后调用 `ArmControl_WriteJoints(solution)`。整组命令全部通过校准限位检查后才开始输出，机械臂函数不会写摄像头通道。
5. 单独调用 `ArmControl_SetCameraPitch(pitch)` 控制摄像头。
6. `ArmControl_Disable()` 释放控制权，保留当前 PWM；它不是急停或断电接口。

逆解使用 6×7 几何雅可比、SO(3) 对数姿态误差和阻尼最小二乘，使用 seed 选择冗余解分支；不保证全局最优或任意可达目标都能收敛。失败返回 `ARM_NO_CONVERGENCE`，结果数组保持原值。没有碰撞检测、轨迹插补、关节反馈或速度规划，上层应根据控制周期生成平滑轨迹。所有调用应在同一控制上下文中串行执行。

舵机校准：`degrees = zero_deg + direction * radians * 180/pi`；`direction` 为 ±1；`min_deg/max_deg` 位于 0～180。扩展输出脉宽由 `pulse_min_us/pulse_max_us` 对应 0/180 度。STM32 两路沿用驱动的 500～2500 微秒，其他范围会被拒绝。

PCA9685 脉宽转换读取实际 PRE_SCALE，并按标称 25 MHz 计算；不修改现有全芯片频率，避免影响 LED 通道。现有初始化为 200 Hz，必须确认关节舵机支持该频率。更改 PCA9685 频率后需重新 Enable；如需 50 Hz，应统一评估共用此芯片的灯光控制。底层 I2C API 不返回错误，当前成功状态表示校验和命令下发成功，不表示硬件应答或关节到位。多路 PWM 逐一更新，整组参数校验不意味着电气同时更新。

## 验证

运行 `python Tests/h7tool/test_arm_kinematics.py`：主机 GCC 严格告警编译，100 组正逆解往返、180 度姿态误差、不可达/非有限输入、失败不修改结果，以及模拟输出的 7+1 分配和越界整组拒绝。测试不连接硬件，不移动舵机。

CMake 和 Keil 工程均已加入两个源文件。启用功能需要上层提供实际模型及调用；本次未接入自动运行任务，避免使用假定尺寸驱动真实机械臂。
