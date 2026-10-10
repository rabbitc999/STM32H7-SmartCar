#include <cassert>
#include <cstring>
#include <cstdint>
#ifdef TEST_HEX
#include "cmd_hex_parser.hpp"
#else
#include "cmd_string_parser.hpp"
#endif
static uint8_t arena[512];
static unsigned calls, allocations, frees;
static bool used;
static void *allocate(void *, size_t bytes)
{
    if (used || bytes > sizeof(arena)) return nullptr;
    used = true;
    ++allocations;
    return arena;
}
static void release(void *, void *pointer)
{
    assert(pointer == arena && used);
    used = false;
    ++frees;
}
#ifdef TEST_HEX
static void packet(void *, uint8_t port, CmdHexDataPacket_T *value)
{
    assert(port == 3 && value->dataLength == 0 && value->timestampMs == 0);
    ++calls;
}
#else
static void line(void *, uint8_t port, char *value, uint16_t length)
{
    assert(port == 3 && length == 4 && strcmp(value, "test") == 0);
    ++calls;
}
#endif
int main()
{
    Command::Allocator memory = {nullptr, allocate, release};
#ifdef TEST_HEX
    Command::HexParser parser;
    Command::HexSink sink = {nullptr, packet, nullptr};
    parser.init(memory, sink, 3);
    const uint8_t input[] = {0x55,0xAA,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x7B,0xD5,0xC6,0x6F,0xFF,0xFE};
    for (unsigned i = 0; i < sizeof(input); ++i) parser.feed(input[i], true);
#else
    Command::StringParser parser;
    Command::StringSink sink = {nullptr, line, nullptr};
    parser.init(memory, sink, 3, sizeof(arena));
    const char input[] = "test\r\n";
    for (unsigned i = 0; i < sizeof(input) - 1; ++i) parser.feed(input[i]);
#endif
    assert(calls == 1 && allocations == 1 && frees == 1 && !used && !parser.active());
}
