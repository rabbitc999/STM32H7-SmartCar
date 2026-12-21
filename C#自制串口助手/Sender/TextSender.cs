using SerialControlApp.Serial;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace SerialControlApp.Sender
{
    public class TextSender : SerialSender
    {
        private readonly Encoding CurrentEncoding;

        /// <summary>
        /// 构造函数，指定文本编码，未指定时默认使用 UTF-8
        /// </summary>
        /// <param name="encoding">文本编码，为 null 时使用 UTF-8</param>
        public TextSender(Encoding encoding = null)
        {
            CurrentEncoding = encoding ?? Encoding.UTF8;
        }

        /// <summary>
        /// 发送文本数据（自动添加文本帧头#和帧尾$#）
        /// </summary>
        public override void Send(byte[] data)
        {
            if (!IsConnected) return;

            try
            {
                // 文本格式: # + 数据 + $#
                byte[] frame = new byte[data.Length + 4];
                frame[0] = (byte)'#';
                Array.Copy(data, 0, frame, 1, data.Length);
                frame[data.Length + 1] = (byte)'$';
                frame[data.Length + 2] = (byte)'#';
                frame[data.Length + 3] = (byte)'\n';

                SerialPort.Write(frame, 0, frame.Length);
            }
            catch (Exception ex)
            {
                OnError($"发送文本失败: {ex.Message}");
            }
        }

        /// <summary>
        /// 发送文本字符串
        /// </summary>
        public override void Send(string data)
        {
            byte[] bytes = CurrentEncoding.GetBytes(data);
            Send(bytes);
        }

        /// <summary>
        /// 格式化发送文本
        /// </summary>
        public void SendText(string format, params object[] args)
        {
            string text = args.Length > 0 ?
                string.Format(format, args) : format;
            Send(text);
        }
    }
}
