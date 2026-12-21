#include "cmd_file_transfer.h"
#include "cmd_runtime.h"
#include "ff.h"
#include <string.h>
extern "C" uint32_t HAL_GetTick(void);
extern "C" uint64_t Timer_GetTimestampMs(void);

namespace
{
constexpr uint16_t ChunkSize = 512;
constexpr uint32_t TimeoutMs = 30000;
enum Status : uint8_t { Ok, Format, Busy, Session, Offset, Crc, Size, FileSystem };
struct Transfer
{
    FIL file;
    char path[96], temporary[104];
    uint32_t id, nextId, size, offset, crc, expectedCrc, lastTick;
    uint16_t port;
    uint8_t mode; /* 0 idle, 1 upload, 2 download. */
    bool cached;
    uint16_t cachedPort, requestLength, responseLength;
    uint8_t function, request[ChunkSize + 16], response[ChunkSize + 18];
};
Transfer transfer;
/**
 * @brief  从大端字节流读取 32 位无符号整数
 * @param  p 指向 4 字节大端数据的指针
 * @retval 还原得到的 32 位无符号整数
 */
uint32_t read32(const uint8_t *p)
{
    return (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | p[3];
}
/**
 * @brief  将 32 位无符号整数按大端序写入字节流
 * @param  p 目标缓冲区，至少 4 字节
 * @param  value 待写入的 32 位无符号整数
 * @retval 无
 */
void write32(uint8_t *p, uint32_t value)
{
    for (unsigned i = 0; i < 4; i++) { p[i] = uint8_t(value >> (24 - 8 * i)); }
}
/**
 * @brief  按 CRC32（多项式 0xEDB88320）增量更新校验值
 * @param  crc 上一轮校验值，首次通常传 0xFFFFFFFF
 * @param  p 数据缓冲区指针
 * @param  bytes 数据字节数
 * @retval 更新后的校验值
 */
uint32_t crcUpdate(uint32_t crc, const uint8_t *p, size_t bytes)
{
    while (bytes--)
    {
        crc ^= *p++;
        for (unsigned i = 0; i < 8; i++) { crc = (crc >> 1) ^ ((crc & 1) ? 0xEDB88320U : 0); }
    }
    return crc;
}
/**
 * @brief  解析并校验 HEX 文件传输协议中的路径字段
 * 要求以 "0:/" 开头、长度合法、不含非法字符或 "."/".." 目录段。
 * @param  path 输出缓冲区，用于存放解析出的合法路径
 * @param  data 输入数据（路径原始字节）
 * @param  bytes 输入数据长度
 * @retval 1 路径合法；0 路径非法
 */
bool pathRead(char *path, const uint8_t *data, size_t bytes)
{
    if (bytes < 4 || bytes >= 96 || memcmp(data, "0:/", 3)) { return false; }
    for (size_t i = 3; i < bytes; i++)
    {
        if (data[i] < 32 || data[i] > 126 || data[i] == '\\' || data[i] == ':' ||
            data[i] == '*' || data[i] == '?' || data[i] == '"' || data[i] == '<' || data[i] == '>' || data[i] == '|') { return false; }
    }
    memcpy(path, data, bytes); path[bytes] = 0;
    const char *part = path + 3;
    while (*part)
    {
        const char *end = strchr(part, '/');
        size_t length = end ? size_t(end - part) : strlen(part);
        if (length == 0 || (length == 1 && part[0] == '.') || (length == 2 && part[0] == '.' && part[1] == '.') ||
            part[length - 1] == ' ' || part[length - 1] == '.') { return false; }
        if (!end) { return true; }
        part = end + 1;
    }
    return false;
}
/**
 * @brief  通过运行时以 HEX 数据包形式回传文件传输应答
 * @param  port 目标串口端口号
 * @param  function 原始功能码，回复时最高位置 1
 * @param  data 应答数据缓冲区
 * @param  length 应答数据长度
 * @retval 无
 */
void send(uint16_t port, uint8_t function, uint8_t *data, uint16_t length)
{
    CmdHexDataPacket_T response = { 0x12, uint8_t(function | 0x80), data, length, 0 };
    CMD_RuntimeSendHex(port, &response, Timer_GetTimestampMs());
}
/**
 * @brief  释放当前文件传输会话，关闭已打开的文件
 * 上传中断时会保留 .part 临时文件，绝不将其当作完整文件发布。
 * @retval 无
 */
void release(void)
{
    if (transfer.mode) { f_close(&transfer.file); }
    transfer.mode = 0;
}
}

/**
 * @brief  文件传输会话超时轮询，超时则强制释放会话
 * 距最后一次活动超过 30 秒时关闭文件并清除缓存应答，防止会话长期挂起。
 * @retval 无
 */
extern "C" void CMD_FileTransferPoll(void)
{
    if ((transfer.mode || transfer.cached) && uint32_t(HAL_GetTick() - transfer.lastTick) >= TimeoutMs)
    {
        release(); /* Retain an incomplete .part file; never publish it as complete. */
        transfer.cached = false;
    }
}

/**
 * @brief  处理 HEX 文件传输命令（stat/上传/下载/分块/提交/中止）
 * 负责路径校验、会话互斥、CRC 校验、分块读写与应答缓存（相同请求直接重发缓存应答）。
 * @param  port 命令来源串口端口号
 * @param  packet 指向收到的 HEX 数据包，含功能码与负载
 * @retval 无
 */
extern "C" void CMD_FileTransfer(uint16_t port, CmdHexDataPacket_T *packet)
{
    if (!packet || !packet->data || packet->dataLength < 4 || packet->dataLength > sizeof(transfer.request)) { return; }
    CMD_FileTransferPoll();
    uint8_t *p = packet->data;
    uint16_t length = packet->dataLength;
    uint8_t function = packet->funcId;
    uint8_t reply[ChunkSize + 18] = {};
    memcpy(reply, p, 4);
    uint16_t replyLength = 6;
    if (transfer.mode && port != transfer.port)
    {
        reply[4] = Busy; send(port, function, reply, replyLength); return;
    }
    if (transfer.cached && transfer.cachedPort == port && transfer.function == function &&
        transfer.requestLength == length && !memcmp(transfer.request, p, length))
    {
        transfer.lastTick = HAL_GetTick();
        send(port, function, transfer.response, transfer.responseLength); return;
    }
    Status status = Ok;
    FRESULT result = FR_OK;
    char path[96];
    FILINFO info;
    if (function == 0) /* stat */
    {
        if (!pathRead(path, p + 4, length - 4)) { status = Format; }
        else
        {
            result = f_stat(path, &info);
            if (result == FR_OK) { write32(reply + 6, uint32_t(info.fsize)); reply[10] = info.fattrib; replyLength = 11; }
        }
    }
    else if (function == 1 || function == 2) /* begin upload/download */
    {
        uint16_t prefix = function == 1 ? 12 : 4;
        if (length <= prefix || !pathRead(path, p + prefix, length - prefix)) { status = Format; }
        else if (transfer.mode) { status = Busy; }
        else
        {
            if (function == 1)
            {
                result = f_stat(path, &info);
                if (result == FR_OK) { result = FR_EXIST; }
                else if (result == FR_NO_FILE)
                {
                    strcpy(transfer.temporary, path); strcat(transfer.temporary, ".part");
                    result = f_open(&transfer.file, transfer.temporary, FA_WRITE | FA_CREATE_NEW);
                }
            }
            else { result = f_open(&transfer.file, path, FA_READ); }
            if (result == FR_OK)
            {
                transfer.mode = function; transfer.port = port;
                transfer.id = ++transfer.nextId;
                if (!transfer.id) { transfer.id = ++transfer.nextId; }
                strcpy(transfer.path, path);
                transfer.size = function == 1 ? read32(p + 4) : uint32_t(f_size(&transfer.file));
                transfer.expectedCrc = function == 1 ? read32(p + 8) : 0;
                transfer.offset = 0; transfer.crc = 0xFFFFFFFFU;
                write32(reply + 6, transfer.id); write32(reply + 10, transfer.size);
                reply[14] = uint8_t(ChunkSize >> 8); reply[15] = uint8_t(ChunkSize); replyLength = 16;
            }
        }
    }
    else if (function >= 3 && function <= 6)
    {
        if (length < 8) { status = Format; }
        else if (!transfer.mode || read32(p + 4) != transfer.id) { status = Session; }
        else if (function == 3) /* upload chunk: id, offset, data CRC32, data */
        {
            if (transfer.mode != 1 || length <= 16 || length > 16 + ChunkSize) { status = Format; }
            else if (read32(p + 8) != transfer.offset) { status = Offset; }
            else if (length - 16U > transfer.size - transfer.offset) { status = Size; }
            else if ((crcUpdate(0xFFFFFFFFU, p + 16, length - 16) ^ 0xFFFFFFFFU) != read32(p + 12)) { status = Crc; }
            else
            {
                UINT written = 0;
                result = f_write(&transfer.file, p + 16, length - 16, &written);
                if (result == FR_OK && written != length - 16U) { result = FR_DISK_ERR; }
                if (result == FR_OK)
                {
                    transfer.crc = crcUpdate(transfer.crc, p + 16, written);
                    transfer.offset += written; write32(reply + 6, transfer.offset); replyLength = 10;
                }
                else { release(); }
            }
        }
        else if (function == 4) /* download chunk: id, offset, requested count */
        {
            if (transfer.mode != 2 || length != 14) { status = Format; }
            else
            {
                uint32_t offset = read32(p + 8);
                uint16_t count = uint16_t((p[12] << 8) | p[13]);
                if (!count || count > ChunkSize || offset > transfer.size) { status = Offset; }
                else
                {
                    if (count > transfer.size - offset) { count = uint16_t(transfer.size - offset); }
                    result = f_lseek(&transfer.file, offset);
                    UINT got = 0;
                    if (result == FR_OK) { result = f_read(&transfer.file, reply + 18, count, &got); }
                    if (result == FR_OK && got != count) { result = FR_DISK_ERR; }
                    if (result == FR_OK)
                    {
                        write32(reply + 6, transfer.id); write32(reply + 10, offset);
                        write32(reply + 14, crcUpdate(0xFFFFFFFFU, reply + 18, got) ^ 0xFFFFFFFFU);
                        replyLength = uint16_t(18 + got);
                    }
                }
            }
        }
        else if (length != 8) { status = Format; }
        else if (function == 5) /* commit upload or close download */
        {
            if (transfer.mode == 1 && transfer.offset != transfer.size) { status = Size; }
            else if (transfer.mode == 1 && (transfer.crc ^ 0xFFFFFFFFU) != transfer.expectedCrc) { status = Crc; }
            else
            {
                bool upload = transfer.mode == 1;
                if (upload) { result = f_sync(&transfer.file); }
                FRESULT closeResult = f_close(&transfer.file); transfer.mode = 0;
                if (result == FR_OK) { result = closeResult; }
                if (result == FR_OK && upload) { result = f_rename(transfer.temporary, transfer.path); }
                if (result == FR_OK) { write32(reply + 6, transfer.size); replyLength = 10; }
            }
        }
        else /* abort */
        {
            bool upload = transfer.mode == 1;
            result = f_close(&transfer.file); transfer.mode = 0;
            if (result == FR_OK && upload) { result = f_unlink(transfer.temporary); }
        }
    }
    else { status = Format; }
    if (result != FR_OK) { status = FileSystem; }
    reply[4] = status; reply[5] = uint8_t(result);
    if (status != Ok) { replyLength = 6; }
    transfer.lastTick = HAL_GetTick();
    transfer.cached = true; transfer.cachedPort = port; transfer.function = function;
    transfer.requestLength = length; memcpy(transfer.request, p, length);
    transfer.responseLength = replyLength; memcpy(transfer.response, reply, replyLength);
    send(port, function, transfer.response, replyLength);
}

