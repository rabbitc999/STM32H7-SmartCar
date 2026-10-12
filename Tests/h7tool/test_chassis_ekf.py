"""Offline EKF tests; no hardware access."""
from pathlib import Path
import shutil
import subprocess
root = Path(__file__).resolve().parents[2]
user = root / 'STM32H743XIH6/User'
out = root / 'Tests/h7tool/results/ekf'
out.mkdir(parents=True, exist_ok=True)
exe = out / 'test_chassis_ekf.exe'
subprocess.run([shutil.which('gcc') or 'gcc', '-std=c11', '-O2', '-Wall', '-Wextra', '-Werror', '-I'+str(user), str(user/'chassis_ekf.c'), str(user/'chassis_ekf_runtime.c'), str(Path(__file__).with_suffix('.c')), '-lm', '-o', str(exe)], check=True)
subprocess.run([str(exe)], check=True)
