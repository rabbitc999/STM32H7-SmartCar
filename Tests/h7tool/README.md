# H7TOOL 调试工具

原生C++ MCP源码位于仓库根目录cpp；此处保存Python调试、烧录和测试脚本。
从原工作区迁入时修正了固件目录前缀。迁入只做离线验证，没有重新操作硬件。

## 构建与依赖

Windows，CMake、C++17编译器。从仓库根目录运行：

```powershell
cmake -S cpp -B cpp/build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build cpp/build -j 2
ctest --test-dir cpp/build --output-on-failure
python -m pip install -r Tests/h7tool/requirements.txt
```

C++工具直接使用Windows HID，不依赖Python运行。详细用法见../../cpp/README.zh-CN.txt。
cpp/config.json默认目标为STM32H743。cpp/mcp.config.example.json须替换为本机绝对路径。
第三方nlohmann/json源码及许可证随工具保留。Python依赖未固定版本，应在后续维护时记录实测版本。

## 常用入口

- flash_coroutine.py：完整Flash备份、烧录当前CMake固件、回读校验与复位。
- check_can_port_boot.py：启动进度、GUI、故障寄存器和CAN默认关闭检查。
- capture_gui.py：屏幕截图；gui_virtual_key_test.py：虚拟按键测试。
- file_transfer.py：串口HEX文件传输，使用--help查看参数。
- inspect_stall.py、monitor_stall.py：卡顿诊断。
- test_command_parsers_independent.py：解析器独立链接验证。
- cpp/verify_protocol.py与C++ --self-test：不接触硬件的工具测试。

## 使用约定

部分脚本保留现场H7TOOL UID、串口、引脚和主机编译器路径，换设备时须调整。
当前UID为002B00223131510339333437。读取ELF符号的脚本要求板上固件与ELF匹配。
历史测试可能引用已删除的条件域、旧调度器或旧结构偏移，运行前检查适配情况。

flash_和recover_会修改Flash；舵机测试会动作；部分test_及live_会写RAM、寄存器、文件或发送数据。
不要批量执行全部脚本，它们不属于自动化离线测试。check_can_port_boot.py复用test_can_pb89.py初始化部分。

当前烧录目录为STM32H743XIH6/build/clang-debug，结果写入Tests/h7tool/results。
构建产物、完整Flash备份、现场结果、截图和下载工具链不提交。
fetch_arm_runtime.py提供工具链下载参考，主机和MCU工具链配置仍须按本机路径设置。

## 雷达定位与 EKF 离线验证

安装参数待测，实机纠偏默认关闭。已确认角度为 0° 正前、顺时针；配置及仿真说明见 [LIDAR_LOCALIZATION.md](LIDAR_LOCALIZATION.md)。

```powershell
python Tests/h7tool/test_lidar_localization.py
python Tests/h7tool/simulate_lidar_ekf.py --stress
```

以上脚本不连接硬件；仿真需要 NumPy、Matplotlib 和主机 GCC。
