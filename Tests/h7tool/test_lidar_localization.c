#include "lidar_localization_runtime.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
static LidarLocalizer localizer;
static LidarLocPoint reference[256],scan[256];
static LidarDataList_T raw;
/**
 * @brief  构造矩形房间参考点云（256 点，四边分布）
 * @retval 无
 */
static void room(void) {
    unsigned i;
    for(i=0;i<64;i++) {
        float t=(i+0.5f)/64;
        reference[i]=(LidarLocPoint){-2+5*t,-2};
        reference[64+i]=(LidarLocPoint){3,-2+6*t};
        reference[128+i]=(LidarLocPoint){3-5*t,4};
        reference[192+i]=(LidarLocPoint){-2,4-6*t};
    }
}
/**
 * @brief  将参考点云按给定位姿刚体变换，生成观测扫描
 * @param  x,y 平移
 * @param  yaw 航向角
 * @retval 无
 */
static void transform_scan(float x,float y,float yaw) {
    unsigned i;float c=cosf(yaw),s=sinf(yaw);
    for(i=0;i<256;i++) {
        float dx=reference[i].x-x,dy=reference[i].y-y;
        scan[i]=(LidarLocPoint){c*dx+s*dy,-s*dx+c*dy};
    }
}
/**
 * @brief  构造矩形房间的原始雷达测距数据（角度+距离）
 * @retval 无
 */
static void raw_room(void) {
    unsigned i;raw.count=256;
    for(i=0;i<256;i++) {
        float a=i*6.28318530718f/256,c=cosf(a),s=-sinf(a);
        float x=c>0?3/c:(c<0?-2/c:1000);
        float y=s>0?4/s:(s<0?-2/s:1000);
        raw.buffer[i].angle=i*360.0f/256;
        raw.buffer[i].distance=fminf(x,y)*1000;
    }
}
/**
 * @brief  雷达定位回归测试：位姿匹配、异常输入、刚性抖动、线段退化、相关协方差与运行时启停校验
 * @retval 0 全部通过
 */
int main(void) {
    ChassisEkf f,before;ChassisEkfConfig config;
    LidarLocResult result;float zero[3]={0},seed[3]={.1f,-.1f,.02f};unsigned i;
    room();LidarLoc_Init(&localizer,0);
    assert(LidarLoc_SetReference(&localizer,reference,256,zero)==LIDAR_LOC_REFERENCE);
    transform_scan(.05f,.02f,.03f);
    assert(LidarLoc_Match(&localizer,scan,256,seed,&result)==LIDAR_LOC_OK);
    assert(hypotf(result.pose[0]-.05f,result.pose[1]-.02f)<.005f);
    assert(fabsf(result.pose[2]-.03f)<.001f);
    scan[0].x=NAN;assert(LidarLoc_Match(&localizer,scan,256,seed,&result)==LIDAR_LOC_INVALID);
    assert(LidarLoc_Match(&localizer,scan,257,seed,&result)==LIDAR_LOC_INVALID);
    assert(LidarLoc_Match(&localizer,reference,1,seed,&result)==LIDAR_LOC_TOO_FEW);
    ChassisEKF_DefaultConfig(&config);ChassisEKF_Init(&f,&config,0,0,0);
    LidarLoc_Init(&localizer,0);
    assert(LidarLoc_Correct(&localizer,reference,256,1000000,1000000,&f,&result)==LIDAR_LOC_REFERENCE);
    for(i=1;i<=3;i++) {
        LidarLocStatus status=LidarLoc_Correct(&localizer,reference,256,1000000+i*100000,1000000+i*100000,&f,&result);
        assert(status==(i<3?LIDAR_LOC_WARMUP:LIDAR_LOC_OK));
    }
    before=f;
    assert(LidarLoc_Correct(&localizer,reference,256,1300000,1300000,&f,&result)==LIDAR_LOC_STALE);
    assert(memcmp(&before,&f,sizeof(f))==0);
    /* Rigid coherent lidar displacement: temporal gate, despite low residual. */
    transform_scan(.20f,0,.08f);
    assert(LidarLoc_Correct(&localizer,scan,256,1400000,1400000,&f,&result)==LIDAR_LOC_JUMP);
    assert(memcmp(&before,&f,sizeof(f))==0);
    /* Complete occlusion has no useful correspondences; never correct the filter. */
    for(i=0;i<256;i++)scan[i]=(LidarLocPoint){.2f*cosf(i*.1f),.2f*sinf(i*.1f)};
    assert(LidarLoc_Correct(&localizer,scan,256,1500000,1500000,&f,&result)==LIDAR_LOC_LOW_OVERLAP);
    assert(memcmp(&before,&f,sizeof(f))==0);
    for(i=0;i<256;i++)scan[i]=(LidarLocPoint){i*.02f,1};
    LidarLoc_Init(&localizer,0);
    assert(LidarLoc_SetReference(&localizer,scan,256,zero)==LIDAR_LOC_REFERENCE);
    assert(LidarLoc_Match(&localizer,scan,256,zero,&result)==LIDAR_LOC_DEGENERATE);
    /* Correlated pose covariance, joint outlier rejection and invalid R. */
    {
        float pose[3]={.1f,-.1f,.05f};
        float R[3][3]={{.01f,.004f,.001f},{.004f,.02f,-.001f},{.001f,-.001f,.005f}};
        assert(ChassisEKF_UpdatePose(&f,pose,R,11.345f)==EKF_OK);
        before=f;pose[2]=2;
        assert(ChassisEKF_UpdatePose(&f,pose,R,11.345f)==EKF_REJECTED);
        assert(memcmp(&before,&f,sizeof(f))==0);
        R[0][0]=-1;assert(ChassisEKF_UpdatePose(&f,pose,R,11.345f)==EKF_INVALID);
        assert(memcmp(&before,&f,sizeof(f))==0);
    }
    /* Board adapter disabled until measured parameters are explicitly supplied. */
    raw_room();ChassisEKF_RuntimeReset();LidarLoc_RuntimeDisable();
    LidarLoc_RuntimeSubmit(&raw,1000000);assert(g_LidarLocStats.submitted==0);
    {
        LidarLocMount mount={.forward_m=0,.left_m=0,.yaw_rad=0,.angle_sign=-1,
            .min_range_m=.1f,.max_range_m=10,.max_linear_speed=.15f,.max_angular_speed=.15f,
            .reference_max_speed=.02f,.reference_max_rate=.03f};
        assert(LidarLoc_RuntimeEnable(&mount));
        for(i=0;i<5;i++) {
            uint64_t tick=1000000+i*100000;
            ChassisEKF_RuntimeEncoder(0,0,tick,1);ChassisEKF_RuntimePoll();
            LidarLoc_RuntimeSubmit(&raw,tick);LidarLoc_RuntimePoll(tick);
        }
        assert(g_LidarLocStats.accepted==2);
        /* Use clockwise angle shift to represent a counterclockwise body turn. */
        for(i=0;i<256;i++)raw.buffer[i].angle+=1;
        ChassisEKF_RuntimeEncoder(0,0,1500000,1);ChassisEKF_RuntimePoll();
        LidarLoc_RuntimeSubmit(&raw,1500000);LidarLoc_RuntimePoll(1500000);
        assert(g_LidarLocResult.status==LIDAR_LOC_OK);
        assert(g_LidarLocResult.pose[2]>0.015f&&g_LidarLocResult.pose[2]<.020f);
        /* Epoch reset discards old reference and pending scans. */
        ChassisEKF_RuntimeReset();LidarLoc_RuntimePoll(1600000);
        assert(g_LidarLocResult.status==LIDAR_LOC_WARMUP);
        raw.count=901;LidarLoc_RuntimeSubmit(&raw,1700000);
        assert(g_LidarLocResult.status==LIDAR_LOC_INVALID);
        mount.angle_sign=1;assert(!LidarLoc_RuntimeEnable(&mount));
        assert(!g_LidarLocStats.enabled);
    }
    puts("PASS: pose matching, invalid/bounded input, rigid lidar jitter, line degeneracy, correlated EKF pose, atomic rejection, clockwise conversion, disabled/epoch runtime");
    return 0;
}
