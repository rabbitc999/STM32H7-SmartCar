"""USART HEX file transfer. Requires pyserial: python -m pip install pyserial."""
import argparse,os,struct,time,zlib,secrets
from pathlib import Path

# 文件传输命令字；设备端按此字节路由到 FatFs 处理函数
COMMAND=0x12
# 协议统一使用大端 32 位整数字段
be=lambda value:struct.pack('>I',value)
class FileTransfer:
    """数据结构/类：文件 传输"""
    def __init__(self,serial_port,timeout=4,retries=3):
        """初始化实例"""
        self.port=serial_port;self.timeout=timeout;self.retries=retries;self.sequence=secrets.randbits(32)
    def receive(self,deadline):
        """接收"""
        # 帧以 0x55 0xAA 前导码起始；逐字节同步，避免把负载数据误判为帧头
        while time.monotonic()<deadline:
            byte=self.port.read(1)
            if byte!=b'\x55':continue
            if self.port.read(1)!=b'\xaa':continue
            header=self.read_exact(12,deadline)
            if len(header)!=12:return None
            size=int.from_bytes(header[2:4],'big')
            # 单帧负载上限 4084，留出帧头/校验/尾标志后不超过 HID 报告长度
            if size>4084:continue
            tail=self.read_exact(size+6,deadline)
            if len(tail)!=size+6:return None
            # 帧尾 0xFF 0xFE + 4 字节 CRC32；校验整帧拒绝半包或噪声干扰
            if tail[-2:]!=b'\xff\xfe' or zlib.crc32(header+tail[:-6])!=int.from_bytes(tail[-6:-2],'big'):continue
            return header[0],header[1],tail[:-6]
        return None
    def read_exact(self,size,deadline):
        """读取 精确"""
        data=bytearray()
        while len(data)<size and time.monotonic()<deadline:data+=self.port.read(size-len(data))
        return bytes(data)
    def request(self,function,payload=b''):
        """请求"""
        # 32 位随机序号自增，用于把响应与请求一一配对，避免旧包串扰
        self.sequence=(self.sequence+1)&0xFFFFFFFF
        request=be(self.sequence)+payload
        # 函数码最高位(0x80)标记响应；8 字节保留位与设备端协议对齐
        body=bytes([COMMAND,function])+struct.pack('>H',len(request))+b'\0'*8+request
        frame=b'\x55\xaa'+body+be(zlib.crc32(body))+b'\xff\xfe'
        for attempt in range(self.retries):
            self.port.write(frame);self.port.flush();deadline=time.monotonic()+self.timeout
            while time.monotonic()<deadline:
                response=self.receive(deadline)
                if response is None:break
                command,operation,data=response
                if command!=COMMAND or operation!=function|128 or len(data)<6 or data[:4]!=request[:4]:continue
                if data[4] or data[5]:raise RuntimeError(f'device status={data[4]}, FatFs result={data[5]}, operation={function}')
                return data[6:]
        raise TimeoutError(f'no valid response after {self.retries} attempts (operation {function})')
    def stat(self,path):
        """查询状态"""
        data=self.request(0,path.encode('ascii'))
        if len(data)!=5:raise RuntimeError('invalid stat response')
        return int.from_bytes(data[:4],'big'),data[4]
    def upload(self,source,destination):
        """上传"""
        size=source.stat().st_size
        if size>0xFFFFFFFF:raise ValueError('file exceeds protocol size limit')
        crc=0
        with source.open('rb') as stream:
            for block in iter(lambda:stream.read(65536),b''):crc=zlib.crc32(block,crc)
        data=self.request(1,be(size)+be(crc)+destination.encode('ascii'))
        if len(data)!=10:raise RuntimeError('invalid begin response')
        session=data[:4];chunk=int.from_bytes(data[8:10],'big')
        if not 0<chunk<=512:raise RuntimeError('invalid chunk size')
        offset=0;committed=False
        try:
            with source.open('rb') as stream:
                for block in iter(lambda:stream.read(chunk),b''):
                    response=self.request(3,session+be(offset)+be(zlib.crc32(block))+block)
                    offset+=len(block)
                    if response!=be(offset):raise RuntimeError('unexpected acknowledged offset')
            response=self.request(5,session)
            if response!=be(size):raise RuntimeError('invalid commit response')
            committed=True
        finally:
            if not committed:
                try:self.request(6,session)
                except Exception:pass
        return size,crc
    def download(self,source,destination):
        """下载"""
        if destination.exists():raise FileExistsError(destination)
        temporary=destination.with_name(destination.name+'.part')
        # Reserve a new local temporary file before opening the remote session.
        with temporary.open('xb') as stream:
            session=None;crc=0;offset=0
            try:
                data=self.request(2,source.encode('ascii'))
                if len(data)!=10:raise RuntimeError('invalid begin response')
                session=data[:4];size=int.from_bytes(data[4:8],'big');chunk=int.from_bytes(data[8:10],'big')
                if not 0<chunk<=512:raise RuntimeError('invalid chunk size')
                while offset<size:
                    count=min(chunk,size-offset)
                    data=self.request(4,session+be(offset)+struct.pack('>H',count))
                    if len(data)!=12+count or data[:8]!=session+be(offset) or zlib.crc32(data[12:])!=int.from_bytes(data[8:12],'big'):raise RuntimeError('invalid download chunk or CRC')
                    stream.write(data[12:]);crc=zlib.crc32(data[12:],crc);offset+=count
                self.request(5,session);session=None
                stream.flush();os.fsync(stream.fileno())
            finally:
                if session is not None:
                    try:self.request(6,session)
                    except Exception:pass
        if destination.exists():raise FileExistsError(destination)
        temporary.rename(destination)
        return offset,crc

def main():
    """程序主入口"""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--port',required=True,help='Serial port, e.g. COM5')
    parser.add_argument('--baud',type=int,default=115200)
    actions=parser.add_subparsers(dest='action',required=True)
    stat=actions.add_parser('stat');stat.add_argument('remote')
    put=actions.add_parser('put');put.add_argument('local',type=Path);put.add_argument('remote')
    get=actions.add_parser('get');get.add_argument('remote');get.add_argument('local',type=Path)
    args=parser.parse_args()
    import serial
    with serial.Serial(args.port,args.baud,timeout=.1,write_timeout=4) as port:
        transfer=FileTransfer(port)
        if args.action=='stat':
            size,attributes=transfer.stat(args.remote);print(f'{args.remote}: {size} bytes, attributes=0x{attributes:02X}')
        elif args.action=='put':
            size,crc=transfer.upload(args.local,args.remote);print(f'Uploaded {size} bytes, CRC32={crc:08X}: {args.remote}')
        else:
            size,crc=transfer.download(args.remote,args.local);print(f'Downloaded {size} bytes, CRC32={crc:08X}: {args.local}')
if __name__=='__main__':main()
