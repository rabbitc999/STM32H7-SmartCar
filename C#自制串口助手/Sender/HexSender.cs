using SerialControlApp.Protocol;
using SerialControlApp.Serial;
using System;
using System.Collections;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace SerialControlApp.Sender
{
    public class HexSender : SerialSender
    {
        /// <summary>
        /// 发送Hex数据（使用新的CRC32和2字节长度协议）
        /// </summary>
        public override void Send(byte[] data)
        {
            if (!IsConnected || data == null || data.Length < 1) return;

            try
            {
                byte commandId = data[0];
                byte[] payload = new byte[data.Length - 1];
                Array.Copy(data, 1, payload, 0, payload.Length);
                
                // 使用一个默认的功能ID，或者提供另一个Send重载
                Send(commandId, 0x00, payload); 
            }
            catch (Exception ex)
            {
                OnError($"发送Hex数据失败: {ex.Message}");
            }
        }

        /// <summary>
        /// 发送带指定命令ID和功能ID的Hex数据
        /// </summary>
        public void Send(byte commandId, byte functionId, byte[] payload)
        {
            if (!IsConnected) return;

            try
            {
                ushort payloadLen = (ushort)payload.Length;
                int totalFrameSize = 2 + 1 + 1 + 2 + payloadLen + 4 + 2;
                byte[] frame = new byte[totalFrameSize];
                int idx = 0;

                // 帧头
                frame[idx++] = 0x55;
                frame[idx++] = 0xAA;

                // 命令和功能ID
                frame[idx++] = commandId;
                frame[idx++] = functionId;

                // 数据长度 (大端序)
                frame[idx++] = (byte)(payloadLen >> 8);
                frame[idx++] = (byte)(payloadLen & 0xFF);

                // 数据
                if (payloadLen > 0)
                {
                    Array.Copy(payload, 0, frame, idx, payloadLen);
                    idx += payloadLen;
                }

                // 计算CRC32：从命令ID到数据结束
                ulong crc = Crc32.Compute(frame, 2, 1 + 1 + 2 + payloadLen);

                // CRC32 (大端序)
                frame[idx++] = (byte)(crc >> 24);
                frame[idx++] = (byte)(crc >> 16);
                frame[idx++] = (byte)(crc >> 8);
                frame[idx++] = (byte)(crc & 0xFF);

                // 帧尾
                frame[idx++] = 0xFF;
                frame[idx++] = 0xFE;

                SerialPort.Write(frame, 0, frame.Length);
            }
            catch (Exception ex)
            {
                OnError($"发送Hex数据失败: {ex.Message}");
            }
        }

        /// <summary>
        /// 发送Hex字符串（如 "55 AA 01 00"）
        /// </summary>
        public override void Send(string data)
        {
            try
            {
                byte[] bytes = data.Split(new[] { ' ', '-', ':' }, StringSplitOptions.RemoveEmptyEntries)
                                  .Select(hex => Convert.ToByte(hex, 16))
                                  .ToArray();
                Send(bytes);
            }
            catch (Exception ex)
            {
                OnError($"Hex字符串格式错误: {ex.Message}");
            }
        }

        /// <summary>
        /// 发送带指定命令ID的Hex数据
        /// </summary>
        public void SendHex(byte commandId, byte[] data)
        {
            if (!IsConnected) return;

            Send([commandId, .. data]);
        }
    }
}
