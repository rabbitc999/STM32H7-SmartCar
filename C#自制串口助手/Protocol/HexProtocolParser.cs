// HexProtocolParser.cs
using System;
using System.Collections.Generic;

namespace SerialControlApp.Protocol
{
    /// <summary>
    /// HEX协议解析器，使用状态机解析数据流
    /// </summary>
    public class HexProtocolParser
    {
        public event Action<HexFrame> FrameReceived;
        public event Action<string> ErrorOccurred;

        private enum ParserState
        {
            Idle, Header1, Header2, CmdId, FuncId, DataLenH, DataLenL,
            Timestamp, Data, Crc1, Crc2, Crc3, Crc4, Footer1, Footer2
        }

        private ParserState _state = ParserState.Idle;
        private byte _cmdId, _funcId;
        private ushort _dataLen;
        private uint _receivedCrc;
        private ulong _timestampMs;
        private int _timestampBytes;
        private byte[]? _dataBuffer;
        private int _dataBytesReceived = 0;

        /// <summary>
        /// 将接收到的原始字节数据送入解析器
        /// </summary>
        public void Parse(byte[] data)
        {
            foreach (var b in data)
            {
                ProcessByte(b);
            }
        }

        /// <summary>
        /// 按状态机逐字节解析 HEX 协议数据帧，依次处理帧头、命令码、长度、负载与校验
        /// </summary>
        /// <param name="b">当前待解析的字节</param>
        private void ProcessByte(byte b)
        {
            switch (_state)
            {
                case ParserState.Idle:
                    if (b == 0x55) _state = ParserState.Header1;
                    break;
                case ParserState.Header1:
                    _state = (b == 0xAA) ? ParserState.CmdId : (b == 0x55 ? ParserState.Header1 : ParserState.Idle);
                    break;
                case ParserState.CmdId:
                    _cmdId = b;
                    _state = ParserState.FuncId;
                    break;
                case ParserState.FuncId:
                    _funcId = b;
                    _state = ParserState.DataLenH;
                    break;
                case ParserState.DataLenH:
                    _dataLen = (ushort)(b << 8);
                    _state = ParserState.DataLenL;
                    break;
                case ParserState.DataLenL:
                    _dataLen |= b;
                    if (_dataLen > 4084)
                    {
                        ErrorOccurred?.Invoke("Payload exceeds 4084 bytes");
                        _state = ParserState.Idle;
                        break;
                    }
                    _dataBuffer = new byte[_dataLen];
                    _dataBytesReceived = 0;
                    _timestampMs = 0;
                    _timestampBytes = 0;
                    _state = ParserState.Timestamp;
                    break;
                case ParserState.Timestamp:
                    _timestampMs = (_timestampMs << 8) | b;
                    if (++_timestampBytes == 8)
                        _state = _dataLen == 0 ? ParserState.Crc1 : ParserState.Data;
                    break;
                case ParserState.Data:
                    _dataBuffer![_dataBytesReceived++] = b;
                    if (_dataBytesReceived >= _dataLen)
                    {
                        _state = ParserState.Crc1;
                    }
                    break;
                case ParserState.Crc1:
                    _receivedCrc = (uint)(b << 24);
                    _state = ParserState.Crc2;
                    break;
                case ParserState.Crc2:
                    _receivedCrc |= (uint)(b << 16);
                    _state = ParserState.Crc3;
                    break;
                case ParserState.Crc3:
                    _receivedCrc |= (uint)(b << 8);
                    _state = ParserState.Crc4;
                    break;
                case ParserState.Crc4:
                    _receivedCrc |= b;
                    // 校验CRC
                    // 注意：CRC计算范围从CmdId到Data结束
                    // 1(cmd) + 1(func) + 2(len) + dataLen
                    int crcCalcLen = 12 + _dataLen;
                    // 这里需要一个临时数组来计算CRC，或者修改Crc32类以支持流式计算
                    // 为了简单，我们构建一个临时数组
                    var tempBuffer = new List<byte> { _cmdId, _funcId, (byte)(_dataLen >> 8), (byte)(_dataLen & 0xFF) };
                    for (int shift = 56; shift >= 0; shift -= 8)
                        tempBuffer.Add((byte)(_timestampMs >> shift));
                    if (_dataLen > 0) tempBuffer.AddRange(_dataBuffer!);

                    ulong calculatedCrc = Crc32.Compute(tempBuffer.ToArray(), 0, crcCalcLen);

                    if (calculatedCrc == _receivedCrc)
                    {
                        _state = ParserState.Footer1;
                    }
                    else
                    {
                        ErrorOccurred?.Invoke($"CRC32 Mismatch. Expected: {calculatedCrc:X8}, Got: {_receivedCrc:X8}");
                        _state = ParserState.Idle;
                    }
                    break;
                case ParserState.Footer1:
                    _state = (b == 0xFF) ? ParserState.Footer2 : ParserState.Idle;
                    break;
                case ParserState.Footer2:
                    if (b == 0xFE)
                    {
                        // 成功接收一帧
                        FrameReceived?.Invoke(new HexFrame
                        {
                            CommandId = _cmdId,
                            FunctionId = _funcId,
                            TimestampMs = _timestampMs,
                            Data = _dataBuffer ?? Array.Empty<byte>()
                        });
                    }
                    // 无论帧尾是否正确，都重置状态机
                    _state = ParserState.Idle;
                    break;
            }
        }
    }
}
