"""Verify each parser links without the other parser or runtime."""
from pathlib import Path
import subprocess
root = Path(__file__).resolve().parents[2]
cmd = root / 'STM32H743XIH6/Middleware/Command'
out = root / 'Tests/h7tool/results/command_cpp'
out.mkdir(parents=True, exist_ok=True)
for name, flags in [('string', []), ('hex', ['-DTEST_HEX'])]:
    exe = out / ('test_' + name + '_independent.exe')
    subprocess.run(['D:/MINGW64_YACC/bin/g++.exe', '-std=c++17', '-static', *flags,
                    '-I' + str(cmd), str(Path(__file__).with_name('test_command_parser_independent.cpp')),
                    str(cmd / ('cmd_' + name + '_parser.cpp')), '-o', str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
    print(name + ' independent parser: PASS')
