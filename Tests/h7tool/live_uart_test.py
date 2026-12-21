"""Exercise USART1 through H7TOOL and sample target diagnostics without resetting it."""
from pathlib import Path
import json, re, struct, subprocess, time, zlib
from pyocd.core.helpers import ConnectHelper
from pyocd.core.session import Session
probe_options_session = Session(None, options={"cmsis_dap.prefer_v1": True})

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'Tests/h7tool/results/live_uart'
OUT.mkdir(parents=True, exist_ok=True)
METADATA_PATH = max((ROOT/'Tests/h7tool/results').glob('h743_uart_*/metadata.json'),key=lambda p:p.stat().st_mtime)
META = json.loads(METADATA_PATH.read_text())

def frame(cmd=0, timestamp=0, payload=b''):
    """帧"""
    body = bytes([cmd, 0])+len(payload).to_bytes(2,'big')+timestamp.to_bytes(8,'big')+payload
    return b'\x55\xaa'+body+zlib.crc32(body).to_bytes(4,'big')+b'\xff\xfe'

def literal(data):
    """字面量"""
    return '"'+''.join('\\%03d'%b for b in data)+'"'

def run(name, expression, split=False, rx=20):
    """运行"""
    script = '''print("H7_TEST_BEGIN")
uart_cfg(1,115200,0,8,1)
local tx=EXPRESSION
SEND
local n,s=uart_recive(1,RXLEN,3000)
local h=""
for i=1,#s do h=h..string.format("%02X",string.byte(s,i)) end
print("rx_hex="..h)
print("H7_TEST_END")
'''.replace('EXPRESSION',expression).replace('RXLEN',str(rx))
    send = 'uart_send(1,tx)'
    if split:
        send='for i=1,#tx do uart_send(1,string.sub(tx,i,i)) end'
    script=script.replace('SEND',send)
    path=OUT/(name+'.lua');path.write_text(script)
    p=subprocess.run([str(ROOT/'cpp/build/h7tool_mcp.exe'),'--lua-file',str(path)],capture_output=True)
    raw=p.stdout.decode('utf-8','replace')
    (OUT/(name+'.json')).write_text(raw,encoding='utf-8')
    assert p.returncode==0,(name,p.stderr)
    parsed=json.loads(raw)
    match=re.search(r'rx_hex=([0-9A-F]*)',parsed['raw'])
    assert match,(name,parsed)
    data=bytes.fromhex(match[1]);packets=[]
    while data:
        assert data[:2]==b'\x55\xaa',(name,data.hex())
        length=int.from_bytes(data[4:6],'big');end=20+length
        packet=data[:end];assert len(packet)==end and packet[-2:]==b'\xff\xfe'
        assert zlib.crc32(packet[2:-6])==int.from_bytes(packet[-6:-2],'big'),name
        packets.append({'command':packet[2],'function':packet[3], 'timestamp':int.from_bytes(packet[6:14],'big'),'payload':packet[14:-6].hex()})
        data=data[end:]
    assert len(packets)==rx//20,(name,packets)
    print(name,packets,flush=True)
    return packets

def snapshot(target):
    """快照"""
    s=META['symbols'];o=META['layouts']['__UartBlock_T'];result={}
    for port in [1,3,4,5]:
        result['uart'+str(port)]={k:target.read32(s['s_Uart%dBlock'%port]+o[k]) for k in ['RxBytes','RxDroppedBytes','RxErrors','RxIdleEvents','RxHalfEvents','RxFullEvents']}
    vals=struct.unpack('<16fI',bytes(target.read_memory_block8(s['g_IMU'],68)))
    result['imu']={'accel':vals[3:6],'angles':vals[9:12],'quaternion':vals[12:16],'norm2':sum(v*v for v in vals[12:16]),'state':vals[16]}
    result['beepEnable']=target.read8(s['s_Beep']+17)
    result['beepPin']=(target.read32(0x58021014)>>5)&1
    result['faults']=[target.read32(0xe000ed28),target.read32(0xe000ed2c)]
    lidar=s['g_LidarState'];layout=META['layouts']['__LidarState_T']
    result['lidar']={'type':target.read32(lidar+layout['currentLidarType'])}
    for key in ['processingBuffer','outputBuffer']:
        address=lidar+layout[key]
        count=target.read32(address+900*12)
        assert count<=900,count
        points=[struct.unpack('<Iff',bytes(target.read_memory_block8(address+i*12,12))) for i in range(min(count,12))]
        result['lidar'][key]={'count':count,'points':points}
    return result

if __name__=='__main__':
    session=ConnectHelper.session_with_chosen_probe(unique_id='002B00223131510339333437',target_override='stm32h743xx',frequency=4000000,connect_mode='attach',options={'cmsis_dap.prefer_v1':True,'resume_on_disconnect':True,'cache.enable_memory':False})
    with session:
        t=session.target;t.resume()
        before=snapshot(t);results={}
        results['basic']=run('basic',literal(frame()))
        stamp=0x0000019ABCDEF123
        results['time_set']=run('time_set',literal(frame(2,stamp)))
        assert stamp <= results['time_set'][0]['timestamp'] < stamp+1000
        results['fragmented']=run('fragmented',literal(frame()),True)
        assert results['fragmented'][0]['timestamp'] >= stamp
        big=frame(payload=bytes(1500))
        results['long1500']=run('long1500',literal(big[:14])+'..string.rep(string.char(0),1500)..'+literal(big[-6:]))
        big=frame(payload=bytes(4084))
        results['maximum4084']=run('maximum4084',literal(big[:14])+'..string.rep(string.char(0),4084)..'+literal(big[-6:]))
        results['burst']=run('burst',literal(frame())+'..string.rep('+literal(frame())+',19)',rx=400)
        results['restore_time']=run('restore_time',literal(frame(2,int(time.time()*1000))))
        time.sleep(1)
        after=snapshot(t)
        result={'before':before,'after':after,'tests':results}
        (OUT/'result.json').write_text(json.dumps(result,indent=2))
        print(json.dumps({'before':before,'after':after},indent=2),flush=True)
        assert after['uart1']['RxDroppedBytes']==before['uart1']['RxDroppedBytes']
        assert after['uart1']['RxErrors']==before['uart1']['RxErrors']
        assert after['uart1']['RxFullEvents']>before['uart1']['RxFullEvents']
        assert after['beepEnable']==0 and after['beepPin']==0
