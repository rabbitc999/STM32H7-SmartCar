#include "arm_kinematics.h"
#include "arm_control.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
static unsigned writes, camera_writes, joint_writes;
/**
 * @brief  PCA9685 读寄存器桩函数：校验寄存器号并返回固定版本值
 * @param  reg 寄存器地址
 * @retval 固定返回 121
 */
unsigned char PCA9685_Read(unsigned char reg){assert(reg==254);return 121;}
/**
 * @brief  PCA9685 写 PWM 桩函数：校验参数并累计写入次数
 * @param  ch 通道号
 * @param  on 起始计数
 * @param  off 结束计数
 * @retval 无
 */
void PCA9685_SetPWM(unsigned char ch,unsigned on,unsigned off){assert(ch<6&&on==0&&off<4096);writes++;}
/**
 * @brief  舵机设角度桩函数：校验角度范围并分类累计摄像头/关节写入次数
 * @param  index 舵机序号
 * @param  angle 角度（0~180）
 * @retval 无
 */
void Servo_SetAngle(int index,float angle){assert(angle>=0&&angle<=180);writes++;if(index==1)camera_writes++;else joint_writes++;}
/**
 * @brief  机械臂运动学回归测试：正逆解往返、异常值与 7+1 舵机路由校验
 * @retval 0 全部通过
 */
int main(void) {
    ArmModel m={0};ArmPose pose,actual;float q[7]={0},seed[7]={0},result[7];unsigned i,n;
    m.damping=1;m.orientation_scale=100;m.position_tolerance=0.05f;
    m.rotation_tolerance=0.001f;m.max_step=0.1f;m.iterations=300;
    for(i=0;i<7;i++){m.joint[i].min=-3.14f;m.joint[i].max=3.14f;m.joint[i].alpha=i%2?1.5707963f:-1.5707963f;m.joint[i].d=30;m.joint[i].a=20;}
    for(n=0;n<100;n++) {
        for(i=0;i<7;i++){q[i]=0.5f*sinf((float)(n*7+i));seed[i]=q[i]+0.08f;}
        assert(Arm_Forward(&m,q,&pose)==ARM_OK);
        assert(Arm_Inverse(&m,&pose,seed,result)==ARM_OK);
        assert(Arm_Forward(&m,result,&actual)==ARM_OK);
        for(i=0;i<3;i++)assert(fabsf(actual.p[i]-pose.p[i])<0.05f);
    }
    pose.p[0]=1e6f;result[0]=123;
    assert(Arm_Inverse(&m,&pose,seed,result)==ARM_NO_CONVERGENCE&&result[0]==123);
    pose.r[0][0]=NAN;assert(Arm_Inverse(&m,&pose,seed,result)==ARM_INVALID);
    q[0]=NAN;assert(Arm_Forward(&m,q,&pose)==ARM_INVALID);
    /* Exact 180 degree orientation must not be mistaken for zero error. */
    memset(&m,0,sizeof(m));for(i=0;i<7;i++){m.joint[i].min=-4;m.joint[i].max=4;seed[i]=0;}
    m.damping=0.1f;m.orientation_scale=1;m.position_tolerance=0.01f;m.rotation_tolerance=0.001f;m.max_step=0.1f;m.iterations=200;
    memset(&pose,0,sizeof(pose));pose.r[0][0]=-1;pose.r[1][1]=-1;pose.r[2][2]=1;
    assert(Arm_Inverse(&m,&pose,seed,result)==ARM_OK);
    assert(Arm_Forward(&m,result,&actual)==ARM_OK);assert(actual.r[0][0]<-0.999f);
    {
        ArmServoCalibration c[8];float joints[7]={0};
        for(i=0;i<8;i++){c[i].zero_deg=90;c[i].direction=1;c[i].min_deg=0;c[i].max_deg=180;c[i].pulse_min_us=500;c[i].pulse_max_us=2500;}
        assert(ArmControl_Enable(c)==ARM_OK&&writes==0);
        assert(ArmControl_WriteJoints(joints)==ARM_OK&&writes==7&&joint_writes==1&&camera_writes==0);
        assert(ArmControl_SetCameraPitch(0)==ARM_OK&&camera_writes==1);
        joints[6]=10;assert(ArmControl_WriteJoints(joints)==ARM_INVALID&&writes==8);
        ArmControl_Disable();assert(ArmControl_WriteJoints(seed)==ARM_INVALID);
    }
    puts("PASS: 100 FK/IK round trips, pi rotation, invalid/unreachable targets, 7+1 routing and atomic validation");return 0;
}
