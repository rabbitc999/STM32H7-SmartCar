"""Host regression tests for production lidar + EKF integration, no hardware."""
from pathlib import Path
import subprocess
import shutil
root = Path(__file__).resolve().parents[2]
user = root/'STM32H743XIH6/User'
out = root/'Tests/h7tool/results/lidar_ekf'
out.mkdir(parents=True, exist_ok=True)
exe = out/'test_lidar_localization.exe'
subprocess.run([shutil.which('gcc') or 'gcc', '-O2', '-std=c11', '-Wall', '-Wextra', '-Werror',
    '-I'+str(user), '-I'+str(root/'STM32H743XIH6/Board/System'),
    *[str(user/name) for name in ['chassis_ekf.c', 'chassis_ekf_runtime.c', 'lidar_localization.c', 'lidar_localization_runtime.c']],
    str(Path(__file__).with_suffix('.c')), '-lm', '-o', str(exe)], check=True)
subprocess.run([str(exe)], check=True)
