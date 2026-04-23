## **完整API说明（按功能分类）：**

## 一、**输入设备类**

### **Key库** (按键功能)
| 函数 | 参数 | 返回值 | 说明 |
|------|------|--------|------|
| `Get(key, mode)` | `key`(int): 按键ID<br>`mode`(int): 事件类型 | bool: 是否有事件 | 检查并清除按键事件 |
| `IsClicked(key)` | `key`(int): 按键ID | bool: 是否单击 | 检查按键单击事件 |
| `IsDoubleClicked(key)` | `key`(int): 按键ID | bool: 是否双击 | 检查按键双击事件 |
| `IsLongPressed(key)` | `key`(int): 按键ID | bool: 是否长按 | 检查按键长按事件 |
| `IsRepeated(key)` | `key`(int): 按键ID | bool: 是否重复 | 检查按键重复触发 |
| `HasEvent(key, event)` | `key`(int): 按键ID<br>`event`(int): 事件类型 | bool: 是否有事件 | 检查特定事件（不自动清除） |
| `IsAction(key)` | `key`(int): 按键ID | bool: 是否动作状态 | 检查按键是否处于按下状态 |
| `ClearEvent(key, event)` | `key`(int): 按键ID<br>`event`(int): 事件类型 | bool: 成功 | 清除按键事件 |
| `ResetState(key)` | `key`(int): 按键ID | bool: 成功 | 重置按键所有状态 |
| `SetEvent(key, event)` | `key`(int): 按键ID<br>`event`(int): 事件类型 | bool: 成功 | 手动设置按键事件 |

### 常量：
- `ENTER`, `UP`, `DOWN` - 按键物理标识符
- `CLICK`, `LONG_PRESS`, `DOUBLE_CLICK`, `NONE`, `REPEAT` - 事件类型标识符

### **IMU库** (惯性测量单元)
| 函数 | 参数 | 返回值 | 说明 |
|------|------|--------|------|
| `GetEulerAngle()` | 无 | float, float, float: roll, pitch, yaw | 获取欧拉角（单位：度） |
| `GetRawData()` | 无 | 6个float: accelX/Y/Z, gyroX/Y/Z | 获取原始数据<br>加速度：m/s?<br>角速度：deg/s |
| `Calibrate(imuFixCount)` | `imuFixCount`(int): 校准采样次数 | bool: 成功 | 校准IMU传感器 |
| `SetEulerAngle(pitch, roll, yaw)` | 三个float: 俯仰、横滚、偏航角（度） | bool: 成功 | 设置欧拉角基准 |
| `ResetOrientation()` | 无 | bool: 成功 | 重置方向（归零） |

## 二、**输出显示类**

### **GUI库** (图形界面)
| 函数 | 参数 | 返回值 | 说明 |
|------|------|--------|------|
| `SetFontSize(size)` | `size`(int): 字体ID | 无 | 设置显示字体大小 |
| `SetFillMode(mode)` | `mode`(int): 填充模式 | 无 | 设置图形填充模式 |
| `DrawPoint(x, y, color)` | `x,y`(int): 坐标<br>`color`(int): RGB565颜色 | bool: 成功 | 绘制像素点<br>坐标：左上角为(0,0)<br>Y轴向下为正 |
| `ShowString(x, y, str, font_color, bg_color)` | `x,y`(int): 起始坐标<br>`str`(string): 文本<br>`font_color,bg_color`(int): 颜色 | bool: 成功 | 显示字符串 |
| `ShowNumber(x, y, num, len, font_color, bg_color)` | `x,y`(int): 坐标<br>`num`(int): 数值<br>`len`(int): 显示位数<br>`font_color,bg_color`(int): 颜色 | bool: 成功 | 显示整数 |
| `ShowFloatNumber(x, y, num, int_len, frac_len, font_color, bg_color)` | `x,y`(int): 坐标<br>`num`(float): 数值<br>`int_len,frac_len`(int): 位数<br>`font_color,bg_color`(int): 颜色 | bool: 成功 | 显示浮点数 |
| `Fill(start_x, start_y, end_x, end_y, color)` | 四个int: 矩形对角坐标<br>`color`(int): 颜色 | bool: 成功 | 填充矩形区域 |
| `Clear(color)` | `color`(int): 清屏颜色 | bool: 成功 | 清空显示区域 |
| `DrawLine(x0, y0, x1, y1, color)` | 四个int: 直线端点坐标<br>`color`(int): 颜色 | bool: 成功 | 绘制直线 |
| `DrawCircle(x, y, radius, color)` | `x,y`(int): 圆心坐标<br>`radius`(int): 半径<br>`color`(int): 颜色 | bool: 成功 | 绘制圆形 |
| `DrawEllipse(x, y, a, b, color)` | `x,y`(int): 中心坐标<br>`a,b`(int): 长短半轴<br>`color`(int): 颜色 | bool: 成功 | 绘制椭圆 |


**注意：**颜色格式使用16位RGB565（0-65535）格式

### 常量：
- 字体大小：`FONT_SIZE_12`, `FONT_SIZE_24`, `FONT_SIZE_12_EN`, `FONT_SIZE_24_EN`, `FONT_SIZE_16`, `FONT_SIZE_32`, `FONT_SIZE_16_EN`, `FONT_SIZE_32_EN`
- 填充模式：`FILL_COVER`(覆盖填充), `FILL_TRANSPARENT`(透明填充)
- 颜色：`COLOR_WHITE`, `COLOR_BLACK`, `COLOR_BLUE`, `COLOR_RED`, `COLOR_GREEN`, `COLOR_CYAN`, `COLOR_YELLOW`, `COLOR_GRAY`
- LCD尺寸：`WIDTH` (整数): LCD宽度, `HEIGHT` (整数): Lua可用显示区域高度

### **Beep库** (蜂鸣器控制)
| 函数 | 参数 | 返回值 | 说明 |
|------|------|--------|------|
| `On(on_time, off_time, cycle)` | `on_time,off_time`(int): 时间(ms)<br>`cycle`(int): 循环次数 | bool: 成功 | 按模式开启蜂鸣器 |
| `Once()` | 无 | bool: 成功 | 蜂鸣器响一声（500ms） |
| `Off()` | 无 | bool: 成功 | 关闭蜂鸣器 |

## 三、**通信接口类**

### **UART库** (串口通信)
| 函数 | 参数 | 返回值 | 说明 |
|------|------|--------|------|
| `GetString(comx)` | `comx`(int): 串口号 | string: 接收数据 | 读取字符串数据 |
| `SendString(comx, data)` | `comx`(int): 串口号<br>`data`(string): 发送数据 | bool: 成功 | 发送字符串数据 |
| `GetHex(comx)` | `comx`(int): 串口号 | table: 字节数组 | 读取HEX数据（返回表） |
| `SendHex(comx, hex_str)` | `comx`(int): 串口号<br>`hex_str`(string): HEX字符串 | bool: 成功 | 发送HEX格式数据 |
| `Clear(comx)` | `comx`(int): 串口号 | bool: 成功 | 清空接收缓冲区 |

### 常量：
- `COM1`, `COM2`, `COM3`, `COM4` - 串口标识符

### **I2C库** (I2C通信)
| 函数 | 参数 | 返回值 | 说明 |
|------|------|--------|------|
| `Init(i2c_id, scl_port, scl_pin, sda_port, sda_pin)` | `i2c_id`(int): 实例ID<br>引脚参数：端口和引脚号 | bool: 成功 | 初始化I2C实例 |
| `Write(i2c_id, dev_addr, data, [len])` | `i2c_id`(int): 实例ID<br>`dev_addr`(int): 7位地址<br>`data`(string): 数据<br>`len`(int,可选): 长度 | bool: 成功 | I2C写数据 |
| `Read(i2c_id, dev_addr, len)` | `i2c_id`(int): 实例ID<br>`dev_addr`(int): 7位地址<br>`len`(int): 读取长度 | string: 读取数据 | I2C读数据 |
| `ReadReg(i2c_id, dev_addr, reg_addr, [reg_len], read_len)` | `i2c_id`(int): 实例ID<br>`dev_addr`(int): 地址<br>`reg_addr`(string): 寄存器地址<br>`reg_len`(int,可选): 地址长度<br>`read_len`(int): 读取长度 | string: 读取数据 | 读取寄存器 |
| `WriteReg(i2c_id, dev_addr, reg_addr, [reg_len], data, [data_len])` | `i2c_id`(int): 实例ID<br>`dev_addr`(int): 地址<br>`reg_addr`(string): 寄存器地址<br>`reg_len`(int,可选): 地址长度<br>`data`(string): 写入数据<br>`data_len`(int,可选): 数据长度 | bool: 成功 | 写入寄存器 |

### **SPI库** (SPI通信)
| 函数 | 参数 | 返回值 | 说明 |
|------|------|--------|------|
| `Init(spi_id, sck_port, scl_pin, mosi_port, mosi_pin, miso_port, miso_pin, [cs_port, cs_pin])` | `spi_id`(int): 实例ID<br>多个引脚参数<br>`cs_port,cs_pin`(int,可选): 片选引脚 | bool: 成功 | 初始化SPI实例 |
| `Transfer(spi_id, data)` | `spi_id`(int): 实例ID<br>`data`(int): 发送字节(0-255) | int: 接收字节(0-255) | SPI单字节传输 |
| `SetCS(spi_id, level)` | `spi_id`(int): 实例ID<br>`level`(int): 电平(0/1) | bool: 成功 | 设置片选引脚电平 |

### **GPIO库** (GPIO操作)
| 函数 | 参数 | 返回值 | 说明 |
|------|------|--------|------|
| `SetMode(port, pin, mode, pull)` | `port`(int): 端口ID<br>`pin`(int): 引脚号<br>`mode`(int): 模式<br>`pull`(int): 上下拉 | bool: 成功 | 设置GPIO模式 |
| `Write(port, pin, level)` | `port`(int): 端口ID<br>`pin`(int): 引脚号<br>`level`(int): 电平(0/1) | bool: 成功 | 设置GPIO输出电平 |
| `Read(port, pin)` | `port`(int): 端口ID<br>`pin`(int): 引脚号 | int: 电平值(0/1/-1) | 读取GPIO输入电平<br>-1表示引脚被系统占用 |
| `Toggle(port, pin)` | `port`(int): 端口ID<br>`pin`(int): 引脚号 | bool: 成功 | 翻转GPIO电平 |
| `CheckUsed(port, pin)` | `port`(int): 端口ID<br>`pin`(int): 引脚号 | bool: 是否被占用 | 检查引脚是否被系统占用 |

### 常量：
- 模式：`MODE_INPUT`(输入), `MODE_OUTPUT_PP`(推挽输出), `MODE_OUTPUT_OD`(开漏输出), `MODE_AF`(复用功能)
- 上下拉：`PULL_NONE`(无), `PULL_UP`(上拉), `PULL_DOWN`(下拉)
- 电平：`LOW`(0), `HIGH`(1)
- 端口：`PORT_A`, `PORT_B`, `PORT_C`, ..., `PORT_K`
- 引脚号：`PIN_1`, `PIN_2`, `PIN_3`, ... , `PIN_15`

## 四、**控制与计算类**

### **Car库** (小车控制)
| 函数 | 参数 | 返回值 | 说明 |
|------|------|--------|------|
| `Control(speedX, speedT)` | `speedX`(float): 前进速度(m/s)<br>`speedT`(float): 转向速度(deg/s) | bool: 成功 | 控制小车基本运动 |
| `ControlEx(speedX, speedY, speedT)` | `speedX`(float): X轴速度(m/s)<br>`speedY`(float): Y轴速度(m/s)<br>`speedT`(float): 转向速度(deg/s) | bool: 成功 | 控制小车扩展运动 |
| `SetRemoteMode()` | 无 | bool: 成功 | 设置为遥控控制模式 |
| `SetStopMode()` | 无 | bool: 成功 | 设置为停止模式 |
| `GetData()` | 无 | float, float, float: 实际X/Y/T速度 | 获取实际速度数据 |
| `SetServoAngle(angle)` | `angle`(float): 角度(度) | bool: 成功 | 设置舵机角度 |
| `GetVoltage()` | 无 | float: 电压值(伏特) | 获取电池电压 |

### 常量：
- `STATE_REMOTE` (整数)：遥控控制模式
- `STATE_STOP` (整数)：停止模式

### **Math库** (快速数学函数)
| 函数 | 参数 | 返回值 | 说明 |
|------|------|--------|------|
| `Sin(x)` | `x`(float): 角度(度) | float: 正弦值 | 正弦函数（角度制） |
| `Cos(x)` | `x`(float): 角度(度) | float: 余弦值 | 余弦函数（角度制） |
| `Tan(x)` | `x`(float): 角度(度) | float: 正切值 | 正切函数（角度制） |
| `Atan2(y, x)` | `y,x`(float): 坐标值 | float: 角度(度) | 坐标反正切（角度制） |
| `Exp(x)` | `x`(float): 指数 | float: e的x次幂 | 指数函数 |
| `Log(x)` | `x`(float): 真数(x>0) | float: 自然对数 | 自然对数函数 |
| `Sqrt(x)` | `x`(float): 被开方数(x≥0) | float: 平方根 | 平方根函数 |
| `InvSqrt(x)` | `x`(float): 被开方数(x>0) | float: 倒数平方根 | 快速倒数平方根 |
| `Asin(x)` | `x`(float): 值(-1≤x≤1) | float: 角度(度) | 反正弦函数（角度制） |
| `Acos(x)` | `x`(float): 值(-1≤x≤1) | float: 角度(度) | 反余弦函数（角度制） |
| `DegToRad(deg)` | `deg`(float): 角度值 | float: 弧度值 | 角度转弧度 |
| `RadToDeg(rad)` | `rad`(float): 弧度值 | float: 角度值 | 弧度转角度 |

**注意：** 所有三角函数均使用角度制（度），而非弧度制。通过查表法实现快速计算。

### 常量：
- `PI` (浮点数)：圆周率π ≈ 3.141592653589793
- `E` (浮点数)：自然常数e ≈ 2.718281828459045

## 五、**数据存储类**

### **FatFS库** (文件操作)
| 函数 | 参数 | 返回值 | 说明 |
|------|------|--------|------|
| `Read(filename, [size])` | `filename`(string): 文件路径<br>`size`(int,可选): 读取字节数 | string或nil: 文件内容 | 读取文件 |
| `Write(filename, data)` | `filename`(string): 文件路径<br>`data`(string): 写入数据 | bool, int: 成功, 写入字节数 | 写入文件（覆盖） |
| `Append(filename, data)` | `filename`(string): 文件路径<br>`data`(string): 追加数据 | bool, int: 成功, 写入字节数 | 追加数据到文件 |
| `Copy(src_path, dst_path)` | `src_path,dst_path`(string): 源/目标路径 | bool: 成功 | 复制文件 |
| `Delete(path)` | `path`(string): 文件路径 | bool: 成功 | 删除文件 |
| `GetSize(path)` | `path`(string): 文件路径 | int: 文件大小(字节) | 获取文件大小 |
| `CreateDirectory(dir_path)` | `dir_path`(string): 目录路径 | bool: 成功 | 创建目录 |
| `RemoveDirectory(dir_path)` | `dir_path`(string): 目录路径 | bool: 成功 | 删除目录 |
| `CopyDirectory(src_path, dst_path)` | `src_path,dst_path`(string): 源/目标目录 | bool: 成功 | 复制目录 |

### **ProgramInfo库** (程序信息存储)
| 函数 | 参数 | 返回值 | 说明 |
|------|------|--------|------|
| `Get(key)` | `key`(string): 键名 | string或nil: 值 | 获取配置值 |
| `Set(key, value)` | `key`(string): 键名<br>`value`(string): 值 | bool: 成功 | 设置配置值 |
| `Remove(key)` | `key`(string): 键名 | bool: 成功 | 删除配置项 |
| `GetDefault(key, defaultValue)` | `key`(string): 键名<br>`defaultValue`(string): 默认值 | string: 值或默认值 | 获取配置值（带默认） |
| `HasKey(key)` | `key`(string): 键名 | bool: 是否存在 | 检查键是否存在 |
| `GetCount()` | 无 | int: 配置项数量 | 获取配置数量 |
| `GetAllString()` | 无 | string: 配置字符串 | 获取所有配置的字符串 |
| `Reload([filename])` | `filename`(string,可选): 文件路径 | bool: 成功 | 从文件重新加载 |
| `Save([filename])` | `filename`(string,可选): 文件路径 | bool: 成功 | 保存配置到文件 |
| `GetTable()` | 无 | table: 配置表 | 获取配置表（键值对） |
| `GetStatus()` | 无 | table: 状态信息表 | 获取配置管理器状态 |
| `ClearModified()` | 无 | bool: 成功 | 清除修改标志 |
| `LoadDefault()` | 无 | bool: 成功 | 加载默认配置 |
| `SaveDefault()` | 无 | bool: 成功 | 保存为默认配置 |

## 六、**传感器类**
## **激光雷达传感器类**

### **Lidar** (激光雷达传感器)
| 函数 | 参数 | 返回值 | 说明 |
|------|------|--------|------|
| `GetPoints()` | 无 | table 或 nil: 点云数据 | 获取所有雷达数据点，每个点包含角度、距离和类型 |
| `SetAngleThreshold(threshold)` | `threshold`(float): 角度阈值(度) | bool: 设置成功 | 设置角度检查阈值，用于点类型分类 |
| `GetAngleThreshold()` | 无 | float: 角度阈值 | 获取当前角度检查阈值 |
| `GetType()` | 无 | int: 雷达类型枚举值 | 获取雷达类型（使用常量比较） |
| `Reset()` | 无 | bool: 成功 | 重置雷达状态 |
| `GetPointCount()` | 无 | int: 点数量 | 获取数据点数量，无数据时返回0 |
| `GetDirectionPoints(direction)` | `direction`(int): 方向枚举值 | table 或 nil: 指定方向的数据点 | 获取特定方向的数据点 |

### 常量
- **雷达类型常量**：
  - `TYPE_YDLIDAR_X2`: YDLidar X2 类型
  - `TYPE_N10`: N10 类型
  - `TYPE_N10P`: N10P 类型
  - `TYPE_UNKNOWN`: 未知类型

- **点类型常量**：
  - `POINT_FORWARD`: 前方点
  - `POINT_RIGHT`: 右方点
  - `POINT_LEFT`: 左方点
  - `POINT_BACK`: 后方点

- **其他常量**：
  - `DEFAULT_ANGLE_THRESHOLD`: 默认角度阈值 (30度)

### 说明
- GetPoints() 返回的表结构
```lua
{
    count = 点数,          -- 整型
    lidarType = 雷达类型枚举值, -- 整型
    [1] = {                -- 第一个点（Lua索引从1开始）
        angle = 角度值,      -- 浮点型，单位：度
        distance = 距离值,   -- 浮点型，单位：毫米
        type = 点类型枚举值  -- 整型
    },
    [2] = { ... },         -- 第二个点
    ...
}
```

- GetDirectionPoints(direction) 返回的表结构
```lua
{
    count = 点数,          -- 整型
    lidarType = 雷达类型枚举值, -- 整型
    [1] = {                -- 第一个点（Lua索引从1开始）
        angle = 角度值,      -- 浮点型，单位：度
        distance = 距离值,   -- 浮点型，单位：毫米
    },
    [2] = { ... },         -- 第二个点
    ...
}
```

## 七、**其他**
### **Cmd库** (命令系统)
包含三个子模块：`StringCmd`、`HexCmd`、`CmdData`

#### **StringCmd模块：**
| 函数 | 参数 | 返回值 | 描述 |
|------|------|--------|------|
| `Read()` | 无 | (表或nil) | 读取字符串命令缓冲区内容（自动类型识别），成功返回数组表 `[端口, 命令名, 参数1, 参数2, ...]`，失败返回`nil` |
| `Check()` | 无 | (布尔值) | 检查字符串命令缓冲区是否有待处理命令，`true`表示有待处理命令 |
| `Clear()` | 无 | (布尔值) | 清除字符串命令缓冲区，`true`表示清除成功 |
| `ReadWithTypes()` | 无 | (表或nil) | 读取字符串命令并返回参数类型信息，返回表 `[端口, 命令名, 参数值表, 参数类型表]` |
| `Send(comX, command, [params...])` | `comX` (整数)：串口号<br>`command` (字符串)：命令名<br>`params` (可变参数)：命令参数（字符串、数字或布尔值） | (布尔值, 字符串) | 发送字符串命令，`true`表示发送成功，失败时还会返回错误信息字符串 |

##### 常量：
- `StringCmd.VARIABLE_PARAMS` - 字符串命令支持可变参数
- `StringCmd.MAX_PARAMS` - 最大参数数量
- `StringCmd.MAX_NAME_LENGTH` - 命令名最大长度

##### **Read() 函数返回表结构**
```lua
{
    [1] = 端口号,           -- 整数 (uint8_t)
    [2] = 命令名,           -- 字符串
    [3] = 参数1值,          -- 自动类型识别（布尔/整数/浮点数/字符串）
    [4] = 参数2值,          -- 自动类型识别
    ...
    [2+参数个数] = 参数N值   -- 自动类型识别
}
```

##### **ReadWithTypes() 函数返回表结构**
```lua
{
    [1] = 端口号,           -- 整数
    [2] = 命令名,           -- 字符串
    [3] = {                 -- 参数值表（子表）
        [1] = 参数1值,
        [2] = 参数2值,
        ...
        [n] = 参数n值
    },
    [4] = {                 -- 参数类型表（子表）
        [1] = "类型字符串1",  -- "boolean"/"integer"/"number"/"string"
        [2] = "类型字符串2",
        ...
        [n] = "类型字符串n"
    }
}
```

**示例**：
```lua
-- 接收到的命令: @setSpeed 100 true 12.5
local cmd = StringCmd.Read()
-- cmd 结构:
-- [1] = 1 (端口号)
-- [2] = "setSpeed" (命令名)
-- [3] = 100 (整数参数)
-- [4] = true (布尔参数)
-- [5] = 12.5 (浮点数参数)

-- 带类型的版本
local cmdWithTypes = StringCmd.ReadWithTypes()
-- cmdWithTypes 结构:
-- [1] = 1 (端口号)
-- [2] = "setSpeed" (命令名)
-- [3] = {100, true, 12.5} (参数值表)
-- [4] = {"integer", "boolean", "number"} (参数类型表)
```

#### **HexCmd模块：**
| 函数 | 参数 | 返回值 | 描述 |
|------|------|--------|------|
| `Read()` | 无 | (表或nil) | 读取HEX命令缓冲区内容，成功返回数组表 `[端口, 命令ID, 功能ID, 字节1, 字节2, ...]`，失败返回`nil` |
| `Check()` | 无 | (布尔值) | 检查HEX命令缓冲区是否有待处理命令，`true`表示有待处理命令 |
| `Clear()` | 无 | (布尔值) | 清除HEX命令缓冲区，`true`表示清除成功 |
| `Send(comX, commandId, funcId, [data_table])` | `comX` (整数)：串口号<br>`commandId` (整数)：命令ID<br>`funcId` (整数)：功能ID<br>`data_table` (表，可选)：数据表，包含整数字节值 | (布尔值) | 发送HEX命令，`true`表示发送成功 |

##### **Read() 函数返回表结构**
```lua
{
    [1] = 端口号,           -- 整数 (uint8_t)
    [2] = 命令ID,           -- 整数 (uint8_t)
    [3] = 功能ID,           -- 整数 (uint8_t)
    [4] = 数据字节1,        -- 整数 (0-255)
    [5] = 数据字节2,        -- 整数 (0-255)
    ...
    [3+数据长度] = 数据字节N -- 整数 (0-255)
}
```

**示例**：
```lua
-- 接收到的HEX命令: 端口1, 命令ID 0x01, 功能ID 0x02, 数据 {0x03, 0x04, 0x05}
local hexCmd = HexCmd.Read()
-- hexCmd 结构:
-- [1] = 1 (端口号)
-- [2] = 1 (命令ID)
-- [3] = 2 (功能ID)
-- [4] = 3 (数据字节1)
-- [5] = 4 (数据字节2)
-- [6] = 5 (数据字节3)
```

#### **CmdData模块：**

| 函数 | 参数 | 返回值 | 描述 |
|------|------|--------|------|
| `Set(offset, data_string)` | `offset` (整数)：偏移量（0~CUSTOM_DATA_MAX_LENGTH-1）<br>`data_string` (字符串)：要设置的数据 | (布尔值, 整数) | 第一个值表示成功，第二个值返回当前最大长度 |
| `Clear([offset, length])` | 无参数：清空全部数据<br>`offset`, `length` (整数)：清空指定偏移量的指定长度数据 | (布尔值) | `true`表示成功 |
| `GetInfo()` | 无 | (表) | 获取自定义数据包信息，包含`maxLength`, `actualLength`, `bufferSize`字段的表 |
| `Read([offset, length])` | `offset` (整数，可选)：起始偏移量，默认为0<br>`length` (整数，可选)：读取长度，默认为实际数据长度 | (字符串或nil) | 成功返回数据字符串，失败返回`nil`和错误信息 |

##### 常量：
- `CmdData.MAX_LENGTH` - 自定义数据包最大长度

##### **GetInfo() 函数返回表结构**
```lua
{
    maxLength = 最大长度,      -- 整数 (当前数据包最大长度)
    actualLength = 实际长度,    -- 整数 (实际数据长度)
    bufferSize = 缓冲区大小     -- 整数 (CUSTOM_DATA_MAX_LENGTH)
}
```

## **App库** (应用程序控制)

| 函数 | 参数 | 返回值 | 描述 |
|------|------|--------|------|
| `OK()` | 无 | (布尔值) | 检查程序是否应该继续运行，如果用户按下MODE键返回`false`，否则返回`true`，期间可短时释放程序给系统调度 |
| `Wait(delayMs)` | `delayMs` (整数)：延时毫秒数 | (布尔值) | 非阻塞延时，可释放程序给系统调度，期间可以被打断（按MODE键会触发错误退出脚本） |
| `ImportLib(module_name)` | `module_name` (字符串)：模块名 | (布尔值, 字符串) | 导入模块到全局环境，第一个值表示成功，失败时第二个值为错误信息 |
| `ImportTable(module_name)` | `module_name` (字符串)：模块名 | (表或nil, 字符串) | 导入模块并返回模块表，成功返回模块表，失败返回nil和错误信息 |

---

## **重要编程建议：**

### 1. **系统调度**
```lua
-- 长时间循环中必须加入延时
for i = 1, 1000 do
    -- 执行任务
    App.Wait(1)  -- 让出CPU，保证其他任务执行
end
```

### 2. **错误处理**
```lua
-- 检查函数返回值
local success, err = UART.GetString(UART.COM1)
if not success then
    print("错误:", err)
end
```

### 3. **单位一致性**
```lua
-- Math库使用角度制
local angle = 90  -- 90度
local sin_val = Math.Sin(angle)

-- IMU库返回角度制
local roll, pitch, yaw = IMU.GetEulerAngle()  -- 单位：度

-- Car库速度单位明确
Car.Control(0.5, 30)  -- 0.5m/s前进，30deg/s右转
```

### 4. **颜色使用**
```lua
-- 使用预定义颜色常量
GUI.Clear(GUI.COLOR_BLACK)

-- 或自定义RGB565颜色
local red = 0xF800    -- 红色：R=31, G=0, B=0
local green = 0x07E0  -- 绿色：R=0, G=63, B=0
local blue = 0x001F   -- 蓝色：R=0, G=0, B=31
```

---

## **完整示例程序：**

```lua
-- 示例：小车遥控与数据显示程序

-- 导入模块（如果需要）
App.ImportLib("utils.tools")

-- 初始化变量
local last_key_time = 0
local car_speed = 0
local car_turn = 0

-- 清屏
GUI.Clear(GUI.COLOR_BLACK)

-- 主循环
while App.OK() do
    -- 1. 按键处理
    if Key.IsClicked(Key.ENTER) then
        Car.SetRemoteMode()
        car_speed = 0.5
        car_turn = 0
        last_key_time = os.time()
    end
    
    if Key.IsClicked(Key.UP) then
        car_speed = car_speed + 0.1
    end
    
    if Key.IsClicked(Key.DOWN) then
        car_speed = car_speed - 0.1
    end
    
    if Key.IsLongPressed(Key.ENTER) then
        Car.SetStopMode()
        car_speed = 0
        car_turn = 0
    end
    
    -- 2. 控制小车
    Car.Control(car_speed, car_turn)
    
    -- 3. 显示信息
    -- 清空显示区域
    GUI.Fill(0, 0, GUI.WIDTH, 100, GUI.COLOR_BLACK)
    
    -- 显示小车状态
    GUI.ShowString(10, 10, "小车状态", GUI.COLOR_WHITE, GUI.COLOR_BLACK)
    GUI.ShowString(10, 30, string.format("速度: %.2f m/s", car_speed), GUI.COLOR_GREEN, GUI.COLOR_BLACK)
    
    -- 获取电池电压
    local voltage = Car.GetVoltage()
    GUI.ShowString(10, 50, string.format("电压: %.2f V", voltage), 
                   voltage > 3.5 and GUI.COLOR_GREEN or GUI.COLOR_RED, 
                   GUI.COLOR_BLACK)
    
    -- 4. 获取IMU数据
    local roll, pitch, yaw = IMU.GetEulerAngle()
    GUI.ShowString(10, 70, string.format("姿态: R%.1f P%.1f Y%.1f", roll, pitch, yaw), 
                   GUI.COLOR_CYAN, GUI.COLOR_BLACK)
    
    -- 5. 系统调度
    App.Wait(50)  -- 50ms延时，让出CPU
    
    -- 6. 超时停止
    if os.time() - last_key_time > 10 then  -- 10秒无操作自动停止
        Car.SetStopMode()
        car_speed = 0
    end
end
```
