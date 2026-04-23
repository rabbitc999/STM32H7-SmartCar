namespace SerialControlApp.Serial
{
    /// <summary>
    /// 端口信息
    /// </summary>
    public class SerialDetail
    {
        public string PortName { get; internal set; }
        public string SerialNumber { get; private set; }

        public SerialDetail(string portName, string serialNumber)
        {
            this.PortName = portName;
            this.SerialNumber = serialNumber;
        }
    }
}
