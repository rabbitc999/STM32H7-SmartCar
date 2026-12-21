using Timer = System.Timers.Timer; // 指定使用WinForms的Timer

namespace SerialControlApp
{
    public partial class MainForm
    {
        /// <summary>
        /// 初始化界面控件：刷新串口列表、填充波特率下拉框，并绑定蜂鸣器、LED、舵机等按钮的点击事件
        /// </summary>
        private void InitializeControls()
        {
            // 串口设置初始化
            RefreshPorts(); // 刷新可用串口
            // 添加常用波特率
            cmbBaudRate.Items.AddRange([9600, 19200, 38400, 57600, 115200]);
            if (cmbBaudRate.Items.Count > 0) cmbBaudRate.SelectedIndex = 4; // 默认115200

            // 蜂鸣器控制按钮事件
            btnBeepOn.Click += (s, e) =>
            {
                // 解析输入参数并发送控制命令
                if (int.TryParse(txtOnTime.Text, out int onTime) &&
                    int.TryParse(txtOffTime.Text, out int offTime) &&
                    int.TryParse(txtBeepCount.Text, out int count))
                {
                    SendText($"beep {onTime} {offTime} {count}", false);
                }
                else
                {
                    MessageBox.Show("请输入有效的数值");
                }
            };
            btnBeepOff.Click += (s, e) => SendText("beep off", false);

            // RTC设置按钮事件
            btnSetRtc.Click += (s, e) =>
            {
                // 计算时间戳（UTC+8）
                long timestamp = (long)(dtpRtc.Value - new DateTime(1970, 1, 1)).TotalSeconds - 8 * 60 * 60;
                SendText($"rtc {timestamp}", false);
            };

            // 发送当前时间按钮事件
            btnSendCurrentTime.Click += (s, e) =>
            {
                long timestamp = (long)(DateTime.Now - new DateTime(1970, 1, 1)).TotalSeconds - 8 * 60 * 60;
                SendText($"rtc {timestamp}", false);
            };

            // 方向按钮事件绑定
            btnEnter.MouseDown += Button_MouseDown;
            btnMode.MouseDown += Button_MouseDown;
            btnUp.MouseDown += Button_MouseDown;
            btnDown.MouseDown += Button_MouseDown;
            btnEnter.MouseUp += Button_MouseUp;
            btnMode.MouseUp += Button_MouseUp;
            btnUp.MouseUp += Button_MouseUp;
            btnDown.MouseUp += Button_MouseUp;

            // 串口/蓝牙连接按钮事件
            btnOpenPort.Click += (s, e) => TogglePort(); // 切换串口状态

            // 刷新串口按钮事件
            cmbPort.DropDown += (s, e) => RefreshPorts();

            // 窗体全局鼠标释放事件
            this.MouseUp += MainForm_MouseUp;
        }

        // 初始化串口参数
        /// <summary>
        /// 初始化串口参数，设置读写超时时间为 1000 毫秒
        /// </summary>
        private void InitializeSerialPort()
        {
            serialPort.ReadTimeout = 1000; // 读取超时1秒
            serialPort.WriteTimeout = 1000; // 写入超时1秒
        }

        // 初始化按钮长按计时器
        /// <summary>
        /// 初始化方向按钮的长按计时器，绑定 Tick 事件以实现长按重复发送按键命令
        /// </summary>
        private void InitializeButtonTimers()
        {
            // 为每个方向按钮创建计时器
            buttonTimers[btnEnter] = new Timer { Interval = 50 };
            buttonTimers[btnMode] = new Timer { Interval = 50 };
            buttonTimers[btnUp] = new Timer { Interval = 50 };
            buttonTimers[btnDown] = new Timer { Interval = 50 };

            // 绑定计时器Tick事件
            foreach (var pair in buttonTimers)
            {
                pair.Value.Elapsed += (s, e) => SendKeyCommand(pair.Key, true); // 长按重复发送
                pair.Value.AutoReset = true;
            }
        }
    }
}
