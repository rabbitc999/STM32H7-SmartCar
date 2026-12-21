#include "lidar_localization.h"
#include <string.h>
static ChassisEkf fused,odom;
static LidarLocalizer localizer;
static LidarLocResult result;
static unsigned long long timestamp;
/**
 * @brief  复位仿真桥：重置 EKF、定位器、结果与时间戳
 * @retval 无
 */
void sim_reset(void) {
    ChassisEkfConfig config;ChassisEKF_DefaultConfig(&config);
    ChassisEKF_Init(&fused,&config,0,0,0);odom=fused;
    LidarLoc_Init(&localizer,0);memset(&result,0,sizeof(result));timestamp=1000000;
}
/**
 * @brief  仿真一步运动预测：同时更新融合与里程计两条 EKF 通道
 * @param  dt 时间间隔（秒）
 * @param  speed 轮速
 * @param  wheel_rate 轮速角速度
 * @param  gyro_rate 陀螺角速度
 * @retval 无
 */
void sim_predict(float dt,float speed,float wheel_rate,float gyro_rate) {
    ChassisEKF_Predict(&fused,dt);ChassisEKF_UpdateEncoder(&fused,speed,wheel_rate);ChassisEKF_UpdateGyro(&fused,gyro_rate);
    ChassisEKF_Predict(&odom,dt);ChassisEKF_UpdateEncoder(&odom,speed,wheel_rate);ChassisEKF_UpdateGyro(&odom,gyro_rate);
    timestamp+=(unsigned long long)(dt*1000000+0.5f);
}
/**
 * @brief  向两条 EKF 通道注入位姿增量并放大对应方差
 * @param  dx,dy,yaw 位置与航向增量
 * @retval 无
 */
void sim_inject(float dx,float dy,float yaw) {
    fused.state[0]+=dx;fused.state[1]+=dy;fused.state[2]+=yaw;
    odom.state[0]+=dx;odom.state[1]+=dy;odom.state[2]+=yaw;
    fused.covariance[0][0]+=0.02f;fused.covariance[1][1]+=0.02f;fused.covariance[2][2]+=0.005f;
    odom.covariance[0][0]+=0.02f;odom.covariance[1][1]+=0.02f;odom.covariance[2][2]+=0.005f;
}
/**
 * @brief  用当前点云执行雷达定位校正
 * @param  points 点云数组
 * @param  count 点数
 * @retval 定位返回码
 */
int sim_scan(const LidarLocPoint *points,unsigned count) {
    return LidarLoc_Correct(&localizer,points,count,timestamp,timestamp,&fused,&result);
}
/**
 * @brief  按字段序号读取仿真结果（融合态/里程计态/定位质量指标）
 * @param  field 字段序号
 * @retval 字段数值
 */
float sim_value(unsigned field) {
    if(field<6)return fused.state[field];
    if(field<12)return odom.state[field-6];
    if(field==12)return result.inlier_ratio;
    if(field==13)return result.rmse;
    if(field==14)return (float)result.unmatched;
    if(field==15)return result.geometry_ratio;
    if(field>=16&&field<19)return result.pose[field-16];
    return 0;
}
