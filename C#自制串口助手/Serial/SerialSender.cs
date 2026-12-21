using System;
using System.Collections.Generic;
using System.IO.Ports;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace SerialControlApp.Serial
{
    public abstract class SerialSender : IDisposable
    {
        protected SerialPort SerialPort;
        protected bool IsIntervalConnected = false;

        // 事件定义
        public event Action<byte[]> DataReceived;
        public event Action<string> ErrorOccurred;
        public event Action<bool> ConnectionStatusChanged;

        // 属性
        public string? PortName => SerialPort?.PortName;
        public int BaudRate => SerialPort?.BaudRate ?? 0;
        public bool IsConnected => IsIntervalConnected && (SerialPort?.IsOpen ?? false);

        /// <summary>
        /// 保护构造函数，创建串口对象并注册数据接收与错误事件回调，供派生类复用
        /// </summary>
        protected SerialSender()
        {
            SerialPort = new SerialPort();
            SerialPort.DataReceived += OnDataReceived;
            SerialPort.ErrorReceived += OnErrorReceived;
        }

        /// <summary>
        /// 连接串口
        /// </summary>
        public virtual bool Connect(string portName, int baudRate = 115200,
            Parity parity = Parity.None, int dataBits = 8, StopBits stopBits = StopBits.One)
        {
            try
            {
                if (IsIntervalConnected) Disconnect();

                SerialPort.PortName = portName;
                SerialPort.BaudRate = baudRate;
                SerialPort.Parity = parity;
                SerialPort.DataBits = dataBits;
                SerialPort.StopBits = stopBits;
                SerialPort.Handshake = Handshake.None;
                SerialPort.ReadTimeout = 1000;
                SerialPort.WriteTimeout = 1000;

                SerialPort.Open();
                IsIntervalConnected = true;

                ConnectionStatusChanged?.Invoke(true);
                return true;
            }
            catch (Exception ex)
            {
                ErrorOccurred?.Invoke($"连接串口失败: {ex.Message}");
                return false;
            }
        }

        /// <summary>
        /// 断开连接
        /// </summary>
        public virtual void Disconnect()
        {
            try
            {
                if (SerialPort?.IsOpen == true)
                {
                    SerialPort.Close();
                }
                IsIntervalConnected = false;
                ConnectionStatusChanged?.Invoke(false);
            }
            catch (Exception ex)
            {
                ErrorOccurred?.Invoke($"断开连接失败: {ex.Message}");
            }
        }

        /// <summary>
        /// 发送字节数组
        /// </summary>
        public abstract void Send(byte[] data);

        /// <summary>
        /// 发送字符串
        /// </summary>
        public abstract void Send(string data);

        /// <summary>
        /// 错误回调方法
        /// </summary>
        protected virtual void OnError(string errorMessage)
        {
            ErrorOccurred?.Invoke(errorMessage);
        }

        /// <summary>
        /// 数据接收事件处理
        /// </summary>
        protected virtual void OnDataReceived(object sender, SerialDataReceivedEventArgs e)
        {
            try
            {
                if (SerialPort.BytesToRead > 0)
                {
                    byte[] buffer = new byte[SerialPort.BytesToRead];
                    int bytesRead = SerialPort.Read(buffer, 0, buffer.Length);

                    if (bytesRead > 0)
                    {
                        byte[] receivedData = new byte[bytesRead];
                        Array.Copy(buffer, receivedData, bytesRead);
                        DataReceived?.Invoke(receivedData);
                    }
                }
            }
            catch (Exception ex)
            {
                ErrorOccurred?.Invoke($"数据接收错误: {ex.Message}");
            }
        }

        /// <summary>
        /// 错误处理
        /// </summary>
        protected virtual void OnErrorReceived(object sender, SerialErrorReceivedEventArgs e)
        {
            ErrorOccurred?.Invoke($"串口错误: {e.EventType}");
        }

        /// <summary>
        /// 释放空间
        /// </summary>
        public virtual void Dispose()
        {
            Disconnect();
            SerialPort?.Dispose();
        }
    }
}
