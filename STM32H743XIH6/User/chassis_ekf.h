#ifndef CHASSIS_EKF_H
#define CHASSIS_EKF_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* SI units. Body x forward, world yaw counterclockwise. */
enum { EKF_X, EKF_Y, EKF_YAW, EKF_V, EKF_W, EKF_BIAS, EKF_N };
/**
 * @brief  EKF 运行状态枚举
 */
typedef enum { EKF_OK, EKF_INVALID, EKF_REJECTED } EkfStatus;
/**
 * @brief  底盘 EKF 噪声参数与门限配置
 */
typedef struct {
    float acceleration_noise, angular_acceleration_noise, bias_walk_noise;
    float encoder_speed_variance, encoder_rate_variance, gyro_variance;
    float gate_sigma, max_dt;
} ChassisEkfConfig;
/**
 * @brief  底盘 EKF 状态，含位姿、速度、角速度、陀螺零偏与协方差
 */
typedef struct {
    float state[EKF_N], covariance[EKF_N][EKF_N];
    ChassisEkfConfig config;
} ChassisEkf;
/**
 * @brief  将底盘扩展卡尔曼滤波恢复为默认配置
 * @param  config 配置指针
 * @return 无返回值
 */
void ChassisEKF_DefaultConfig(ChassisEkfConfig *config);
/**
 * @brief  初始化底盘扩展卡尔曼滤波
 * @param  filter 滤波器指针
 * @param  config 配置指针
 * @param  x X 坐标或输入值
 * @param  y Y 坐标或输入值
 * @param  yaw 航向角（度）
 * @return EKF 操作状态，0 表示成功
 */
EkfStatus ChassisEKF_Init(ChassisEkf *filter, const ChassisEkfConfig *config,
                          float x, float y, float yaw);
/**
 * @brief  预测底盘扩展卡尔曼滤波
 * @param  filter 滤波器指针
 * @param  dt 时间步长（秒）
 * @return EKF 操作状态，0 表示成功
 */
EkfStatus ChassisEKF_Predict(ChassisEkf *filter, float dt);
/* Independent wheel speed and wheel yaw-rate observations, diagonal R.
 * Pair update is transactional: either both observations pass or neither changes state. */
/**
 * @brief  更新编码器
 * @param  filter 滤波器指针
 * @param  speed 线速度
 * @param  rate 角速度
 * @return EKF 操作状态，0 表示成功
 */
EkfStatus ChassisEKF_UpdateEncoder(ChassisEkf *filter, float speed, float rate);
/**
 * @brief  更新陀螺仪
 * @param  filter 滤波器指针
 * @param  rate 角速度
 * @return EKF 操作状态，0 表示成功
 */
EkfStatus ChassisEKF_UpdateGyro(ChassisEkf *filter, float rate);
/**
 * @brief  更新位置
 * @param  filter 滤波器指针
 * @param  x X 坐标或输入值
 * @param  y Y 坐标或输入值
 * @param  x_variance x_variance 浮点参数
 * @param  y_variance y_variance 浮点参数
 * @return EKF 操作状态，0 表示成功
 */
EkfStatus ChassisEKF_UpdatePosition(ChassisEkf *filter, float x, float y,
                                    float x_variance, float y_variance);
/**
 * @brief  更新航向
 * @param  filter 滤波器指针
 * @param  yaw 航向角（度）
 * @param  variance 方差
 * @return EKF 操作状态，0 表示成功
 */
EkfStatus ChassisEKF_UpdateHeading(ChassisEkf *filter, float yaw, float variance);
/* Joint correlated pose observation, transactional NIS gate (3 DoF).
 * R must be symmetric positive definite. No delayed-state replay. */
/**
 * @brief  更新位姿
 * @param  filter 滤波器指针
 * @param  pose 位姿指针
 * @param  max_nis 新息平方最大阈值
 * @return EKF 操作状态，0 表示成功
 */
EkfStatus ChassisEKF_UpdatePose(ChassisEkf *filter, const float pose[3],
                               const float covariance[3][3], float max_nis);
extern uint32_t g_ChassisEKF_Epoch;
/* Board adapter. Reset, Gyro and Poll: same cooperative task context.
 * Encoder only enqueues a bounded sample and may run in the control ISR.
 * Timestamps are host receipt times in microseconds, not sensor acquisition times. */
extern ChassisEkf g_ChassisEKF;
extern uint64_t g_ChassisEKF_TimestampUs;
extern EkfStatus g_ChassisEKF_Status;
extern uint8_t g_ChassisEKF_Ready;
/**
 * @brief  复位底盘扩展卡尔曼滤波Runtime
 * @return 无返回值
 */
void ChassisEKF_RuntimeReset(void);
/**
 * @brief  轮询底盘扩展卡尔曼滤波Runtime
 * @return 无返回值
 */
void ChassisEKF_RuntimePoll(void);
/**
 * @brief  把陀螺仪角速度送入底盘 EKF
 * @param  degrees_per_second 角速度（度/秒）
 * @param  timestamp_us 时间戳（微秒）
 * @return 无返回值
 */
void ChassisEKF_RuntimeGyro(float degrees_per_second, uint64_t timestamp_us);
/**
 * @brief  把编码器测速结果送入底盘 EKF
 * @param  speed 线速度
 * @param  degrees_per_second 角速度（度/秒）
 * @param  timestamp_us 时间戳（微秒）
 * @param  supported_chassis supported_chassis 整数参数
 * @return 无返回值
 */
void ChassisEKF_RuntimeEncoder(float speed, float degrees_per_second,
                               uint64_t timestamp_us, int supported_chassis);
#ifdef __cplusplus
}
#endif
#endif
