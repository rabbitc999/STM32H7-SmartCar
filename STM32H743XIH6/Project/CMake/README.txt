STM32H743XIH6 CMake 构建与 UART 调试说明

工具：CMake、LLVM clang/lld/llvm-objcopy、MinGW Make；无需 Keil。
当前电脑 LLVM 位于 C:/Program Files/LLVM/bin，Make 位于 D:/MINGW64_YACC/bin。
从 G:/Desktop/REMOTE_CAR 执行：

python Tests/h7tool/fetch_arm_runtime.py
cmake -S STM32_LUA_CAR/STM32H743XIH6 -B STM32_LUA_CAR/STM32H743XIH6/build/clang-debug -G "MinGW Makefiles" "-DCMAKE_TOOLCHAIN_FILE=Project/CMake/arm-clang.cmake" "-DCMAKE_MAKE_PROGRAM=D:/MINGW64_YACC/bin/mingw32-make.exe" "-DCMAKE_BUILD_TYPE=Debug"
cmake --build STM32_LUA_CAR/STM32H743XIH6/build/clang-debug -j6

fetch_arm_runtime.py 从 Arm 官方 GNU 工具链包中提取 newlib 头文件、Cortex-M7 硬浮点库及 libgcc；已有完整 Arm GNU 工具链时，可在配置中指定 ARM_RUNTIME_ROOT。
输出：build/clang-debug/stm32_lua_car.elf、.hex、.bin、.map。
BIN 间隙填充 0xFF，与擦除后的 Flash 保持一致。
DMA 缓冲位于 AXI SRAM，按 32 字节 cache line 对齐；外部 SDRAM 中固定地址的大型堆不由启动代码清零，需等待板级 SDRAM 初始化。

HEX 帧布局（所有多字节整数为大端）：
55 AA | command:1 | function:1 | payloadLength:2 | timestampMs:8 | payload:N | CRC32:4 | FF FE
总长度 N+20，N 范围 0..4084。
CRC32 覆盖 command 至 payload 结束，包含长度和完整时间戳；算法与 Python zlib.crc32 一致。
设备发送：timestampMs 由 TIM16 扩展计数产生，单位毫秒，组帧时采样。
设备默认时间为开机运行毫秒数，使用时间设置后按设置值继续递增；不是最后一个串口比特发送完成的时刻。
主机普通请求：timestampMs=0。
时间设置：command=0x02，function=0，payloadLength=0，timestampMs=所需 64 位毫秒时间；设备以新时间回复 ACK。
本命令设置协议的定时器时钟基准，不改写备份域 RTC 日历。
旧版 N+12 字节 HEX 帧不兼容；工程 C# HexSender/HexProtocolParser 已同步新格式。
C# 窗口原有文本 rtc 命令仍是独立文本接口；HEX 时间设置使用 HexSender.Send(0x02, 0, Array.Empty<byte>(), timestampMs)。

端口：
USART1 PA9/PA10：115200，调试 HEX，DMA1 Stream0 循环接收。
USART3 PB10/PB11：YDLidar X2 协议，115200，DMA1 Stream2 循环接收。
UART4 PH13/PH14：蓝牙串口，具体波特率由原有蓝牙初始化状态机配置。
UART5：IMU 串口，DMA1 Stream4；软件接收 FIFO 8 KiB，每次 IMU 任务排空积压数据。
FIFO 指软件环形缓冲，USART 外设硬件 FIFO 保留工程原有禁用配置。
RxBytes 是成功进入软件 FIFO 的字节数；RxDroppedBytes 是 FIFO 满时舍弃的字节数；RxErrors 是 UART/HAL 错误事件数。
累计计数可能含上电初始化及调试暂停期间数据，判断运行丢包应比较监测窗口前后增量。
蜂鸣器上电及主任务初始化均禁用；低压蜂鸣报警已移除，电池电压采集保留。

验证脚本位于工作区 Tests/h7tool：
python Tests/h7tool/test_uart_hex.py
python Tests/h7tool/flash_uart_hex.py
python Tests/h7tool/live_uart_test.py
flash_uart_hex.py 会先备份整片内部 Flash，再烧录、读回校验并复位运行；--monitor 只读回校验及复位监测。
live_uart_test.py 使用 H7TOOL UART1 外接目标 USART1；测试 64 位时间设置、拆分帧、1500/4084 字节载荷及连续帧，最后设置当前 Unix 毫秒时间。
H7TOOL 需处于允许 Lua 执行的主菜单；串口调试页面可能占用资源。仅上传 ACK 不代表 Lua 已执行，脚本须收到完整起止标记。
第一次修改前原始 Flash 备份：Tests/h7tool/results/h743_uart_20261010_120212/original_flash.bin，2 MiB。

GUI 优化与截图（C++17）：
Lua 中间件、Lua 任务及 GUI Lua 页面已移除。持久化设置中原脚本字段保留为 reserved_script*，避免改变配置布局。
现有 C 菜单、控件、命名和 GBK 注释保留，新增 gui_runtime.cpp 负责可回收菜单内存池及帧差异刷新。
分配器核心来自 G:/Desktop/ParseEngine/library/allocator/pool.h、pool.c，使用链表分块、首次适配、相邻空闲块合并。
嵌入式适配不依赖 STL、异常、RTTI、动态构造或全局 new；只允许 GUI 协作任务分配，禁止中断调用。
菜单池为片内 AXI SRAM 64 KiB，8 字节对齐；GUI_MenuFree 现在实际回收内存。
菜单及菜单项创建时显式清零，避免复用存储中的旧链表指针。容量、使用量及失败次数可通过调试符号查看。
绘图缓冲仍在 0xC0000000；历史帧在 0xC0400000；截图在 0xC0300000，两个 1 MiB 区域由链接脚本 NOLOAD 保留。
绘制完成后失效帧缓冲 CPU 数据缓存，确保比较 DMA2D 最新像素。未变化的 16 行块不发送；每次 GUI 任务最多传输一块后让出执行。
这是协作式分块 DMA，单块内仍同步等待 DMA 完成。正常刷新目标间隔 33 ms，任务服务间隔 1 ms。
SPI DMA 启动失败或 20 ms 超时立即退出，下一帧强制重刷；完成回调仅处理 LCD 对应 SPI。
按键 ISR 的 PWR_RecordTime 改用 HAL 毫秒计数，移除日历转换，空闲熄屏仍为 30 秒；支持计数回绕。
实体按键单击仍在松开时产生，原有双击、长按语义保留。虚拟按键测试不会代替 GPIO 消抖和实际按住测试。

新增 HEX 命令 0x11（帧头仍使用 64 位毫秒时间戳）：
请求 func=0、空数据：排队截图；func=1、空数据：查询状态。
两者返回 data 帧（func=2），22 字节数据：状态 U8、宽 U16、高 U16、像素格式 U8、总字节数 U32、截图 ID U32、捕获时间戳 U64。
状态 0=未请求，1=待捕获，2=就绪，3=暂不支持的显示后端。像素格式 1=RGB565，大端像素，按从上到下逐行排列。
请求 func=2、10 字节数据：截图 ID U32、偏移 U32、数量 U16（1..192）。
返回 data 帧（func=2）：截图 ID U32、偏移 U32、指定像素字节。所有多字节整数大端。
长度不符、越界、过期 ID、截图未就绪会返回原协议错误帧。新截图请求使旧截图失效，请单客户端下载。
快照仅在完整帧刷新完成后复制；下载期间 GUI 照常运行。当前接口支持 TFT GUI，无须写入板载文件系统。

从工作区运行截图工具：
python Tests/h7tool/capture_gui.py --output Tests/h7tool/results/screenshots/main.png
默认通过 USART1 请求/查询截图，使用同一 H7TOOL 的 SWD 快速下载，并实际校验首尾 UART 数据块；输出 PNG、原始 .rgb565 和 .json 元数据。
python Tests/h7tool/capture_gui.py --transport uart --output Tests/h7tool/results/screenshots/uart.png
uart 模式完全通过 0x11 分块下载，115200 下明显较慢。H7TOOL 保持主菜单，UART 接 USART1 PA9/PA10。
旧 User/screenshot.c 是未接入当前构建的 JPEG 路径；本次使用实际 RGB565 帧缓冲，不依赖该旧代码。

GUI 验证：
python Tests/h7tool/test_gui_runtime.py：真实 C++ 运行时的 1000 轮分配/释放/合并、耗尽、非法释放、差异刷新、尾块、传输失败恢复及完整帧截图测试。
python Tests/h7tool/test_gui_power.py：实际空闲计时代码的阈值、活动重置、可配置秒数和毫秒回绕测试。
python Tests/h7tool/gui_virtual_key_test.py：真实 UART 虚拟按键进入菜单、IMU 图表、导航和返回主界面，采样菜单选择指针、GUI/按键耗时及 UART 丢包增量。

LCD 分块窗口修复：旧 LL 8 位发送在 FIFO 可写后即关 SPI/释放片选，可能截断列/行地址末字节。
命令/地址改用等待 EOT 的 HAL 轮询发送；每次先恢复 8 位数据宽度，避免与 16 位 LL 像素填充混用时等待不结束。
LL 像素发送结束也改为等待 TXC 后禁用 SPI。实体 LCD 是否与截图一致仍需观察屏幕，内存截图不代表 LCD 显存读回。
python Tests/h7tool/test_gui_capture_protocol.py：实机串口验证有效块以及长度、过期 ID、越界、零/超大数量、未知操作的错误响应。

DWT detach recovery (2026-10-10)
-------------------------------
pyOCD clears DEMCR on disconnect. Firmware DWT delays must restore TRCENA
and CYCCNTENA before waiting, including when a disconnect occurs mid-delay.
bsp_dwt.c now restores both without resetting CYCCNT; elapsed-cycle arithmetic
handles counter wrap. Hardware test: Tests/h7tool/test_dwt_recovery.py clears
both enables 20 times and verifies GUI/key progress, then disconnects for
15 seconds and checks continued uptime and frames on reattach.
The HEX 64-bit millisecond timestamp remains based on TIM16, not DWT.

UART DMA configuration (2026-10-10)
-----------------------------------
USART1/2/3 and UART4/5: circular RX DMA + software RX FIFO; normal TX DMA
with software TX FIFO and aligned staging buffer/cache clean. TX startup
failures retain staging data for retry. TX counters: TxBytes (accepted by
DMA), TxCompleteEvents, TxErrors, TxDroppedBytes (FIFO overflow).
USART6 (PG9 RX), UART7 (PA8 RX): circular RX DMA, receive only; no TX pin
is configured. RX DMA HT, TC, IDLE are retained on all seven ports.
DMA1 streams 0..4: RX ports 1..5; streams 5..7: TX ports 1..3.
DMA2 stream 0: LCD; streams 1,2: TX ports 4,5; streams 3,4: RX ports 6,7.
Software FIFOs are distinct from peripheral/DMA hardware FIFO modes, which
remain disabled. Fault/emergency immediate UART output remains polling.
USART2 direct H7TOOL regression: live_uart2_test.py requires exactly 14024
received bytes; test includes binary payload, maximum frame and bursts.
USART6 raw FIFO test is prepared in Tests/h7tool/test_uart6_dma_fifo.py;
requires H7TOOL TX -> PG9 and common GND. USART1 PA9 can be connected to
H7TOOL RX for independent TX tests, without permanently routing replies.
