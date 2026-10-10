"""Build and run the embedded C++ runtime on the host with mock display writes."""
from pathlib import Path
import subprocess
ROOT=Path(__file__).resolve().parents[2]
GUI=ROOT/'STM32H743XIH6/Middleware/GUI'
exe=ROOT/'Tests/h7tool/results/test_gui_runtime.exe'
subprocess.run(['C:/Program Files/LLVM/bin/clang++.exe','-std=c++17','-g','-I',str(GUI),str(ROOT/'Tests/h7tool/test_gui_runtime.cpp'),str(GUI/'gui_runtime.cpp'),'-o',str(exe)],check=True)
subprocess.run([str(exe)],check=True)
