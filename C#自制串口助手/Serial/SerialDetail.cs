namespace SerialControlApp.Serial
{
    /// <summary>
    /// 端口信息
    /// </summary>
    public class SerialDetail
    {
        public string PortName { get; internal set; }
        public string SerialNumber { get; private set; }

        /// <summary>
        /// 构造函数，记录串口名称与对应的设备序列号
        /// </summary>
        /// <param name="portName">串口名称，例如 COM3</param>
        /// <param name="serialNumber">串口设备的序列号</param>
        public SerialDetail(string portName, string serialNumber)
        {
            this.PortName = portName;
            this.SerialNumber = serialNumber;
        }
    }
}
