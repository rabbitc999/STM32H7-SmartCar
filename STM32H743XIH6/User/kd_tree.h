#ifndef __KD_TREE_H
#define __KD_TREE_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#include "bsp_system.h"

#define LIDAR_POSITION_MAX_NODES 600  // 最大节点数 

/**
 * @brief  描述激光雷达Point2D的数据结构
 */
typedef struct tagLidarPoint2D_T  // 定义二维点的结构体.
{
    float x, y;
} LidarPoint2D_T;

/**
 * @brief  KD 树节点，保存参考点及左右子树指针
 */
typedef struct tagLidarNodeKD_T  // 定义节点的结构体.
{
    LidarPoint2D_T point;
    struct tagLidarNodeKD_T *left;
    struct tagLidarNodeKD_T *right;
} LidarNodeKD_T;

/**
 * @brief  描述激光雷达位置的数据结构
 */
typedef struct tagLidarPosition_T
{
    LidarNodeKD_T *RootNode;                     // 上一时刻点云数据建立的树的根节点
    LidarPoint2D_T NodePoints[LIDAR_POSITION_MAX_NODES];        // 当前时刻的点云数据
    LidarPoint2D_T NodePointsCopy[LIDAR_POSITION_MAX_NODES];   // 中间变量
    LidarPoint2D_T TempPoints[LIDAR_POSITION_MAX_NODES];  // 中间变量
    LidarNodeKD_T NodeKDNodes[LIDAR_POSITION_MAX_NODES];           // 静态分配节点数组
    LidarNodeKD_T LastNodeKDNodes[LIDAR_POSITION_MAX_NODES];      // 静态分配节点数组
    int32_t availableNodeIndex;  // 跟踪下一个可用节点的索引
} LidarPosition_T;

/**
 * @brief  定位激光雷达位置
 * @param  PointList 点云列表指针
 * @param  currentYaw 当前航向角
 * @param  result 结果指针
 * @param  startFlag startFlag 整数参数
 * @return 无返回值
 */
void LidarPosition_Positioning(LidarDataList_T *PointList, float currentYaw, int32_t *result, uint8_t startFlag);
/**
 * @brief  前序遍历KD树
 * @param  outputBuffer 输出缓冲区
 * @param  length 缓冲区长度
 * @return 无返回值
 */
void LidarPosition_PreorderKDTree(char* outputBuffer, uint32_t length);

#endif
