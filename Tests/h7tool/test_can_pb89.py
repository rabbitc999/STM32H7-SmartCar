from pathlib import Path
import json,time,subprocess
from pyocd.core.session import Session
from pyocd.core.helpers import ConnectHelper
from elftools.elf.elffile import ELFFile
root=Path.cwd();out=root/'Tests/h7tool/results/can_pb89';out.mkdir(exist_ok=True)
boot=Session(None,options={'cmsis_dap.prefer_v1':True})
s=ConnectHelper.session_with_chosen_probe(unique_id='002B00223131510339333437',target_override='stm32h743xx',frequency=1000000,connect_mode='attach',options={'cmsis_dap.prefer_v1':True,'cmsis_dap.limit_packets':True,'cmsis_dap.deferred_transfers':False,'resume_on_disconnect':True,'cache.enable_memory':False})
with (root/'STM32H743XIH6/build/clang-debug/stm32_lua_car.elf').open('rb') as f:
 sy={x.name:x['st_value'] for x in ELFFile(f).get_section_by_name('.symtab').iter_symbols() if x.name}
R=0x58024400;G=0x58020400;C=0x4000a000;M=0x4000ac00
result={'bitrate':500000,'pins':{'rx':'PB8 AF9','tx':'PB9 AF9'},'firmwareFlashChanged':False}
def lua(name,code):
 """lua"""
 p=out/(name+'.lua');p.write_text(code,encoding='ascii')
 r=subprocess.run([str(root/'cpp/build/h7tool_mcp.exe'),'--lua-file',str(p)],capture_output=True,text=True,encoding='utf-8',errors='replace',timeout=25)
 (out/(name+'.txt')).write_text(r.stdout+'\n'+r.stderr,encoding='utf-8');print(name,r.stdout,r.stderr,flush=True)
 assert r.returncode==0,(name,r.returncode)
 return r.stdout
with s:
 t=s.target;t.resume()
 # 读取
 def rd(o):return t.read32(C+o)
 # 写入
 def wr(o,v):t.write32(C+o,v)
 def wait(pred,label,seconds=1):
  """等待"""
  end=time.monotonic()+seconds
  while not pred():
   if time.monotonic()>end:raise TimeoutError(label)
   time.sleep(.005)
 # 快照
 def snap():return {'tick':t.read32(sy['g_RunTimerTicks']),'frames':t.read32(sy['g_GUIFrameCount']),'faults':[t.read32(0xe000ed28),t.read32(0xe000ed2c)]}
 saved={a:t.read32(a) for a in [R+0x50,R+0xec,R+0xe0,G,G+4,G+8,G+12,G+0x24]}
 assert not saved[R+0xec]&256,'FDCAN already active; preserve existing owner'
 result['before']=snap();result['initialGPIO']={hex(a):hex(v) for a,v in saved.items()};result['hseReady']=bool(t.read32(R)&(1<<17));assert result['hseReady']
 def config(loop):
  """配置"""
  t.write32(R+0x94,t.read32(R+0x94)|256);t.write32(R+0x94,t.read32(R+0x94)&~256)
  wr(0x18,1);wait(lambda:rd(0x18)&1,'INIT');wr(0x18,3)
  wr(0x1c,(4<<16)|(6<<8)|1|(1<<25)) # HSE 25MHz / 5 / (1+7+2) = 500k, SJW=2
  wr(0x54,0);wr(0x5c,0);wr(0x80,3);wr(0x84,0);wr(0x88,0);wr(0x90,0x1fffffff)
  wr(0xa0,8<<16);wr(0xb0,0);wr(0xbc,0);wr(0xc0,128|(1<<16));wr(0xc8,0);wr(0xf0,0)
  t.write_memory_block32(M,[0]*36)
  if loop:wr(0x18,3|32|128|64);wr(0x10,16);wr(0x18,32|128|64)
  else:wr(0x18,64) # single-shot, no retry flood on missing ACK
  wait(lambda:not rd(0x18)&1,'START');time.sleep(.03)
 def send(id,data,ext=False):
  """发送"""
  b=bytes(data).ljust(8,b'\0');h=id|(1<<30) if ext else id<<18
  t.write_memory_block32(M+128,[h,len(data)<<16,int.from_bytes(b[:4],'little'),int.from_bytes(b[4:],'little')]);wr(0xd0,1)
  wait(lambda:not rd(0xcc)&1,'TX completion')
  return {'occurred':bool(rd(0xd8)&1),'ecr':rd(0x40),'psr':rd(0x44),'ir':rd(0x50)}
 def receive():
  """接收"""
  status=rd(0xa4)
  if not status&127:return None
  index=(status>>8)&63;a=t.read_memory_block32(M+index*16,4);ext=bool(a[0]&(1<<30));n=(a[1]>>16)&15
  frame={'id':a[0]&0x1fffffff if ext else (a[0]>>18)&0x7ff,'extended':ext,'data':list((a[2].to_bytes(4,'little')+a[3].to_bytes(4,'little'))[:n])};wr(0xa8,index);return frame
 try:
  t.write32(R+0xe0,t.read32(R+0xe0)|2);t.write32(R+0x50,t.read32(R+0x50)&~(3<<28));t.write32(R+0xec,t.read32(R+0xec)|256)
  t.write32(G,(t.read32(G)&~(15<<16))|(10<<16));t.write32(G+4,t.read32(G+4)&~(3<<8));t.write32(G+8,t.read32(G+8)|(15<<16));t.write32(G+12,t.read32(G+12)&~(15<<16));t.write32(G+0x24,(t.read32(G+0x24)&~255)|0x99)
  config(True);checks=[]
  for ext in (False,True):
   for data in ([],[0xa5],[0,0x11,0x22,0x33,0x44,0x55,0xaa,0xff]):
    id=0x1abc123 if ext else 0x5a1;tx=send(id,data,ext);wait(lambda:rd(0xa4)&127,'loopback RX');rx=receive();assert rx=={'id':id,'extended':ext,'data':data},rx;assert tx['occurred'];checks.append({'tx':tx,'rx':rx})
  result['loopback']=checks;print('LOOPBACK PASS',len(checks),flush=True)
  config(False)
  code='print("H7_TEST_BEGIN")\ncan_bus("open",0,8,500000,500000)\ncan_bus("send",0,0,0x5A2,"\\x00\\x11\\x22\\x33\\x44\\x55\\xAA\\xFF")\ndelayms(20)\ncan_bus("send",1,0,0x1ABC124,"\\xA5")\ndelayms(20)\ncan_bus("send",0,0,0x5A3,"")\nprint("sent")\nlocal d,n,id,ty,ok=can_bus("recive",5000)\nprint("ok="..tostring(ok).." len="..tostring(n).." id="..tostring(id))\nif d then local h="";for i=1,#d do h=h..string.format("%02X",string.byte(d,i)) end;print("hex="..h) end\ncan_bus("close")\nprint("H7_TEST_END")\n'
  script=out/'h7_duplex.lua';script.write_text(code,encoding='ascii')
  proc=subprocess.Popen([str(root/'cpp/build/h7tool_mcp.exe'),'--lua-file',str(script)],stdout=subprocess.PIPE,stderr=subprocess.PIPE)
  incoming=[];deadline=time.monotonic()+4
  while time.monotonic()<deadline:
   frame=receive()
   if frame:incoming.append(frame)
   if len(incoming)>=3:break
   time.sleep(.005)
  result['h7ToBoard']=incoming;print('WIRE RX',incoming,flush=True)
  result['boardToH7Tx']=send(0x5a4,[0x10,0x20,0,0xff,0x5a,0xa5,0x7e,0x81]);print('WIRE TX',result['boardToH7Tx'],flush=True)
  stdout,stderr=proc.communicate(timeout=15);result['h7ReceiveOutput']=stdout.decode('utf-8',errors='replace');result['h7Error']=stderr.decode('utf-8',errors='replace');print('H7',result['h7ReceiveOutput'],result['h7Error'],flush=True)
  result['externalPassed']=len(incoming)==3 and result['boardToH7Tx']['occurred'] and '102000FF5AA57E81' in result['h7ReceiveOutput']
  result['busStatus']={hex(o):rd(o) for o in [0x18,0x1c,0x40,0x44,0x50,0xa4]}
 finally:
  wr(0x18,rd(0x18)|1);time.sleep(.01)
  t.write32(R+0x94,t.read32(R+0x94)|256);t.write32(R+0x94,t.read32(R+0x94)&~256)
  for addr,mask in [(G,15<<16),(G+4,3<<8),(G+8,15<<16),(G+12,15<<16),(G+0x24,255),(R+0x50,3<<28),(R+0xec,256),(R+0xe0,2)]:t.write32(addr,(t.read32(addr)&~mask)|(saved[addr]&mask))
  time.sleep(1);result['after']=snap();(out/'result.json').write_text(json.dumps(result,indent=2));print('RESULT',json.dumps(result),flush=True)
