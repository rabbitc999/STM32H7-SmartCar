using SerialControlApp.Sender;
using SerialControlApp.Serial;
using System.IO.Ports;
using System.Management;
using System.Runtime.CompilerServices;
using System.Text;
using static System.Windows.Forms.VisualStyles.VisualStyleElement.StartPanel;

namespace SerialControlApp
{
    public partial class MainForm
    {
        #region 普通串口助手
        private SerialPort serialPort = new SerialPort(); // 串口对象
        private CommandSender commandSender = new CommandSender(Encoding.UTF8);

        // 刷新可用串口列表
        /// <summary>
        /// 刷新可用串口列表，并尽量恢复此前选中的串口项
        /// </summary>
        private void RefreshPorts()
        {
            string currentPort = cmbPort.Text; // 保存当前选择的串口
            cmbPort.Items.Clear(); // 清空列表
            var portList = SerialTool.GetAvailablePorts();

            // 添加到下拉框
            foreach (var port in portList)
            {
                cmbPort.Items.Add($"{port.SerialNumber}: {port.PortName}");
            }

            // 恢复之前选择的串口
            if (!string.IsNullOrEmpty(currentPort) && cmbPort.Items.Contains(currentPort))
            {
                cmbPort.SelectedItem = currentPort;
            }
            else if (cmbPort.Items.Count > 0)
            {
                cmbPort.SelectedIndex = 0; // 默认选择第一个
            }
        }

        // 切换串口状态（打开/关闭）
        /// <summary>
        /// 切换串口连接状态：已连接时关闭串口，未连接时按当前串口与波特率打开
        /// </summary>
        private void TogglePort()
        {
            if (commandSender.IsConnected)
            {
                MessageBox.Show($"串口已关闭", "成功", MessageBoxButtons.OK, MessageBoxIcon.Information);
                new TaskFactory().StartNew(commandSender.Disconnect).Wait(1000); // 关闭串口
                btnOpenPort.Text = "打开串口";
            }
            else if (commandSender.Connect(cmbPort.Text.Split(":")[0].Trim(), int.Parse(cmbBaudRate.Text)))
            {
                MessageBox.Show($"串口已打开", "成功", MessageBoxButtons.OK, MessageBoxIcon.Information);
                btnOpenPort.Text = "关闭串口";
            }
            else
            {
                MessageBox.Show("打开串口失败", "错误", MessageBoxButtons.OK, MessageBoxIcon.Error);
            }
        }

        // 发送文本数据
        /// <summary>
        /// 检查串口连接状态后发送文本数据，未连接时弹出错误提示
        /// </summary>
        /// <param name="text">待发送的文本或命令内容</param>
        /// <param name="isTextInput">是否来自文本输入框</param>
        private void SendText(string text, bool isTextInput)
        {
            // 检查串口状态
            if (!commandSender.IsConnected)
            {
                MessageBox.Show("串口未连接", "错误", MessageBoxButtons.OK, MessageBoxIcon.Error);
                return;
            }

            commandSender.Send(text);
        }

        #endregion
    }
}
