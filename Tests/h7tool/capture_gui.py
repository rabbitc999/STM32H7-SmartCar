"""Request a stable RGB565 screenshot over USART1 and export it as PNG.
H7TOOL is used for both UART and (by default) fast SWD buffer download.
--transport uart downloads every chunk through the public HEX protocol.
"""
from pathlib import Path
import argparse, datetime, hashlib, json, re, struct, subprocess, time, zlib
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'Tests/h7tool/results/screenshots';OUT.mkdir(exist_ok=True)

def request(function, payload=b''):
    """请求"""
    body=bytes([0x11,function])+len(payload).to_bytes(2,'big')+bytes(8)+payload
    frame=b'\x55\xaa'+body+zlib.crc32(body).to_bytes(4,'big')+b'\xff\xfe'
    literal='"'+''.join('\\%03d'%b for b in frame)+'"'
    count=42 if function<2 else 28+int.from_bytes(payload[-2:],'big')
    script='print("H7_TEST_BEGIN")\nuart_cfg(1,115200,0,8,1)\nuart_send(1,'+literal+')\n'
    script+='local n,s=uart_recive(1,'+str(count)+',1500)\nlocal h=""\nfor i=1,#s do h=h..string.format("%02X",string.byte(s,i)) end\nprint("rx_hex="..h)\nprint("H7_TEST_END")\n'
    path=OUT/'capture_request.lua';path.write_text(script)
    p=subprocess.run([str(ROOT/'cpp/build/h7tool_mcp.exe'),'--lua-file',str(path)],capture_output=True,timeout=15)
    if p.returncode:raise RuntimeError(p.stderr.decode(errors='replace'))
    raw=json.loads(p.stdout)['raw'];m=re.search(r'rx_hex=([0-9A-F]+)',raw)
    if not m:raise RuntimeError(raw)
    data=bytes.fromhex(m[1]);assert data[:2]==b'\x55\xaa' and data[-2:]==b'\xff\xfe',raw
    assert len(data)==20+int.from_bytes(data[4:6],'big'),raw
    assert zlib.crc32(data[2:-6])==int.from_bytes(data[-6:-2],'big'),raw
    assert data[2:4]==bytes([0x11,2]),'Screenshot request rejected: '+data.hex()
    return data[14:-6]

def read_chunk(capture_id,offset,count):
    """读取 chunk"""
    payload=capture_id.to_bytes(4,'big')+offset.to_bytes(4,'big')+count.to_bytes(2,'big')
    response=request(2,payload)
    assert response[:8]==payload[:8] and len(response)==8+count
    return response[8:]

def main():
    """程序主入口"""
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--output',type=Path)
    parser.add_argument('--transport',choices=['swd','uart'],default='swd')
    args=parser.parse_args()
    output=args.output or OUT/(datetime.datetime.now().strftime('%Y%m%d_%H%M%S')+'.png')
    if args.transport=='swd':
        from pyocd.core.session import Session
        from pyocd.core.helpers import ConnectHelper
        bootstrap=Session(None,options={'cmsis_dap.prefer_v1':True})
        session=ConnectHelper.session_with_chosen_probe(unique_id='002B00223131510339333437',target_override='stm32h743xx',frequency=4000000,connect_mode='attach',options={'cmsis_dap.prefer_v1':True,'resume_on_disconnect':True,'cache.enable_memory':False})
        session.open();session.target.resume()
    else:session=None
    try:
        info=request(0)
        for _ in range(10):
            if info[0]==2:break
            if info[0]==3:raise RuntimeError('Screenshot currently supports the board TFT GUI')
            info=request(1)
        assert info[0]==2,'Screenshot did not become ready'
        state,w,h,format_id,size,capture_id,timestamp=struct.unpack('>BHHBIIQ',info)
        assert format_id==1 and size==w*h*2 and 0<size<=1024*1024
        if session:
            data=bytes(session.target.read_memory_block8(0xc0300000,size))
            # Validate actual UART chunk access against the SWD buffer at both ends.
            assert read_chunk(capture_id,0,192)==data[:192]
            assert read_chunk(capture_id,size-192,192)==data[-192:]
            assert [session.target.read32(a) for a in (0xe000ed28,0xe000ed2c)]==[0,0]
        else:
            data=bytearray()
            for offset in range(0,size,192):
                data.extend(read_chunk(capture_id,offset,min(192,size-offset)))
                if offset%19200==0:print('Downloaded',offset,'/',size,flush=True)
            data=bytes(data)
        final=request(1)
        assert final[0]==2 and final[10:14]==info[10:14],'Capture changed during download'
        rgb=bytearray()
        for (pixel,) in struct.iter_unpack('>H',data):
            r=(pixel>>11)&31;g=(pixel>>5)&63;b=pixel&31
            rgb.extend(((r<<3)|(r>>2),(g<<2)|(g>>4),(b<<3)|(b>>2)))
        output.parent.mkdir(parents=True,exist_ok=True)
        Image.frombytes('RGB',(w,h),bytes(rgb)).save(output)
        output.with_suffix('.rgb565').write_bytes(data)
        metadata={'width':w,'height':h,'bytes':size,'captureId':capture_id,'timestampMs':timestamp,'pixelFormat':'RGB565_BE','transport':args.transport,'sha256':hashlib.sha256(data).hexdigest(),'output':str(output.resolve())}
        output.with_suffix('.json').write_text(json.dumps(metadata,indent=2),encoding='utf-8')
        print(json.dumps(metadata,indent=2))
    finally:
        if session:session.close()
if __name__=='__main__':main()
