"""Exercise the Python client against actual C++/FatFs through a fake serial wire."""
import runpy,struct,zlib,time
from pathlib import Path
from file_transfer import FileTransfer
state=runpy.run_path(str(Path(__file__).with_name('test_file_transfer.py')))
lib=state['lib'];C=state['C'];out=state['out']
class SerialWire:
    """数据结构/类：串口 Wire"""
    # 初始化实例
    def __init__(self):self.rx=bytearray();self.drop=True;self.corrupt=True
    def write(self,frame):
        """写入"""
        assert frame[:2]==b'\x55\xaa' and frame[-2:]==b'\xff\xfe' and zlib.crc32(frame[2:-6])==int.from_bytes(frame[-6:-2],'big')
        length=int.from_bytes(frame[4:6],'big');payload=frame[14:14+length];buf=C.create_string_buffer(payload)
        lib.test_request(0,frame[3],buf,len(payload));n=C.c_uint.in_dll(lib,'out_length').value;assert n
        response=bytes((C.c_ubyte*n).in_dll(lib,'response'));function=C.c_uint.in_dll(lib,'out_function').value
        body=bytes([0x12,function])+struct.pack('>H',n)+b'\0'*8+response
        packet=b'\x55\xaa'+body+struct.pack('>I',zlib.crc32(body))+b'\xff\xfe'
        if self.drop:self.drop=False;return len(frame)
        if self.corrupt and frame[3]==3:self.corrupt=False;packet=packet[:-6]+b'\0'*4+packet[-2:]
        self.rx+=b'normal text\r\n'+packet;return len(frame)
    # 刷新
    def flush(self):pass
    def read(self,n):
        """读取"""
        data=bytes(self.rx[:n]);del self.rx[:n];return data
client=FileTransfer(SerialWire(),timeout=.01,retries=3)
source=out/'client_source.bin';source.write_bytes(bytes(range(256))*33+b'\0\xfflast')
size,crc=client.upload(source,'0:/CLIENT.BIN');assert size==source.stat().st_size and crc==zlib.crc32(source.read_bytes())
assert client.stat('0:/CLIENT.BIN')[0]==size
output=out/('client_download_'+str(time.time_ns())+'.bin');client.download('0:/CLIENT.BIN',output);assert output.read_bytes()==source.read_bytes()
try:client.download('0:/CLIENT.BIN',output);raise AssertionError('local file was overwritten')
except FileExistsError:pass
print('PASS: actual Python client + C++/FatFs, binary round trip, lost response, corrupt response, interleaved text, local overwrite refusal')
