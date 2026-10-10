"""Compile the real idle-power implementation against a controlled tick source."""
from pathlib import Path
import subprocess
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'Tests/h7tool/results'
s=(ROOT/'STM32H743XIH6/Board/System/bsp_pwr.c').read_bytes().decode('gbk')
s='\n'.join(l for l in s.splitlines() if not l.startswith('#include'))
test="""#include <stdint.h>
#include <cassert>
#include <cstdio>
static uint32_t tick;
uint32_t HAL_GetTick() { return tick; }
"""+s+"""
int main() {
 tick=0;PWR_RecordTime();tick=29999;assert(!PWR_IsAlarm());tick=30000;assert(PWR_IsAlarm());
 PWR_RecordTime();assert(!PWR_IsAlarm());tick+=29999;assert(!PWR_IsAlarm());
 tick=0xfffffff0;PWR_RecordTime();tick+=30000;assert(PWR_IsAlarm());
 PWR_SetPowerDownTime(5);PWR_RecordTime();tick+=4999;assert(!PWR_IsAlarm());tick++;assert(PWR_IsAlarm());
 puts("Power idle timer: timeout, activity reset, configurable seconds and millisecond wrap passed");
}
"""
path=OUT/'test_gui_power.cpp';path.write_text(test,encoding='utf-8')
exe=OUT/'test_gui_power.exe'
subprocess.run(['C:/Program Files/LLVM/bin/clang++.exe','-std=c++17',str(path),'-o',str(exe)],check=True)
subprocess.run([str(exe)],check=True)
