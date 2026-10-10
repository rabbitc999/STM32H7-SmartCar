// HexFrame.cs
namespace SerialControlApp.Protocol
{
    /// <summary>
    /// 表示一个完整解析的HEX协议数据帧
    /// </summary>
    public class HexFrame
    {
        /// <summary>
        /// 命令ID
        /// </summary>
        public byte CommandId { get; set; }

        /// <summary>
        /// 功能ID
        /// </summary>
        public byte FunctionId { get; set; }

        public ulong TimestampMs { get; set; }

        /// <summary>
        /// 数据有效载荷
        /// </summary>
        public byte[] Data { get; set; } = Array.Empty<byte>();
    }
}
