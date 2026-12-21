"""Compile the actual C++ command runtime and test it using Python/zlib as oracle."""
from pathlib import Path
import ctypes as C
import json
import subprocess
import zlib

ROOT = Path(__file__).resolve().parents[2]
CMD = ROOT / 'STM32H743XIH6/Middleware/Command'
OUT = ROOT / 'Tests/h7tool/results/command_cpp'
OUT.mkdir(parents=True, exist_ok=True)
DLL = OUT / 'command_runtime.dll'
subprocess.run([
    'D:/MINGW64_YACC/bin/g++.exe', '-std=c++17', '-shared', '-O0', '-g',
    '-fno-exceptions', '-fno-rtti', '-static-libgcc', '-static-libstdc++',
    str(CMD / 'cmd_runtime.cpp'), str(CMD / 'cmd_hex_parser.cpp'),
    str(CMD / 'cmd_string_parser.cpp'), '-o', str(DLL)
], check=True)
lib = C.CDLL(str(DLL))

class Packet(C.Structure):
    """数据结构/类：数据包"""
    _fields_ = [('command', C.c_uint8), ('function', C.c_uint8),
                ('data', C.POINTER(C.c_uint8)), ('length', C.c_uint16), ('timestamp', C.c_uint64)]

HEX = C.CFUNCTYPE(None, C.c_void_p, C.c_uint8, C.POINTER(Packet))
TEXT = C.CFUNCTYPE(None, C.c_void_p, C.c_uint8, C.c_void_p, C.c_uint16)
IDLE = C.CFUNCTYPE(None, C.c_void_p, C.c_uint8, C.c_uint8)
ERROR = C.CFUNCTYPE(None, C.c_void_p, C.c_uint8, C.c_uint8, C.c_uint32, C.c_uint32)
SEND = C.CFUNCTYPE(C.c_uint8, C.c_void_p, C.c_uint16, C.c_void_p, C.c_uint16)
CLOCK = C.CFUNCTYPE(C.c_uint32, C.c_void_p)

class Hooks(C.Structure):
    """数据结构/类：Hooks"""
    _fields_ = [('context', C.c_void_p), ('hex', HEX), ('text', TEXT), ('idle', IDLE),
                ('error', ERROR), ('send', SEND), ('clock', CLOCK)]

class Stats(C.Structure):
    """数据结构/类：Stats"""
    _fields_ = [(n, C.c_uint32) for n in (
        'capacity', 'usedBytes', 'peakBytes', 'liveBlocks', 'allocationFailures',
        'invalidFrees', 'hexFrames', 'stringLines', 'crcErrors', 'stringOverflows',
        'timeouts', 'reentryRejected', 'transmitRejected')]

events, lines, errors, wire, idle = [], [], [], [], []
now = 0
accept_send = True
reenter = False

@HEX
def on_hex(_, port, pointer):
    """on 十六进制"""
    p = pointer.contents
    events.append((port, p.command, p.function, p.timestamp, C.string_at(p.data, p.length)))
    if reenter:
        feed(frame(), 1)

@TEXT
def on_text(_, port, data, length):
    """on text"""
    lines.append((port, C.string_at(data, length)))

@IDLE
def on_idle(_, port, byte):
    """on idle"""
    idle.append((port, byte))

@ERROR
def on_error(_, port, command, expected, received):
    """on 错误"""
    errors.append((port, command, expected, received))

@SEND
def on_send(_, port, data, length):
    """on 发送"""
    if accept_send:
        wire.append((port, C.string_at(data, length)))
    return accept_send

@CLOCK
def clock(_):
    """clock"""
    return now

hooks = Hooks(None, on_hex, on_text, on_idle, on_error, on_send, clock)
arena = (C.c_uint64 * (65536 // 8))()
lib.CMD_RuntimeInit.argtypes = [C.c_void_p, C.c_size_t, C.POINTER(Hooks)]
lib.CMD_RuntimeInit.restype = C.c_uint8
lib.CMD_RuntimeFeed.argtypes = [C.c_uint8, C.c_void_p, C.c_size_t, C.c_uint8]
lib.CMD_RuntimeFeed.restype = C.c_uint8
lib.CMD_RuntimeSetProtocol.argtypes = [C.c_uint8, C.c_int]
lib.CMD_RuntimeSetProtocol.restype = C.c_uint8
lib.CMD_RuntimeSendHex.argtypes = [C.c_uint16, C.POINTER(Packet), C.c_uint64]
lib.CMD_RuntimeSendHex.restype = C.c_uint8

def stats():
    """stats"""
    s = Stats()
    lib.CMD_RuntimeGetStats(C.byref(s))
    return {n: getattr(s, n) for n, _ in s._fields_}

def reset(bytes=65536):
    """复位"""
    global now
    now = 0
    assert lib.CMD_RuntimeInit(arena, bytes, C.byref(hooks))
    events.clear(); lines.clear(); errors.clear(); wire.clear(); idle.clear()

def frame(payload=b'', timestamp=0, command=0, function=0):
    """帧"""
    body = bytes([command, function]) + len(payload).to_bytes(2, 'big') + timestamp.to_bytes(8, 'big') + payload
    return b'\x55\xaa' + body + zlib.crc32(body).to_bytes(4, 'big') + b'\xff\xfe'

def feed(data, port=0, strict=1):
    """feed"""
    array = (C.c_uint8 * len(data)).from_buffer_copy(data)
    return lib.CMD_RuntimeFeed(port, array, len(data), strict)

cases = 0
for size in [0, 1, 19, 255, 256, 1024, 4084]:
    payload = bytes(i % 256 for i in range(size))
    packet = frame(payload, 0x123456789ABCDEF0, 4, 2)
    for split in sorted(set([1, 2, 5, 6, 13, 14, len(packet)//2, len(packet)-1])):
        reset(); feed(packet[:split]); feed(packet[split:])
        assert events == [(0, 4, 2, 0x123456789ABCDEF0, payload)]
        assert stats()['liveBlocks'] == 0
        cases += 1
    reset()
    for byte in packet: feed(bytes([byte]))
    assert len(events) == 1 and events[0][-1] == payload
    cases += 1

reset(); feed(frame() + frame(b'abc')); assert len(events) == 2; cases += 1
reset(); bad = bytearray(frame(b'\nstop\n')); bad[6] ^= 1; feed(bad)
assert not events and not lines and len(errors) == 1 and stats()['liveBlocks'] == 0; cases += 1
reset(); feed(bad, strict=0); assert len(events) == 1; cases += 1
reset(); bad_file = bytearray(frame(b'0:/test.bin', command=0x12)); bad_file[6] ^= 1
feed(bad_file, strict=0); assert not events and stats()['crcErrors'] == 1; cases += 1
reset(); feed(frame(b'0:/test.bin', command=0x12), strict=0)
assert len(events) == 1 and stats()['crcErrors'] == 0; cases += 1
reset(); feed(b'\x55' + frame()); assert len(events) == 1; cases += 1
reset(); feed(frame(), 7); assert not events; cases += 1
reset(); feed(b'\x55\xaa\x00\x00\xff\xff' + frame()); assert len(events) == 1; cases += 1
reset(); feed(b'\x00\x01test "hello world" 0x12 0b11 -2.5\r\n' + frame(b'\nstop\n') + b'help\n')
assert lines == [(0, b'test "hello world" 0x12 0b11 -2.5'), (0, b'help')] and len(events) == 1; cases += 1
reset(); feed(b'UART test\n'); assert lines == [(0, b'UART test')]; cases += 1
reset(); feed(b'test ' + b'x'*400 + b'\nhelp\n')
assert lines == [(0, b'help')] and stats()['stringOverflows'] == 1; cases += 1
reset(); feed(b'test\x00stop\nhelp\n'); assert lines == [(0, b'help')]; cases += 1
reset(); feed(b'a'*255 + b'\n'); assert lines == [(0, b'a'*255)]; cases += 1
reset(); feed(b'a'*255 + b'\r\n'); assert lines == [(0, b'a'*255)]; cases += 1
reset()
for port in range(7): feed(frame(bytes([port]))[:14], port)
assert stats()['liveBlocks'] == 7
for port in reversed(range(7)): feed(frame(bytes([port]))[14:], port)
assert [e[0] for e in events] == list(reversed(range(7))) and stats()['liveBlocks'] == 0; cases += 1
reset(); feed(frame()[:10]); now = 1001; feed(frame())
assert len(events) == 1 and stats()['timeouts'] == 1 and stats()['liveBlocks'] == 0; cases += 1
reset(); feed(frame()[:10]); now = 1001; lib.CMD_RuntimePoll()
assert stats()['liveBlocks'] == 0 and stats()['timeouts'] == 1; cases += 1
reset(); now = 0xFFFFFFF0; feed(b'test'); now = 1000; feed(b'help\n')
assert lines == [(0, b'help')] and stats()['timeouts'] == 1; cases += 1
reset(); feed(frame()[:10]); assert lib.CMD_RuntimeSetProtocol(0, 2)
feed(b'123\n'); assert not events and lines == [(0, b'123')] and stats()['liveBlocks'] == 0; cases += 1
reset(); assert lib.CMD_RuntimeSetProtocol(0, 1); feed(b'help\n' + frame()); assert not lines and len(events) == 1; cases += 1
reset(); assert lib.CMD_RuntimeSetProtocol(0, 3); feed(frame() + b'help\n'); assert not events and not lines; cases += 1
assert not lib.CMD_RuntimeSetProtocol(7, 0) and not lib.CMD_RuntimeSetProtocol(0, -1); cases += 1
reset(128); feed(frame(b'help\n'*100)); assert not events and not lines and stats()['allocationFailures'] == 1
feed(frame()); assert len(events) == 1 and stats()['liveBlocks'] == 0; cases += 1
reset(); reenter = True; feed(frame()); reenter = False
assert len(events) == 1 and stats()['reentryRejected'] == 1; cases += 1

for size in [0, 1, 256, 4084]:
    reset(); payload = bytes(i % 256 for i in range(size)); buffer = (C.c_uint8 * size).from_buffer_copy(payload)
    packet = Packet(4, 2, buffer, size, 0)
    assert lib.CMD_RuntimeSendHex(0, C.byref(packet), 0x1122334455667788)
    assert wire == [(0, frame(payload, 0x1122334455667788, 4, 2))] and stats()['liveBlocks'] == 0
    cases += 1
reset(); accept_send = False; packet = Packet()
assert not lib.CMD_RuntimeSendHex(0, C.byref(packet), 0) and stats()['transmitRejected'] == 1
assert stats()['liveBlocks'] == 0 and not wire; accept_send = True; cases += 1
reset(); packet = Packet(0, 0, None, 1, 0)
assert not lib.CMD_RuntimeSendHex(0, C.byref(packet), 0); cases += 1
reset(); feed(frame()[:10]); lib.CMD_RuntimeDeinit(); assert stats()['liveBlocks'] == 0; cases += 1
reset()
for _ in range(2000): feed(frame(b'\nstop\n') + b'test 1\n')
assert stats()['liveBlocks'] == 0 and stats()['hexFrames'] == 2000 and stats()['stringLines'] == 2000
assert stats()['invalidFrees'] == 0 and stats()['allocationFailures'] == 0; cases += 1

result = {'passed': cases, 'scope': 'Actual C++ runtime, independent zlib CRC/frame oracle; mocked callbacks/transport.', 'finalStats': stats()}
(OUT / 'result.json').write_text(json.dumps(result, indent=2), encoding='utf-8')
print(json.dumps(result))
