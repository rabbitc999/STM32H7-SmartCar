using System;
using System.Collections.Generic;
using System.IO.Ports;
using System.Linq;
using System.Management;
using System.Text;
using System.Threading.Tasks;

namespace SerialControlApp.Serial
{
    public static class SerialTool
    {
        /// <summary>
        /// 获取所有可用串口
        /// </summary>
        public static SerialDetail[] GetAvailablePorts()
        {
            var portList = new List<SerialDetail>();

            // 使用WMI查询串口设备信息
            using (var searcher = new ManagementObjectSearcher("SELECT * FROM Win32_PnPEntity WHERE Name LIKE '%(COM%'"))
            {
                var ports = SerialPort.GetPortNames(); // 获取所有串口名称

                // 初始化端口列表
                foreach (string port in ports)
                {
                    portList.Add(new SerialDetail(port, port));
                }

                var hardInfos = searcher.Get();

                // 关联设备名称
                foreach (var hardInfo in hardInfos)
                {
                    try
                    {
                        if (hardInfo.Properties["Name"].Value != null)
                        {
                            string deviceName = hardInfo.Properties["Name"].Value.ToString();
                            int startIndex = deviceName.IndexOf("(");
                            int endIndex = deviceName.IndexOf(")");
                            string key = deviceName.Substring(startIndex + 1, endIndex - startIndex - 1);
                            string name = deviceName.Substring(0, startIndex - 1);

                            // 匹配端口并更新名称
                            foreach (var port in portList)
                            {
                                if (key.Contains(port.SerialNumber))
                                {
                                    port.PortName = name;
                                }
                            }
                        }
                    }
                    catch { /* 忽略错误 */ }
                }
            }

            return portList.ToArray();
        }

        /// <summary>
        /// 测试串口连接
        /// </summary>
        public static bool TestPort(string portName, int baudRate = 115200)
        {
            try
            {
                using (var port = new SerialPort(portName, baudRate))
                {
                    port.Open();
                    return port.IsOpen;
                }
            }
            catch
            {
                return false;
            }
        }

        /// <summary>
        /// 创建并连接串口发送器
        /// </summary>
        public static T CreateSender<T>(string portName, int baudRate = 115200,
            Parity parity = Parity.None, int dataBits = 8, StopBits stopBits = StopBits.One) where T : SerialSender, new()
        {
            var sender = new T();
            bool connected = sender.Connect(portName, baudRate, parity, dataBits, stopBits);

            if (!connected)
            {
                sender.Dispose();
                throw new InvalidOperationException($"无法连接到串口 {portName}");
            }

            return sender;
        }

        /// <summary>
        /// 字节数组转十六进制字符串
        /// </summary>
        public static string BytesToHexString(byte[] bytes, string separator = " ")
        {
            return bytes != null ? BitConverter.ToString(bytes).Replace("-", separator) : string.Empty;
        }

        /// <summary>
        /// 十六进制字符串转字节数组
        /// </summary>
        public static byte[] HexStringToBytes(string hexString)
        {
            if (string.IsNullOrEmpty(hexString))
                return new byte[0];

            hexString = hexString.Replace(" ", "").Replace("-", "").Replace(":", "");

            if (hexString.Length % 2 != 0)
                throw new ArgumentException("Hex字符串长度必须为偶数");

            byte[] bytes = new byte[hexString.Length / 2];
            for (int i = 0; i < bytes.Length; i++)
            {
                bytes[i] = Convert.ToByte(hexString.Substring(i * 2, 2), 16);
            }

            return bytes;
        }
    }
}
