using System.Text;
using Timer = System.Timers.Timer; // 指定使用WinForms的Timer

namespace SerialControlApp
{
    public partial class MainForm : Form
    {
        private Dictionary<Button, Timer> buttonTimers = new Dictionary<Button, Timer>(); // 按钮长按计时器
        private bool isLongPress = false; // 长按标志
        private Button currentPressedButton = null; // 当前按下的按钮

        public MainForm()
        {
            // 注册扩展编码支持
            Encoding.RegisterProvider(CodePagesEncodingProvider.Instance);
            InitializeComponent(); // 初始化窗体组件
            InitializeControls(); // 初始化控件设置
            InitializeSerialPort(); // 初始化串口配置
            InitializeButtonTimers(); // 初始化按钮计时器
        }

        #region 事件处理与交互

        // 全局鼠标释放事件处理
        private void MainForm_MouseUp(object sender, MouseEventArgs e)
        {
            if (e.Button == MouseButtons.Left && currentPressedButton != null)
            {
                StopButtonTimer(currentPressedButton); // 停止按钮计时器
            }
        }

        // 按钮按下事件处理
        private void Button_MouseDown(object sender, MouseEventArgs e)
        {
            if (e.Button == MouseButtons.Left)
            {
                currentPressedButton = (Button)sender; // 记录当前按钮
                isLongPress = (ModifierKeys & Keys.Shift) == Keys.Shift; // 检测Shift长按
                SendKeyCommand(currentPressedButton, false); // 发送按键命令
                buttonTimers[currentPressedButton].Start(); // 启动计时器
            }
        }

        // 按钮释放事件处理
        private void Button_MouseUp(object sender, MouseEventArgs e)
        {
            if (e.Button == MouseButtons.Left)
            {
                StopButtonTimer((Button)sender); // 停止计时器
            }
        }

        // 停止按钮计时器
        private void StopButtonTimer(Button btn)
        {
            if (buttonTimers.ContainsKey(btn) && buttonTimers[btn].Enabled)
            {
                buttonTimers[btn].Stop(); // 停止计时器
                currentPressedButton = null; // 清空当前按钮
            }
        }

        // 发送按键命令
        private void SendKeyCommand(Button btn, bool repeat)
        {
            string keyName = btn.Tag.ToString().ToLower(); // 获取按钮标识
            if (!repeat)
            {
                // 构建命令字符串
                string command = isLongPress ? $"key {keyName} long" : $"key {keyName}";
                SendText(command, false); // 发送命令
            }
            if (isLongPress)
            {
                SendText($"key {keyName} repeat", false); // 长按重复发送
                return;
            }
        }

        #endregion
    }
}