# 底盘 EKF 状态估计

## 当前接入范围

`User/chassis_ekf.c` 为无 HAL 依赖的 C11 六状态扩展卡尔曼滤波器；`User/chassis_ekf_runtime.c` 负责现有传感器接口适配。两个文件已加入 CMake 和 Keil 工程。

状态顺序：`[x, y, yaw, v, w, gyro_bias]`。

| 状态 | 单位 | 定义 |
| --- | --- | --- |
| x、y | m | 重置时建立的局部坐标系中的位置 |
| yaw | rad | 逆时针为正，归一化到 ±π |
| v | m/s | 车体前向速度 |
| w | rad/s | 车体转向角速度 |
| gyro_bias | rad/s | IMU Z 轴角速度零偏 |

自动接入支持两轮和四轮差速底盘。轮径、轮距、每转编码器计数、编码器映射与符号沿用现有 `g_Car.remote` / `g_ParamData` 配置。麦克纳姆、全向轮和阿克曼暂不自动接入；当前项目这些模型的横向运动或转向测量不完整。

## 预测与观测

预测为恒定前进速度、恒定角速度模型，使用步长中点航向积分位置；雅可比传播状态协方差。过程噪声采用线加速度、角加速度和陀螺零偏随机游走。

编码器提供 `v`、`w` 观测，陀螺仪提供 `w + gyro_bias` 观测。没有把同一陀螺仪样本同时当作预测输入和独立观测，也没有默认融合 IMU 内部计算的 Yaw，避免把其内部使用过的陀螺数据视为独立绝对航向。

协方差更新使用 Joseph 形式；观测按创新标准差门限拒绝离群值。编码器两分量采用对角测量协方差，整组更新失败时不修改滤波器。左右轮误差不等、轮滑等场景会产生速度/角速度相关性，当前对角近似需要结合实测调整，不能视为打滑检测。

## 实际调用链

- `IMU_GetData()` 仅在收到新陀螺仪数据时调用 `ChassisEKF_RuntimeGyro()`，将度/秒转为弧度/秒。
- `CarControl_Update()` 在得到新轮速后调用 `ChassisEKF_RuntimeEncoder()`，仅提交样本到固定容量队列。底盘控制运行在 TIM7 中断中，不在其中执行矩阵运算。
- `IMU_Task()` 读取 IMU 后调用 `ChassisEKF_RuntimePoll()`，从队列取出轮速并在任务上下文执行预测与观测更新。
- `Car_Stop()` 继续读取实际编码器计数并更新 EKF，包括停车后的滑行或被推动；不会把停车指令当作零速度测量。编码器读操作会清零硬件计数，EKF 复用控制链路读取结果，不增加第二次读取。
- `IMU_ResetOrientation()` 同步调用 `ChassisEKF_RuntimeReset()`，将局部位姿和速度清零、恢复默认协方差与配置。现有模式切换也会调用此重置，故当前输出是每次重置后的局部里程计，不能直接当作跨模式连续地图坐标。

融合结果独立存放，不覆盖 `g_IMU.LocationX/LocationY/OdomAngleZ`，也不改变现有 PID 使用的位姿来源。后续切换导航和控制时需显式完成单位和坐标转换。

```c
#include "chassis_ekf.h"

if (g_ChassisEKF_Ready) {
    float x_m = g_ChassisEKF.state[EKF_X];
    float yaw_rad = g_ChassisEKF.state[EKF_YAW];
    float yaw_variance = g_ChassisEKF.covariance[EKF_YAW][EKF_YAW];
    /* 在同一协作任务上下文中使用，且检查 TimestampUs 的年龄 */
}
```

`g_ChassisEKF_Ready` 表示最近一组编码器驱动的滤波步骤成功；缺少陀螺数据时仍可运行编码器里程计，不代表 IMU 一定在线。`g_ChassisEKF_Status` 为最近运行步骤的状态，`g_ChassisEKF_TimestampUs` 为最近预测/观测时刻。任务停止调用时 Ready 不会自行变化，消费者必须另行检查时间戳是否过期。

陀螺仪仅缓存最新样本、每个缓存样本最多融合一次；接收时间超过 100 ms 的缓存丢弃。时间戳是 MCU 处理数据的接收时间，尚无传感器采样时间同步，因此长串口积压会造成时间对齐误差。`RuntimeEncoder()` 可从底盘中断提交样本，队列读写使用短临界区保护。Reset、Gyro、Poll 和核心滤波更新必须在协作任务上下文中串行执行；其他中断不得直接读取或修改滤波器。队列容量为 8，单次 Poll 最多处理 8 组，溢出时锁存无效状态，需要重置。

预测间隔超过配置 `max_dt`（默认 0.2 s）、时间倒退/重复、非法输入、队列溢出或切换到不支持的底盘时，会锁存无效状态。需要调用 `ChassisEKF_RuntimeReset()`（或现有 IMU 重置接口）重新建立局部原点，避免把数据缺口期间未知运动当成已测量运动。观测离群只拒绝本次更新，不锁存故障。

## 调参

`ChassisEKF_DefaultConfig()` 给出起始值，必须通过实际数据校准：

| 参数 | 默认值 | 单位/含义 |
| --- | --- | --- |
| acceleration_noise | 1 | (m/s²)²·s，连续白噪声谱密度 |
| angular_acceleration_noise | 1 | (rad/s²)²·s |
| bias_walk_noise | 0.000001 | (rad/s)²/s |
| encoder_speed_variance | 0.0025 | (m/s)² |
| encoder_rate_variance | 0.01 | (rad/s)² |
| gyro_variance | 0.0004 | (rad/s)² |
| gate_sigma | 5 | 每个标量观测的创新标准差门限 |
| max_dt | 0.2 | s |

运行层 Reset 后可以在同一任务上下文修改 `g_ChassisEKF.config`；再次 Reset 会恢复默认值。必须先检查编码器转向速度和 IMU GyroZ 的正方向一致，以及 IMU Z 轴与底盘竖直轴一致。当前运行适配按 GyroZ 正向直接使用，倒装或不同安装方向应在输入转换处处理。

## 外部定位接口

`ChassisEKF_UpdatePosition()` 支持 x/y 对角方差，`ChassisEKF_UpdateHeading()` 支持独立航向及方差。另有 `ChassisEKF_UpdatePose()` 支持完整 3×3 相关位姿观测与联合 NIS 门限。雷达扫描匹配的后续接入见 `LIDAR_LOCALIZATION.md`。

外部观测必须先变换到同一个局部坐标系，位置单位为米、航向为弧度，并与滤波器当前时刻对齐。当前不支持延迟观测回溯；使用位置/航向分开接口时不支持相关项，完整相关位姿应调用 `ChassisEKF_UpdatePose()`；不要把强相关的测量拆成多份独立观测重复融合。仅靠编码器和陀螺仪无法消除长期位置和航向漂移。

## 离线验证

```powershell
python Tests/h7tool/test_chassis_ekf.py
```

主机 GCC 严格告警编译，测试直线积分、静止陀螺零偏收敛、10000 步带扰动的转弯及外部定位观测、协方差对称和 Cholesky 正定检查、跨 ±π 航向更新、离群/非法数据的事务性拒绝，以及运行适配中的单位转换、样本单次融合、陈旧样本丢弃、延迟执行、队列溢出和中断锁存恢复。

另对修改后的 `car.c` 和 `imu.c` 进行了带项目头文件的 GCC 语法检查。未完成整个固件的 ARM 链接、板上耗时测试或传感器实测调参。
