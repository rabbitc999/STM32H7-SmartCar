# 代码评审：改动前的风险清单

评审对象：`STM32_SLAM_CAR`（gitee.com/embed2026/STM32_LUA_CAR）主控端 `STM32H743XIH6/`
评审时间：2026-10-12
评审方式：只读静态检查（未编译、未改动任何文件），逐条附文件与行号

---

## 0 一句话结论

这套代码的**结构已经是一个可维护工程**，不是毕设水平的堆砌；但里面留着三条"迁移与搬迁"的接缝
（FreeRTOS → 裸机调度器、单份源码双处存放、跨项目搬来的中间件），
这三处会在你动手改的时候**先于你的业务逻辑爆掉**。先清接缝，再改功能。

---

## 1 先钉住：这些别改坏

| 模块 | 规模 | 为什么值钱 |
|---|---|---|
| `Middleware/GUI/` | **12425 行**（`gui_menu_item.c` 2039、`gui_painter_base.c` 1948、`gui_menu.c` 1282） | 手写的绘图层 + 菜单树 + 文件浏览器 + 文本查看器 + 极坐标图 + 坐标图 + 截屏，**不是 LVGL**。这是"拒绝黑盒"最实在的产物，也是全仓最难重建的一块 |
| `Middleware/Expression/` | 4 文件，词法 / 语法 / 变量分离 | 被 `condition_task` 与 `cmd_user_string.c` 正常挂载，接口干净 |
| `User/chassis_ekf*.c` | `chassis_ekf.c` 166 + `_runtime.c` 99 | `#if defined(__arm__)` 分支提供 host 侧 no-op 锁 → **算法可以编到 PC 上跑**，这是全仓唯一具备可测试性的算法模块，应作为模板推广 |
| `Middleware/Allocator/pool.*` | 链表 / bump 双实现，编译期 `-DMEMORY_ALLOCATOR_TYPE` 选择 | 被 `gui_runtime.cpp` 使用，注释诚实标注 "Pool core adapted from ParseEngine/library/allocator" |
| `User/` 整体 | 14022 行（含 1287 行第三方 `tiny_jpeg.h`） | `Board` / `Middleware` / `User` 三层清晰；命名规范（`g_` 前缀、`模块_动词`、`_T` 后缀）落地一致 |

---

## 2 动手前的坑（按"会不会立刻炸"排序）

### P0 会立刻炸

**2.1 `xGuiMutex` 只有声明没有定义（疑似链接期地雷）**

```
STM32H743XIH6/User/screenshot.c:35   extern SemaphoreHandle_t xGuiMutex;
STM32H743XIH6/User/screenshot.c:260  if (xSemaphoreTake(xGuiMutex, portMAX_DELAY) != pdTRUE)
```

在 `STM32H743XIH6/` 全树检索 `xGuiMutex`，**只有这两处命中，没有任何定义或创建处**。
同族残留：`User/file.c:68` 有一行被注释掉的 `xSemaphoreTake(xFatFsMutex, ...)`。

⇒ 结论：这是 FreeRTOS → 裸机调度器迁移**没清干净的半成品**。要么该分支从未被调用（死代码），
要么当前构建路径里还留着 FreeRTOS 的符号定义。**改这里之前先确认**：编译一遍看是否报
`undefined reference to xGuiMutex`；若报，说明这段是死代码，直接删掉并换成裸机临界区。

**2.2 FreeRTOS 并未真正剥离**

```
STM32H743XIH6/Board/System/bsp_malloc.h:45    #include "FreeRTOS.h"
STM32H743XIH6/Board/Hardware/bsp_uart.h:12    #include "FreeRTOS.h"
STM32H743XIH6/User/hardware_task.h:9          #include "FreeRTOS.h"
STM32H743XIH6/Middleware/FreeRTOS/            整目录仍在
```

全树检索 `pvPortMalloc` / `vTaskDelay` / `xTaskCreate` / `vTaskStartScheduler`，
**除 `screenshot.c:260` 外无任何 API 调用** ⇒ 只是头文件与目录残留。

⚠️ 但 `README.md` 已对外宣传"**不依赖 RTOS**"，而构建树里还挂着 FreeRTOS。

### P1 改了不生效（最容易白干一晚上）

**2.3 `simple_task_config.h` 是孤儿文件，真正生效的配置在 `simple_task.h` 里**

- 声明"所有配置均在此集中管理，便于移植和优化"的 `User/simple_task_config.h`，
  **全树没有任何一个文件 include 它**（只有它自己被匹配到）。
- 实际生效的是 `User/simple_task.h` 第 31–88 行内联的那一份。
- 两份的值**还不一致**：

| 宏 | `simple_task_config.h` | `User/simple_task.h`（生效） |
|---|---|---|
| `TASK_USE_STATE_ONCE` | 0 | **1** |
| `TASK_USE_USER_STATE` | 0 | **1** |

⇒ 你以后想关掉某个功能去改 config 文件，会发现"改了没反应"。

**2.4 `T_STA(x)` 与 `TASK_USE_USER_STATE` 存在隐式耦合**

`User/simple_task.h:540` 定义 `#define T_STA(x) ((x)->currentTask->userState)`，
用它的代码依赖 `userState` 字段存在。**关掉 `TASK_USE_USER_STATE` 会连带编不过**——
所以上面的值不是随便填的，合并两份配置时要先确认哪些代码在用 `T_STA`。

**2.5 同一份调度器源码在两个位置各存一份**

| 位置 | 时间 | 行尾 | `STATE_ONCE/USER_STATE` |
|---|---|---|---|
| `D:\Desktop\Workspace\Task\simple_task.*` | 2026-08-20 | CRLF | 0 / 0 |
| `STM32_SLAM_CAR\STM32H743XIH6\User\simple_task.*` | 2026-08-24 | LF | 1 / 1 |

`simple_task.c` 忽略行尾后**完全相同**，`simple_task.h` 有 12 行真实差异。
⇒ 两份并存，改错一份不会报错，只会让行为莫名其妙。
**建议**：以仓库版（较新）为唯一真源，`Task/` 那份删掉或改成指向仓库的说明。

> 附：比对时务必用 `diff --strip-trailing-cr`，否则 CRLF/LF 会伪造出"整文件全不一样"的假差异
> （本次第一次比对就报出 1908 行差异，全是行尾造成的）。

### P2 结构级（不炸，但会持续收税）

**2.6 `app_system.h`：循环包含 + 头文件里挂全局 extern**

`User/app_system.h`（444 行）开头有大段自述，说明这是"轮趣小车的方案"，
用"每个外设头文件包含 system.h、system.h 再包含外设头文件"的循环包含来共享全局变量，
并自行写明"坏处是需要处理循环包含问题"。

⇒ 代价：任何新增模块都要插进这个环；宏与 `extern` 变量的可见性**取决于 include 顺序**
（文件内注释已经把这个脆弱机制描述得很清楚，说明踩过）。
**改造方向**（他自己在图里已画出这条链）：按"感知 / 决策 / 控制"三段各建一个 ctx 结构体，
用 `xxx_Init(&ctx)` 传参而不是 `extern` 共享。不要一次改完，一模块一模块挪。

**2.7 源码编码混用：148 个文件是 GBK/ANSI**

`STM32H743XIH6/` 下 **148 个 `.c/.h/.txt/.md` 不是 UTF-8**（几乎整个 `Board/Hardware/`、
以及 `STM32H743XIH6/命名规范.txt` 本身），而 `User/` 下的新文件是 UTF-8。

⇒ 风险：Keil 默认 ANSI 能过，但 Git diff / VSCode / 任何 UTF-8 工具会显示乱码；
用非 ASCII 路径或批量脚本处理时极易把中文注释写坏。
**动手第一步就该做**：统一转 UTF-8，并加 `.editorconfig` 固定编码与行尾。

**2.8 12k 行 GUI 没有 host 侧测试**

全仓唯一能编到 PC 上的是 `chassis_ekf_runtime.c` 那类带 `#else` 分支的算法。
`gui_painter_base.c` 是纯绘制逻辑，是**最适合也最容易**搬上 PC 做像素级回归的一块；
现在改 GUI 只能靠烧板子看屏幕。

### P3 小瑕疵（顺手就能清）

- `TASK_USE_QUENE` —— `QUEUE` 拼错；`TASK_READ_TASK_PEROID` —— `PERIOD` 拼错。
  **两份配置里都错**，显然是复制传播的，改的时候会 grep 不到正确拼写。
- `simple_task.h:148` `typedef uint8_t TaskListTag_T;` 注释写着"保留，未使用"。
- `Middleware/Allocator/pool.h:1` include guard 仍叫 `PARSEENGINE_MEMORY_POOL_H`，
  注释在讲 `containerAllocator.hpp` / 导出 exe —— 跨项目搬来的痕迹，改这个模块时会误导。

---

## 3 建议的修改顺序

1. **统一编码与行尾**（P2.7）：GBK → UTF-8，加 `.editorconfig`、必要时补 `.gitattributes`。
   这一步先做，否则后面每个 diff 都不可读。
2. **确认 `xGuiMutex` 是不是死代码**（P0.1）：先编一次；删掉该死分支，
   临界区改用 `simple_task.h` 里已经提供的 `TASK_DISABLE_TIMER_IRQ()` / `TASK_ENABLE_TIMER_IRQ()`。
3. **清理 FreeRTOS 残留**（P0.2）：去掉三处 `#include "FreeRTOS.h"`，
   `Middleware/FreeRTOS/` 移出构建（先别删目录，确认编译通过再删）。这一步做完，README 的"不依赖 RTOS"才成立。
4. **合并两份配置**（P1.3/P1.4）：让 `simple_task.h` `#include "simple_task_config.h"`，
   删掉 `.h` 里重复的宏；合并前先 grep 谁在用 `T_STA`。值以实际生效的 1/1 为准。
5. **给调度器定唯一真源**（P1.5）：仓库版为准，`Task/` 那份清理掉。
6. **拆 `app_system.h` 的循环包含**（P2.6）：按感知/决策/控制三段做 ctx 结构体，一个一个模块迁。
7. **给算法与绘图层补 host 测试**（P2.8）：照 `chassis_ekf_runtime.c` 的 `#if defined(__arm__)` 模式，
   先让 `simple_task` 与 `gui_painter_base` 能在 PC 上编起来跑断言。
   `cpp/` 已有 CMake 工程，可以挂进去。
8. 顺手清 P3 的拼写与过时宏名（会碰到 P1.3 的合并，一起做）。

---

## 4 与论文 / README 的一处不一致（改文档时一并修）

`README.md` 测试结果表：

- "里程计精度 相对误差最大 0.97%，平均 **0.46%**，标准差 **0.24%**"
  → 平均 0.46% 与论文表 6-1 一致（已修正）；但标准差按表 6-1 的 10 组数据重算约为 **0.26%**，
  0.24% 是论文正文里的旧数字，**没跟着改**。
- "YOLO26s 识别 在自定义路标测试集上 **mAP50 达到 95% 以上**（详见论文附录）"
  → 论文**正文**查不到任何 mAP / 精确率数值（仅在第 4 章以曲线趋势定性描述）；
  "附录"里可抽取到的只有 `召回率曲线`、`精确率和召回率之间的关系` 等图题。
  **附录图片本身未做 OCR**，若图中确有该数值，请在正文补一句并注明图号，否则这句引用是悬空的。

---

## 5 本次评审的边界

- 未编译、未运行、未改动任何文件；所有结论均可按行号复核。
- `xGuiMutex` 的结论限于 `STM32H743XIH6/` 子树；若工程还引用了本仓库之外的目标，
  请以一次真实编译的结果为准。
- 编码检测覆盖 `STM32H743XIH6/` 下 `.c/.h/.cpp/.hpp/.txt/.md`，
  第三方库（`Libraries/`、`Middleware/FatFs/`、`Middleware/FreeRTOS/`）的编码未逐个人工确认。
