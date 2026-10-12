"""Host tests; no board connection or servo movement."""
from pathlib import Path
import subprocess
import shutil
root = Path(__file__).resolve().parents[2]
out = root / 'Tests/h7tool/results/arm'
out.mkdir(parents=True, exist_ok=True)
(out / 'bsp_servo.h').write_text('enum {SERVO_1, SERVO_2}; void Servo_SetAngle(int, float);')
(out / 'bsp_pca9685.h').write_text('#include <stdint.h>\nuint8_t PCA9685_Read(uint8_t); void PCA9685_SetPWM(uint8_t, uint32_t, uint32_t);')
user = root / 'STM32H743XIH6/User'
exe = out / 'test_arm.exe'
subprocess.run([shutil.which('gcc') or 'gcc', '-std=c11', '-Wall', '-Wextra', '-Werror', '-I'+str(out), '-I'+str(user), str(user/'arm_kinematics.c'), str(user/'arm_control.c'), str(Path(__file__).with_suffix('.c')), '-lm', '-o', str(exe)], check=True)
subprocess.run([str(exe)], check=True)
