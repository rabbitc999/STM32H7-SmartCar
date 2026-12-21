using SerialControlApp.Serial;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace SerialControlApp.Sender
{
    public class CommandSender : SerialSender
    {
        private readonly Encoding CurrentEncoding;

        /// <summary>
        /// 构造函数，指定命令文本编码，未指定时默认使用 UTF-8
        /// </summary>
        /// <param name="encoding">命令文本编码，为 null 时使用 UTF-8</param>
        public CommandSender(Encoding encoding = null)
        {
            CurrentEncoding = encoding ?? Encoding.UTF8;
        }

        /// <summary>
        /// 发送命令（自动添加命令帧头@和帧尾\r\n）
        /// </summary>
        public override void Send(byte[] data)
        {
            if (!IsConnected) return;

            try
            {
                // 命令格式: @ + 数据 + \r\n
                byte[] frame = new byte[data.Length + 3];
                frame[0] = (byte)'@';
                Array.Copy(data, 0, frame, 1, data.Length);
                frame[data.Length + 1] = (byte)'\r';
                frame[data.Length + 2] = (byte)'\n';

                SerialPort.Write(frame, 0, frame.Length);
            }
            catch (Exception ex)
            {
                OnError($"发送命令失败: {ex.Message}");
            }
        }

        /// <summary>
        /// 发送命令字符串
        /// </summary>
        public override void Send(string data)
        {
            byte[] bytes = CurrentEncoding.GetBytes(data);
            Send(bytes);
        }

        /// <summary>
        /// 发送带参数的命令
        /// </summary>
        public void SendCommand(string command, params object[] args)
        {
            string formattedCommand = args.Length > 0 ?
                string.Format(command, args) : command;
            Send(formattedCommand);
        }
    }
}
