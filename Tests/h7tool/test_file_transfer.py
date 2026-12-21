"""Compile actual C++ file transfer and FatFs with RAM NOR; verify using Python/zlib."""
from pathlib import Path
import subprocess,ctypes as C,struct,zlib,json
root=Path(__file__).resolve().parents[2];fw=root/'STM32H743XIH6';out=root/'Tests/h7tool/results/file_transfer_host';out.mkdir(exist_ok=True)
subprocess.run(['python',str(root/'Tests/h7tool/test_storage.py')],check=True,stdout=subprocess.DEVNULL)
fixtures=root/'Tests/h7tool/results/storage_host';(out/'bsp_system.h').write_bytes((fixtures/'bsp_system.h').read_bytes())
mock=(fixtures/'test.c').read_text().split('static void finish(void)')[0]
mock+='''
void test_init(void){memset(flash,0x5A,QSPI_DISK_START_ADDRESS);memset(flash+QSPI_DISK_START_ADDRESS,255,sizeof flash-QSPI_DISK_START_ADDRESS);static uint8_t work[4096];static FATFS fs;MKFS_PARM opt={FM_FAT|FM_SFD,1,0,0,4096};assert(f_mkfs("0:",&opt,work,sizeof work)==FR_OK);assert(f_mount(&fs,"0:",1)==FR_OK);}
void test_advance(uint32_t ms){tick+=ms;}
uint64_t Timer_GetTimestampMs(void){return tick;}
int test_unlink(const char *path){return f_unlink(path);}
'''
(out/'mock.c').write_text(mock)
wrapper=r'''
#include "cmd_file_transfer.h"
#include "cmd_runtime.h"
#include <string.h>
extern "C" {
unsigned out_length,out_function,out_port,send_calls,drop_response;
unsigned char response[1024];
uint8_t CMD_RuntimeSendHex(uint16_t port,const CmdHexDataPacket_T *p,uint64_t){send_calls++;if(drop_response){drop_response=0;return 0;}out_port=port;out_length=p->dataLength;out_function=p->funcId;memcpy(response,p->data,p->dataLength);return 1;}
void test_request(unsigned port,unsigned function,uint8_t *data,unsigned length){out_length=0;CmdHexDataPacket_T p={0x12,uint8_t(function),data,uint16_t(length),0};CMD_FileTransfer(port,&p);}
}
'''
(out/'wrapper.cpp').write_text(wrapper)
fat=fw/'Middleware/FatFs/source';cmd=fw/'Middleware/Command';includes=['-I'+str(out),'-I'+str(fat),'-I'+str(fw/'User'),'-I'+str(cmd)]
objects=[]
for source in [out/'mock.c',fat/'diskio.c',fat/'ff.c',fat/'ffunicode.c']:
 obj=out/(source.stem+'.o');objects.append(str(obj));subprocess.run(['D:/MINGW64_YACC/bin/gcc.exe','-O0',*includes,'-c',str(source),'-o',str(obj)],check=True)
dll=out/'file_transfer.dll';subprocess.run(['D:/MINGW64_YACC/bin/g++.exe','-shared','-std=c++17','-fno-exceptions','-fno-rtti','-static-libgcc','-static-libstdc++',*includes,str(cmd/'cmd_file_transfer.cpp'),str(out/'wrapper.cpp'),*objects,'-o',str(dll)],check=True)
lib=C.CDLL(str(dll));lib.test_init();lib.test_request.argtypes=[C.c_uint,C.c_uint,C.c_void_p,C.c_uint];lib.test_unlink.argtypes=[C.c_char_p]
cases=0;rid=0
be=lambda x:struct.pack('>I',x)
def request(function,body=b'',port=0,raw=None):
 """请求"""
 global rid,cases
 rid+=1;data=raw if raw is not None else be(rid)+body
 buf=C.create_string_buffer(data);lib.test_request(port,function,buf,len(data));n=C.c_uint.in_dll(lib,'out_length').value
 assert n>=6,(function,data);r=bytes((C.c_ubyte*n).in_dll(lib,'response'));assert r[:4]==data[:4] and C.c_uint.in_dll(lib,'out_function').value==function|128
 cases+=1;return r,data

def ok(f,b=b''):
 """ok"""
 r,_=request(f,b);assert r[4:6]==b'\0\0',r;return r[6:]

def begin(data,path=b'0:/BINARY.BIN'):
 """开始"""
 r=ok(1,be(len(data))+be(zlib.crc32(data))+path);assert r[4:8]==be(len(data)) and r[8:]==b'\x02\0';return r[:4]

payload=bytes(range(256))*49+b'\0\n\x55\xaa\xff\xfe\r\nlast'
sid=begin(payload)
r,_=request(2,b'0:/other');assert r[4]==2
r,_=request(3,b'\xff'*4+be(0)+be(0)+b'x');assert r[4]==3
r,_=request(3,sid+be(1)+be(0)+b'x');assert r[4]==4
r,_=request(3,sid+be(0)+be(0)+b'x');assert r[4]==5
r,_=request(5,sid);assert r[4]==6
r,_=request(0,b'0:/BINARY.BIN');assert r[5]==4
for offset in range(0,len(payload),512):
 block=payload[offset:offset+512];r,raw=request(3,sid+be(offset)+be(zlib.crc32(block))+block);assert r[4:]==b'\0\0'+be(offset+len(block))
 r2,_=request(3,raw=raw);assert r2==r
 if offset==0:
  other,_=request(3,sid+be(offset)+be(zlib.crc32(block))+block,port=1);assert other[4]==2
r,raw=request(5,sid);assert r[4:]==b'\0\0'+be(len(payload));r2,_=request(5,raw=raw);assert r2==r
assert ok(0,b'0:/BINARY.BIN')[:4]==be(len(payload))
r,_=request(1,be(0)+be(0)+b'0:/BINARY.BIN');assert r[5]==8
sid=ok(2,b'0:/BINARY.BIN')[:4];download=bytearray()
for offset in range(0,len(payload),257):
 r=ok(4,sid+be(offset)+struct.pack('>H',257));assert r[:8]==sid+be(offset);assert zlib.crc32(r[12:])==int.from_bytes(r[8:12],'big');download+=r[12:]
assert download==payload
assert ok(4,sid+be(len(payload))+b'\x02\0')[12:]==b''
ok(5,sid)
# Empty files, abort, corrupt whole-file checksum and timeout lock recovery.
sid=begin(b'',b'0:/EMPTY');ok(5,sid);assert ok(0,b'0:/EMPTY')[:4]==be(0)
sid=begin(b'a',b'0:/ABORT');ok(6,sid);r,_=request(0,b'0:/ABORT.part');assert r[5]==4
r=ok(1,be(1)+be(0)+b'0:/BADCRC');sid=r[:4];ok(3,sid+be(0)+be(zlib.crc32(b'a'))+b'a');r,_=request(5,sid);assert r[4]==5;ok(6,sid)
sid=begin(b'a',b'0:/TIMEOUT');lib.test_advance(30001);lib.CMD_FileTransferPoll();r,_=request(5,sid);assert r[4]==3
assert lib.test_unlink(b'0:/TIMEOUT.part')==0
sid=begin(b'a',b'0:/AFTER');ok(6,sid)
for path in [b'1:/bad',b'0:/../bad',b'0:/a/../../bad',b'0:/a\0bad',b'0:/a//b',b'0:/a/',b'0:/x.',b'0:/a\\b']:
 r,_=request(0,path);assert r[4]==1
# A dropped commit response can be retried without publishing the file twice.
sid=begin(b'',b'0:/RETRY');rid+=1;raw=be(rid)+sid;C.c_uint.in_dll(lib,'drop_response').value=1;buf=C.create_string_buffer(raw);lib.test_request(0,5,buf,len(raw));assert C.c_uint.in_dll(lib,'out_length').value==0
r,_=request(5,raw=raw);assert r[4:6]==b'\0\0'
result={'passed':True,'requests':cases,'binaryRoundTripBytes':len(payload),'scope':'Actual C++ file transfer and FatFs, mocked NOR/transport; Python zlib oracle.'};(out/'result.json').write_text(json.dumps(result,indent=2));print(json.dumps(result))
