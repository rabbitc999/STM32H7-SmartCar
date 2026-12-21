using System.Text;
using Timer = System.Timers.Timer; // 指定使用WinForms的Timer

namespace SerialControlApp
{
    public partial class MainForm : Form
    {
        private Dictionary<Button, Timer> buttonTimers = new Dictionary<Button, Timer>(); // 按钮长按计时器
        private bool isLongPress = false; // 长按标志
        private Button currentPressedButton = null; // 当前按下的按钮

        /// <summary>
        /// 窗体构造函数，注册扩展编码支持并初始化组件、控件、串口与按钮计时器
        /// </summary>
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
        /// <summary>
        /// 全局鼠标释放事件处理：左键释放时停止当前按钮的长按计时器
        /// </summary>
        /// <param name="sender">事件发送者</param>
        /// <param name="e">鼠标事件参数</param>
        private void MainForm_MouseUp(object sender, MouseEventArgs e)
        {
            if (e.Button == MouseButtons.Left && currentPressedButton != null)
            {
                StopButtonTimer(currentPressedButton); // 停止按钮计时器
            }
        }

        // 按钮按下事件处理
        /// <summary>
        /// 按钮按下事件处理：记录当前按钮，检测 Shift 长按标记，发送按键命令并启动计时器
        /// </summary>
        /// <param name="sender">事件发送者，即被按下的按钮</param>
        /// <param name="e">鼠标事件参数</param>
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
        /// <summary>
        /// 按钮释放事件处理：左键释放时停止对应按钮的长按计时器
        /// </summary>
        /// <param name="sender">事件发送者，即被释放的按钮</param>
        /// <param name="e">鼠标事件参数</param>
        private void Button_MouseUp(object sender, MouseEventArgs e)
        {
            if (e.Button == MouseButtons.Left)
            {
                StopButtonTimer((Button)sender); // 停止计时器
            }
        }

        // 停止按钮计时器
        /// <summary>
        /// 停止指定按钮的长按计时器，并清空当前按下的按钮记录
        /// </summary>
        /// <param name="btn">需要停止计时器的按钮</param>
        private void StopButtonTimer(Button btn)
        {
            if (buttonTimers.ContainsKey(btn) && buttonTimers[btn].Enabled)
            {
                buttonTimers[btn].Stop(); // 停止计时器
                currentPressedButton = null; // 清空当前按钮
            }
        }

        // 发送按键命令
        /// <summary>
        /// 根据按钮标识构建并发送按键命令，支持长按与长按重复两种模式
        /// </summary>
        /// <param name="btn">触发命令的按钮，其 Tag 保存按键标识</param>
        /// <param name="repeat">是否为长按计时器触发的重复发送</param>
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