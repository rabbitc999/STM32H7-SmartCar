#ifndef LIDAR_LOCALIZATION_H
#define LIDAR_LOCALIZATION_H
#include "chassis_ekf.h"
#ifdef __cplusplus
extern "C" {
#endif
#define LIDAR_LOC_MAX_POINTS 256
#define LIDAR_LOC_MAX_ITERATIONS 12
/**
 * @brief  单个激光雷达扫描点，含距离与角度
 */
typedef struct { float x,y; } LidarLocPoint;
/**
 * @brief  激光雷达定位状态枚举
 */
typedef enum {
    LIDAR_LOC_OK, LIDAR_LOC_REFERENCE, LIDAR_LOC_INVALID,
    LIDAR_LOC_TOO_FEW, LIDAR_LOC_LOW_OVERLAP, LIDAR_LOC_NOISY,
    LIDAR_LOC_DEGENERATE, LIDAR_LOC_NOT_CONVERGED, LIDAR_LOC_JUMP,
    LIDAR_LOC_EKF_REJECTED, LIDAR_LOC_STALE, LIDAR_LOC_WARMUP,
    LIDAR_LOC_MOTION, LIDAR_LOC_DISABLED
} LidarLocStatus;
/**
 * @brief  激光雷达点云匹配与门限参数
 */
typedef struct {
    float correspondence_distance, residual_limit, huber_scale;
    float min_inlier_ratio, max_rmse, normal_ratio, min_geometry_ratio;
    float max_seed_translation, max_seed_yaw;
    float temporal_translation_slack, temporal_yaw_slack;
    float max_update_translation, max_update_yaw, max_nis;
    float position_variance_floor, yaw_variance_floor;
    unsigned min_points, iterations, confirmations;
} LidarLocConfig;
/**
 * @brief  激光雷达定位结果，含位姿修正量与置信度
 */
typedef struct {
    LidarLocStatus status;
    float pose[3], covariance[3][3];
    float rmse, inlier_ratio, geometry_ratio;
    unsigned inliers, unmatched;
} LidarLocResult;
/**
 * @brief  描述激光雷达Localizer的数据结构
 */
typedef struct {
    LidarLocConfig config;
    LidarLocPoint reference[LIDAR_LOC_MAX_POINTS];
    LidarLocPoint normals[LIDAR_LOC_MAX_POINTS];
    uint16_t order[LIDAR_LOC_MAX_POINTS];
    unsigned reference_count, consecutive;
    uint64_t last_scan_us, last_good_us;
    float last_good_pose[3];
} LidarLocalizer;
/**
 * @brief  将激光雷达定位恢复为默认配置
 * @param  config 配置指针
 * @return 无返回值
 */
void LidarLoc_DefaultConfig(LidarLocConfig *config);
/**
 * @brief  初始化激光雷达定位
 * @param  localizer 定位器指针
 * @param  config 配置指针
 * @return 无返回值
 */
void LidarLoc_Init(LidarLocalizer *localizer,const LidarLocConfig *config);
/* Input points: metres in body frame, already corrected for lidar mounting.
 * Reference is frozen, anchored in EKF local world; not a global SLAM map. */
/**
 * @brief  设置参考帧
 * @param  localizer 定位器指针
 * @param  points points 数据指针
 * @param  count 元素数量
 * @param  world_pose world_pose 输入参数
 * @return 雷达定位操作状态，0 表示成功
 */
LidarLocStatus LidarLoc_SetReference(LidarLocalizer *localizer,
    const LidarLocPoint *points,unsigned count,const float world_pose[3]);
/**
 * @brief  匹配激光雷达定位
 * @param  localizer 定位器指针
 * @param  points points 数据指针
 * @param  count 元素数量
 * @param  seed 迭代初值数组
 * @param  result 结果指针
 * @return 雷达定位操作状态，0 表示成功
 */
LidarLocStatus LidarLoc_Match(const LidarLocalizer *localizer,
    const LidarLocPoint *points,unsigned count,const float seed[3],LidarLocResult *result);
/* Task context only. Reject stale scans; quality + temporal gates + joint EKF NIS.
 * last_good tracks geometrically valid lidar poses independently of EKF acceptance. */
/**
 * @brief  用扫描点云修正底盘 EKF 位姿
 * @param  localizer 定位器指针
 * @param  points points 数据指针
 * @param  count 元素数量
 * @param  scan_us scan_us 整数参数
 * @param  state_us state_us 整数参数
 * @param  filter 滤波器指针
 * @param  result 结果指针
 * @return 雷达定位操作状态，0 表示成功
 */
LidarLocStatus LidarLoc_Correct(LidarLocalizer *localizer,
    const LidarLocPoint *points,unsigned count,uint64_t scan_us,uint64_t state_us,
    ChassisEkf *filter,LidarLocResult *result);
#ifdef __cplusplus
}
#endif
#endif
