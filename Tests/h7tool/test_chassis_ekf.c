#include "chassis_ekf.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
/**
 * @brief  校验 EKF 状态有限且协方差矩阵对称正定（Cholesky 分解）
 * @param  f 待检查的 EKF 实例
 * @retval 无
 */
static void covariance_check(const ChassisEkf *f) {
    double L[6][6]={{0}};unsigned i,j,k;
    for(i=0;i<6;i++) {
        assert(isfinite(f->state[i]));
        for(j=0;j<6;j++)assert(fabsf(f->covariance[i][j]-f->covariance[j][i])<1e-5f);
        for(j=0;j<=i;j++) {
            double value=f->covariance[i][j];
            for(k=0;k<j;k++)value-=L[i][k]*L[j][k];
            if(i==j){assert(value>0);L[i][j]=sqrt(value);}else L[i][j]=value/L[j][j];
        }
    }
}
/**
 * @brief  运行时适配器辅助：馈入编码器数据并执行一次轮询
 * @param  speed 轮速
 * @param  rate 轮速角速度
 * @param  now 时间戳
 * @param  supported 是否有效
 * @retval 无
 */
static void encoder(float speed,float rate,uint64_t now,int supported) {
    ChassisEKF_RuntimeEncoder(speed,rate,now,supported);
    ChassisEKF_RuntimePoll();
}
/**
 * @brief  底盘 EKF 回归测试：直线运动、陀螺零偏、长时间转弯协方差、角度环绕与运行时新鲜度校验
 * @retval 0 全部通过
 */
int main(void) {
    ChassisEkf f,before;ChassisEkfConfig c;unsigned i;
    ChassisEKF_DefaultConfig(&c);
    assert(ChassisEKF_Init(&f,&c,0,0,0)==EKF_OK);
    f.state[EKF_V]=1;
    for(i=0;i<1000;i++)assert(ChassisEKF_Predict(&f,0.01f)==EKF_OK);
    assert(fabsf(f.state[EKF_X]-10)<0.001f&&fabsf(f.state[EKF_Y])<0.001f);
    before=f;assert(ChassisEKF_Predict(&f,0)==EKF_INVALID);
    assert(ChassisEKF_Predict(&f,1)==EKF_INVALID);
    assert(ChassisEKF_UpdateGyro(&f,NAN)==EKF_INVALID);
    assert(memcmp(&f,&before,sizeof(f))==0);
    assert(ChassisEKF_UpdatePosition(&f,1e6f,0,0.01f,0.01f)==EKF_REJECTED);
    assert(memcmp(&f,&before,sizeof(f))==0);
    assert(ChassisEKF_UpdateEncoder(&f,0,1e6f)==EKF_REJECTED);
    assert(memcmp(&f,&before,sizeof(f))==0);
    /* Stationary wheel rates identify positive gyro bias. */
    assert(ChassisEKF_Init(&f,&c,0,0,0)==EKF_OK);
    for(i=0;i<3000;i++) {
        assert(ChassisEKF_Predict(&f,0.01f)==EKF_OK);
        assert(ChassisEKF_UpdateEncoder(&f,0,0)==EKF_OK);
        assert(ChassisEKF_UpdateGyro(&f,0.05f)==EKF_OK);
        if(i%100==0)covariance_check(&f);
    }
    assert(fabsf(f.state[EKF_BIAS]-0.05f)<0.002f);
    assert(fabsf(f.state[EKF_W])<0.002f);
    /* Long turning trajectory with independent deterministic measurement perturbations. */
    assert(ChassisEKF_Init(&f,&c,0,0,0)==EKF_OK);
    {
        float x=0,y=0,yaw=0;
        for(i=0;i<10000;i++) {
            float mid=yaw+0.001f;x+=0.005f*cosf(mid);y+=0.005f*sinf(mid);yaw+=0.002f;
            assert(ChassisEKF_Predict(&f,0.01f)==EKF_OK);
            assert(ChassisEKF_UpdateEncoder(&f,0.5f+0.01f*sinf(i*1.31f),0.2f+0.01f*sinf(i*0.79f))==EKF_OK);
            assert(ChassisEKF_UpdateGyro(&f,0.25f+0.005f*sinf(i*0.43f))==EKF_OK);
            if(i%100==0) {
                assert(ChassisEKF_UpdatePosition(&f,x,y,0.01f,0.01f)==EKF_OK);
                assert(ChassisEKF_UpdateHeading(&f,yaw,0.01f)==EKF_OK);
                covariance_check(&f);
            }
        }
        assert(hypotf(f.state[0]-x,f.state[1]-y)<0.05f);
        assert(fabsf(f.state[EKF_BIAS]-0.05f)<0.005f);
    }
    assert(ChassisEKF_Init(&f,&c,0,0,3.13f)==EKF_OK);
    assert(ChassisEKF_UpdateHeading(&f,-3.13f,0.001f)==EKF_OK);
    assert(fabsf(f.state[2])>3.1f);
    /* Live adapter: units, no repeated gyro fusion, stale input, gap latch/reset. */
    ChassisEKF_RuntimeReset();
    ChassisEKF_RuntimeGyro(2.864789f,1000000);
    encoder(0,0,1000000,1);
    assert(g_ChassisEKF_Ready&&g_ChassisEKF_TimestampUs==1000000);
    assert(g_ChassisEKF.state[EKF_BIAS]>0.01f);
    before=g_ChassisEKF;
    assert(ChassisEKF_Predict(&before,0.02f)==EKF_OK);
    assert(ChassisEKF_UpdateEncoder(&before,0,0)==EKF_OK);
    encoder(0,0,1020000,1);
    for(i=0;i<6;i++)assert(fabsf(g_ChassisEKF.state[i]-before.state[i])<1e-6f);
    encoder(0,0,2000000,1);assert(!g_ChassisEKF_Ready);
    encoder(0,0,2020000,1);assert(!g_ChassisEKF_Ready);
    ChassisEKF_RuntimeReset();
    ChassisEKF_RuntimeGyro(100,1);
    encoder(0,0,1000000,1);
    assert(g_ChassisEKF.state[EKF_BIAS]==0);
    encoder(0,0,1020000,0);assert(!g_ChassisEKF_Ready);
    ChassisEKF_RuntimeReset();before=g_ChassisEKF;
    ChassisEKF_RuntimeEncoder(1,0,1000000,1);
    assert(memcmp(&before,&g_ChassisEKF,sizeof(before))==0);
    ChassisEKF_RuntimePoll();assert(g_ChassisEKF_Ready);
    ChassisEKF_RuntimeReset();
    for(i=0;i<9;i++)ChassisEKF_RuntimeEncoder(0,0,1000000+i*20000,1);
    ChassisEKF_RuntimePoll();assert(!g_ChassisEKF_Ready&&g_ChassisEKF_Status==EKF_INVALID);
    encoder(0,0,1200000,1);assert(!g_ChassisEKF_Ready);
    puts("PASS: straight motion, gyro bias, 10000-step turning trajectory, covariance SPD, angle wrap, outliers, invalid input, runtime freshness/gap/units");
    return 0;
}
