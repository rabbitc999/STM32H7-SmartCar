"""Deterministic ray-cast simulations invoking the production C matcher and EKF."""
from pathlib import Path
import ctypes as ct
import csv
import json
import math
import shutil
import subprocess
import numpy as np
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'Tests/h7tool/results/lidar_ekf'
USER = ROOT / 'STM32H743XIH6/User'
OUT.mkdir(parents=True, exist_ok=True)
DLL = OUT / 'lidar_sim.dll'
subprocess.run([shutil.which('gcc') or 'gcc', '-shared', '-O2', '-std=c11', '-Wall', '-Wextra', '-Werror',
    '-I'+str(USER), str(USER/'chassis_ekf.c'), str(USER/'lidar_localization.c'),
    str(Path(__file__).with_name('lidar_sim_bridge.c')), '-lm', '-o', str(DLL)], check=True)
lib = ct.CDLL(str(DLL))
class Point(ct.Structure):
    """数据结构/类：Point"""
    _fields_ = [('x', ct.c_float), ('y', ct.c_float)]
lib.sim_predict.argtypes = [ct.c_float]*4
lib.sim_inject.argtypes = [ct.c_float]*3
lib.sim_scan.argtypes = [ct.POINTER(Point), ct.c_uint]
lib.sim_scan.restype = ct.c_int
lib.sim_value.argtypes = [ct.c_uint]
lib.sim_value.restype = ct.c_float
ANGLES = np.linspace(-math.pi, math.pi, 256, endpoint=False)
STATUS = ['ok', 'reference', 'invalid', 'too_few', 'low_overlap', 'noisy', 'degenerate', 'not_converged', 'jump', 'ekf_rejected', 'stale', 'warmup']

# Asymmetric room plus a static partition; fixed at world coordinates.
WALLS = [(-3,-2,5,-2), (5,-2,5,4), (5,4,-3,4), (-3,4,-3,-2), (2,1,3.5,1), (3.5,1,3.5,2.5)]
def scan(pose, rng, obstacle=False, noise=0.008, vibration=(0,0,0)):
    """扫描"""
    x,y,yaw = pose
    ranges = np.full(256, 20.0)
    directions = np.column_stack((np.cos(ANGLES+yaw), np.sin(ANGLES+yaw)))
    walls = list(WALLS)
    if obstacle:
        # A stationary box appears near the forward path. The point-robot path
        # passes above it; no actuator/collision response is simulated.
        bx,by=0.87,-0.50
        walls += [(bx,by-.42,bx,by+.42), (bx,by+.42,bx+.3,by+.42), (bx+.3,by+.42,bx+.3,by-.42), (bx+.3,by-.42,bx,by-.42)]
    for ax,ay,bx,by in walls:
        ex,ey=bx-ax,by-ay
        denom=directions[:,0]*ey-directions[:,1]*ex
        safe=np.where(np.abs(denom)>1e-9,denom,np.nan)
        t=((ax-x)*ey-(ay-y)*ex)/safe
        u=((ax-x)*directions[:,1]-(ay-y)*directions[:,0])/safe
        valid=(t>0)&(u>=0)&(u<=1)
        ranges=np.where(valid,np.minimum(ranges,t),ranges)
    ranges += rng.normal(0,noise,256)
    pts=np.column_stack((ranges*np.cos(ANGLES),ranges*np.sin(ANGLES)))
    vx,vy,va=vibration
    rot=np.array([[math.cos(va),-math.sin(va)],[math.sin(va),math.cos(va)]])
    pts=pts@rot.T+np.array([vx,vy])
    raw_min=float(np.min(ranges[np.abs(ANGLES)<math.pi/6]))
    data=(Point*len(pts))(*(Point(float(a),float(b)) for a,b in pts))
    return data,raw_min

def run(name, seed, write_csv=True):
    """运行"""
    rng=np.random.default_rng(seed)
    lib.sim_reset()
    pose=np.zeros(3)
    initial,_=scan(pose,rng)
    assert lib.sim_scan(initial,256)==1
    rows=[]
    for step in range(1200):
        t=(step+1)*0.02
        v=0.08; w=0.025
        pose[0]+=v*math.cos(pose[2]+w*.01)*.02
        pose[1]+=v*math.sin(pose[2]+w*.01)*.02
        pose[2]+=w*.02
        enc=v+0.006+rng.normal(0,0.006)
        wr=w+0.002+rng.normal(0,0.004)
        gyro=w+0.025+rng.normal(0,0.002)
        if name=='ekf_jitter' and 4<=t<12:
            enc += 0.10*math.sin(2*math.pi*4*t)
            wr += 0.25*math.sin(2*math.pi*3*t)
            gyro += 0.06*math.sin(2*math.pi*5*t)
        lib.sim_predict(.02,float(enc),float(wr),float(gyro))
        # Deliberate state-estimate jumps with increased uncertainty, applied equally to both filters.
        if name=='ekf_jitter' and step in (200,400,600):
            lib.sim_inject(.16,-.10,.06)
        if step%5:
            continue
        event=4<=t<12
        obstacle=name=='sudden_obstacle' and event
        noisy=name=='lidar_jitter' and event
        vibration=(.12*math.sin(t*17), .10*math.cos(t*13), .06*math.sin(t*11)) if noisy else (0,0,0)
        points,front=scan(pose,rng,obstacle=obstacle,noise=.13 if noisy else .008,vibration=vibration)
        before=np.array([lib.sim_value(i) for i in range(3)])
        status=lib.sim_scan(points,256)
        fused=np.array([lib.sim_value(i) for i in range(3)])
        odom=np.array([lib.sim_value(i+6) for i in range(3)])
        delta_yaw=math.remainder(float(fused[2]-before[2]),2*math.pi)
        rows.append(dict(t=t,event=int(event),status=status,front=front,
            true_x=pose[0],true_y=pose[1],fused_x=fused[0],fused_y=fused[1],odom_x=odom[0],odom_y=odom[1],
            fused_error=float(np.linalg.norm(fused[:2]-pose[:2])),odom_error=float(np.linalg.norm(odom[:2]-pose[:2])),
            yaw_error=abs(math.remainder(float(fused[2]-pose[2]),2*math.pi)),
            inlier_ratio=lib.sim_value(12),rmse=lib.sim_value(13),unmatched=lib.sim_value(14),
            correction=float(np.linalg.norm(fused[:2]-before[:2])),yaw_correction=abs(delta_yaw)))
    if write_csv:
        with (OUT/(name+'.csv')).open('w',newline='',encoding='utf-8') as stream:
            writer=csv.DictWriter(stream,fieldnames=list(rows[0]));writer.writeheader();writer.writerows(rows)
    event_rows=[r for r in rows if r['event']]
    after=[r for r in rows if r['t']>=14]
    counts={label:sum(r['status']==i for r in rows) for i,label in enumerate(STATUS)}
    metrics=dict(status_counts=counts,position_rmse_m=math.sqrt(np.mean([r['fused_error']**2 for r in rows])),
        odom_rmse_m=math.sqrt(np.mean([r['odom_error']**2 for r in rows])),
        final_error_m=rows[-1]['fused_error'],odom_final_error_m=rows[-1]['odom_error'],
        max_correction_m=max(r['correction'] for r in rows),max_yaw_correction_rad=max(r['yaw_correction'] for r in rows),
        event_rejected_fraction=sum(r['status']!=0 for r in event_rows)/len(event_rows),
        recovery_accepted_fraction=sum(r['status']==0 for r in after)/len(after),
        event_mean_unmatched=float(np.mean([r['unmatched'] for r in event_rows])),
        baseline_mean_unmatched=float(np.mean([r['unmatched'] for r in rows if r['t']<4])))
    assert metrics['max_correction_m']<=.06001
    assert metrics['max_yaw_correction_rad']<=.03501
    assert metrics['recovery_accepted_fraction']>.6, (name,metrics)
    assert metrics['final_error_m']<.10, (name,metrics)
    assert metrics['position_rmse_m']<metrics['odom_rmse_m'], (name,metrics)
    if name=='sudden_obstacle':
        assert min(r['front'] for r in event_rows)<.7
        assert metrics['event_mean_unmatched']>metrics['baseline_mean_unmatched']+10
    if name=='lidar_jitter':
        assert metrics['event_rejected_fraction']>.7
        assert all(r['correction']==0 for r in rows if r['status']!=0)
    return rows,metrics

def verify_correlated_pose_update():
    """Compare production Joseph update to an independent NumPy Kalman update."""
    class Config(ct.Structure):
        """数据结构/类：配置"""
        _fields_ = [(name,ct.c_float) for name in ['a','w','b','ev','ew','g','gate','dt']]
    class Filter(ct.Structure):
        """数据结构/类：Filter"""
        _fields_ = [('state',ct.c_float*6),('covariance',(ct.c_float*6)*6),('config',Config)]
    lib.ChassisEKF_DefaultConfig.argtypes = [ct.POINTER(Config)]
    lib.ChassisEKF_UpdatePose.argtypes = [ct.POINTER(Filter),ct.POINTER(ct.c_float),ct.POINTER(ct.c_float),ct.c_float]
    lib.ChassisEKF_UpdatePose.restype = ct.c_int
    rng=np.random.default_rng(90317)
    for _ in range(100):
        A=rng.normal(size=(6,6));P=A@A.T+np.eye(6)*.1
        B=rng.normal(size=(3,3));R=B@B.T+np.eye(3)*.1
        state=rng.normal(size=6);state[2]=math.remainder(state[2],2*math.pi)
        pose=state[:3]+rng.normal(0,.1,3)
        innovation=pose-state[:3];innovation[2]=math.remainder(innovation[2],2*math.pi)
        K=np.linalg.solve(P[:3,:3]+R,P[:3,:]).T
        expected=state+K@innovation;expected[2]=math.remainder(expected[2],2*math.pi)
        expected_P=P-K@P[:3,:]
        f=Filter();lib.ChassisEKF_DefaultConfig(ct.byref(f.config))
        for i in range(6):
            f.state[i]=state[i]
            for j in range(6): f.covariance[i][j]=P[i,j]
        z=(ct.c_float*3)(*pose);r=(ct.c_float*9)(*R.ravel())
        assert lib.ChassisEKF_UpdatePose(ct.byref(f),z,r,1e6)==0
        np.testing.assert_allclose(np.array(f.state),expected,atol=1e-5,rtol=1e-5)
        actual=np.array([[f.covariance[i][j] for j in range(6)] for i in range(6)])
        np.testing.assert_allclose(actual,expected_P,atol=2e-5,rtol=2e-5)
        assert np.linalg.eigvalsh(actual).min()>0
    print('PASS: 100 correlated pose updates versus independent NumPy reference')

def main():
    """程序主入口"""
    import argparse
    parser=argparse.ArgumentParser()
    parser.add_argument('--stress',action='store_true',help='Also run nine additional seeded scenarios')
    args=parser.parse_args()
    verify_correlated_pose_update()
    results={}
    fig,axes=plt.subplots(3,3,figsize=(16,11),layout='constrained')
    for row,name in enumerate(['sudden_obstacle','lidar_jitter','ekf_jitter']):
        data,metrics=run(name,20261012+row)
        results[name]=metrics
        times=[r['t'] for r in data]
        axes[row,0].plot(times,[r['odom_error'] for r in data],label='Encoder + gyro EKF')
        axes[row,0].plot(times,[r['fused_error'] for r in data],label='EKF + lidar correction')
        axes[row,0].set_ylabel('Position error (m)');axes[row,0].set_title(name.replace('_',' ').title())
        axes[row,1].plot(times,[r['inlier_ratio'] for r in data],label='Inlier ratio')
        axes[row,1].scatter(times,[1 if r['status']==0 else 0 for r in data],s=5,label='Correction accepted')
        axes[row,1].set_ylim(-.05,1.1);axes[row,1].set_ylabel('Quality / acceptance')
        axes[row,2].plot(times,[r['correction']*100 for r in data],label='Translation correction')
        axes[row,2].axhline(6,color='r',linestyle='--',label='6 cm limit')
        axes[row,2].set_ylabel('Per-scan correction (cm)')
        for ax in axes[row]:
            ax.axvspan(4,12,color='orange',alpha=.12);ax.set_xlabel('Time (s)');ax.grid(alpha=.25);ax.legend(fontsize=8)
        print(name,json.dumps(metrics,ensure_ascii=False))
    fig.suptitle('Production C scan matcher + EKF | 24 s per scenario | seeded ray-cast simulation\nOrange: disturbance window; synthetic results, not hardware measurements')
    fig.savefig(OUT/'simulation.png',dpi=160)
    (OUT/'summary.json').write_text(json.dumps(results,indent=2),encoding='utf-8')
    print('PASS: three scenarios; artifacts:',OUT)

    if args.stress:
        stress={}
        for seed in [71,203,997]:
            for name in ['sudden_obstacle','lidar_jitter','ekf_jitter']:
                _,metric=run(name,seed,write_csv=False)
                stress[f'{name}_{seed}']=metric
        (OUT/'stress_summary.json').write_text(json.dumps(stress,indent=2),encoding='utf-8')
        print('PASS: nine additional seeded scenarios')

if __name__=='__main__':
    main()
