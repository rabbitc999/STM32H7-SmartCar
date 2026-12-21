#ifndef LIDAR_LOCALIZATION_RUNTIME_H
#define LIDAR_LOCALIZATION_RUNTIME_H
#include "lidar_localization.h"
#include "bsp_lidar.h"
#ifdef __cplusplus
extern "C" {
#endif
/**
 * @brief  激光雷达在车体上的安装外参与测距范围
 */
typedef struct {
    float forward_m, left_m, yaw_rad;
    /* Confirmed convention: zero forward, clockwise positive. Use -1. */
    float angle_sign;
    float min_range_m, max_range_m;
    /* Low-speed gates because parser has no per-point acquisition timestamps. */
    float max_linear_speed, max_angular_speed;
    float reference_max_speed, reference_max_rate;
} LidarLocMount;
/**
 * @brief  激光雷达定位运行时统计信息
 */
typedef struct {
    uint32_t submitted, overwritten, accepted, rejected, reference_epoch;
    uint64_t last_scan_us, last_correction_us;
    float front_min_m;
    uint8_t enabled, near_obstacle;
} LidarLocRuntimeStats;
extern LidarLocResult g_LidarLocResult;
extern LidarLocRuntimeStats g_LidarLocStats;
/* Default disabled. Supply measured mounting values before enabling.
 * All functions run in cooperative task context, never ISR. */
/**
 * @brief  使能激光雷达定位Runtime
 * @param  mount 雷达安装参数指针
 * @return 返回状态码，0 表示成功
 */
int LidarLoc_RuntimeEnable(const LidarLocMount *mount);
/**
 * @brief  关闭激光雷达定位Runtime
 * @return 无返回值
 */
void LidarLoc_RuntimeDisable(void);
/**
 * @brief  提交激光雷达定位Runtime
 * @param  scan 扫描点云指针
 * @param  receipt_us 回执时间戳（微秒）
 * @return 无返回值
 */
void LidarLoc_RuntimeSubmit(const LidarDataList_T *scan,uint64_t receipt_us);
/**
 * @brief  轮询激光雷达定位Runtime
 * @param  now_us 当前时间（微秒）
 * @return 无返回值
 */
void LidarLoc_RuntimePoll(uint64_t now_us);
#ifdef __cplusplus
}
#endif
#endif
