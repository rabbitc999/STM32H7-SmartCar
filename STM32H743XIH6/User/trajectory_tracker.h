#ifndef __TRAJECTORY_TRACKER_H
#define __TRAJECTORY_TRACKER_H

#include "bsp_system.h" // 仍需包含基础类型定义

#include "car_map.h"
#include "path_planing.h"

// ================= 轨迹追踪配置参数 =================
// 轨迹追踪器路径的最大长度
// 注意：这里比 MAX_SOLVE_NODES 多了 1，是为起点预留的
#define TRACK_LEN_MAX 129

// 函数声明
/**
 * @brief  初始化跟踪器
 * @param  tracker tracker 数据指针
 * @param  track track 数据指针
 * @param  len 长度
 * @param  ld ld 浮点参数
 * @param  speed 线速度
 * @return 无返回值
 */
void Tracker_Init(TrajectoryTracker *tracker, PointType *track, uint16_t len, float ld, float speed);
/**
 * @brief  更新跟踪器
 * @param  tracker tracker 数据指针
 * @param  current_pose current_pose 输入参数
 * @return 无返回值
 */
void Tracker_Update(TrajectoryTracker *tracker, VectorType current_pose);

#endif