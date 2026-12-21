"""Read-only Bluetooth AT probes through the firmware's UART4 forwarding command."""
from pathlib import Path
import json, subprocess, time, zlib
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'Tests/h7tool/results/bluetooth_at'
OUT.mkdir(parents=True,exist_ok=True)

def exchange(command,payload):
    """exchange"""
    body=bytes([command,0])+len(payload).to_bytes(2,'big')+bytes(8)+payload
    frame=b'\x55\xaa'+body+zlib.crc32(body).to_bytes(4,'big')+b'\xff\xfe'
    args={'channel':1,'baudrate':115200,'send_hex':frame.hex(),'rx_length':256,'timeout_ms':500}
    p=subprocess.run([str(ROOT/'cpp/build/h7tool_mcp.exe'),'--call','uart_transact','--arguments',json.dumps(args)],capture_output=True)
    assert p.returncode==0,p.stderr
    result=json.loads(p.stdout)
    with (OUT/'transactions.jsonl').open('a',encoding='utf-8') as log:
        log.write(json.dumps({'command':command,'payload':payload.hex(),'result':result})+'\n')
    data=bytes.fromhex(result['result']['data']['rx_hex']);frames=[]
    while data:
        assert data[:2]==b'\x55\xaa',data.hex()
        n=int.from_bytes(data[4:6],'big');f=data[:n+20]
        assert len(f)==n+20 and f[-2:]==b'\xff\xfe'
        assert zlib.crc32(f[2:-6])==int.from_bytes(f[-6:-2],'big')
        frames.append({'command':f[2],'function':f[3],'payloadHex':f[14:-6].hex(),'text':f[14:-6].rstrip(b'\0').decode('ascii','replace')})
        data=data[n+20:]
    assert len(frames)==1 and frames[0]['command']==command,frames
    return frames[0]

def probe(command):
    """探测"""
    stale=exchange(9,b'\x03')
    forwarded=exchange(10,b'\x03'+command)
    time.sleep(.5)
    received=exchange(9,b'\x03')
    row={'command':command.decode('ascii'),'stale':stale,'forwardingAck':forwarded,'moduleResponse':received}
    print(json.dumps(row,ensure_ascii=True),flush=True)
    return row

if __name__=='__main__':
    from pyocd.core.session import Session
    from pyocd.core.helpers import ConnectHelper
    bootstrap=Session(None,options={'cmsis_dap.prefer_v1':True})
    session=ConnectHelper.session_with_chosen_probe(unique_id='002B00223131510339333437',target_override='stm32h743xx',frequency=4000000,connect_mode='attach',blocking=False,options={'cmsis_dap.prefer_v1':True,'resume_on_disconnect':True,'cache.enable_memory':False})
    assert session,'H7TOOL debug probe unavailable'
    rows=[]
    with session:
        t=session.target;t.resume()
        uart=0x40004c00;gpio=0x58021000
        saved={'cr1':t.read32(uart),'brr':t.read32(uart+12),'moder':t.read32(gpio),'odr':t.read32(gpio+20)}
        try:
            for key in [0,1]:
                t.halt()
                t.write32(gpio,(saved['moder'] & ~(3<<6)) | (1<<6))
                t.write32(gpio+24,1<<(3 if key else 19))
                t.resume();time.sleep(1)
                for baud in [38400,115200,9600]:
                    t.halt();t.write32(uart,saved['cr1']&~1)
                    t.write32(uart+12,round(120000000/baud));t.write32(uart,saved['cr1']);t.resume()
                    time.sleep(.1)
                    for command in [b'AT\r\n',b'AT']:
                        row=probe(command);row.update(key=key,baud=baud);rows.append(row)
                    if any(r['moduleResponse']['text'] for r in rows[-2:]):
                        row=probe(b'AT+VERSION?\r\n');row.update(key=key,baud=baud);rows.append(row)
                        break
        finally:
            t.halt();t.write32(uart,saved['cr1']&~1);t.write32(uart+12,saved['brr']);t.write32(uart,saved['cr1'])
            t.write32(gpio+24,1<<(3 if saved['odr']&(1<<3) else 19));t.write32(gpio,saved['moder']);t.resume()
            (OUT/'result.json').write_text(json.dumps({'savedRegisters':saved,'probes':rows},indent=2),encoding='utf-8')
