"""Exercise C++ command framework over physical USART1 through H7TOOL."""
from pathlib import Path
import json,re,subprocess,time,zlib
from elftools.elf.elffile import ELFFile
from pyocd.core.session import Session
from pyocd.core.helpers import ConnectHelper
from live_uart_test import ROOT,frame,literal
bootstrap=Session(None,options={'cmsis_dap.prefer_v1':True})
OUT=ROOT/'Tests/h7tool/results/live_command_cpp';OUT.mkdir(exist_ok=True)
with (ROOT/'STM32H743XIH6/build/clang-debug/stm32_lua_car.elf').open('rb') as f:
 e=ELFFile(f);sy={s.name:s['st_value'] for s in e.get_section_by_name('.symtab').iter_symbols() if s.name};strictOffset=None
 for cu in e.get_dwarf_info().iter_CUs():
  for d in cu.iter_DIEs():
   if d.tag=='DW_TAG_structure_type' and 'DW_AT_name' in d.attributes and d.attributes['DW_AT_name'].value==b'__CMD_T':
    for m in d.iter_children():
     if 'DW_AT_name' in m.attributes and m.attributes['DW_AT_name'].value==b'hexStrictMode':strictOffset=m.attributes['DW_AT_data_member_location'].value
names=['capacity','usedBytes','peakBytes','liveBlocks','allocationFailures','invalidFrees','hexFrames','stringLines','crcErrors','stringOverflows','timeouts','reentryRejected','transmitRejected']
def run(name,data,split=False):
 """运行"""
 expression=literal(data)
 if b'x'*32 in data:
  start=data.index(b'x'*32);end=start
  while end<len(data) and data[end]==120:end+=1
  expression=literal(data[:start])+'..string.rep("x",'+str(end-start)+')..'+literal(data[end:])
 script='print("H7_TEST_BEGIN")\nuart_cfg(1,115200,0,8,1)\nlocal s='+expression+'\n'
 script+=('for i=1,#s do uart_send(1,string.sub(s,i,i)) end\n' if split else 'uart_send(1,s)\n')
 script+='local s="" for j=1,6 do local n,c=uart_recive(1,1024,100) s=s..c end\nlocal h="" for i=1,#s do h=h..string.format("%02X",string.byte(s,i)) end\nprint("rx_hex="..h)\nprint("H7_TEST_END")\n'
 assert len(script.encode())<=1005,(name,len(script))
 path=OUT/(name+'.lua');path.write_text(script)
 p=subprocess.run([str(ROOT/'cpp/build/h7tool_mcp.exe'),'--lua-file',str(path)],capture_output=True,timeout=12)
 assert p.returncode==0,p.stderr
 (OUT/(name+'.json')).write_bytes(p.stdout);raw=json.loads(p.stdout)['raw'];m=re.search(r'rx_hex=([0-9A-F]*)',raw);assert m,raw
 return bytes.fromhex(m[1])
def packet(data):
 """数据包"""
 start=data.index(b'\x55\xaa');data=data[start:];n=int.from_bytes(data[4:6],'big');data=data[:20+n]
 assert data[-2:]==b'\xff\xfe' and zlib.crc32(data[2:-6])==int.from_bytes(data[-6:-2],'big')
 return data
s=ConnectHelper.session_with_chosen_probe(unique_id='002B00223131510339333437',target_override='stm32h743xx',frequency=4000000,connect_mode='attach',options={'cmsis_dap.prefer_v1':True,'resume_on_disconnect':True,'cache.enable_memory':False})
with s:
 t=s.target;t.resume()
 def stats():
  """stats"""
  time.sleep(.08);r=dict(zip(names,t.read_memory_block32(sy['g_CMD_RuntimeStats'],13)))
  r['guiFrames']=t.read32(sy['g_GUIFrameCount']);r['faults']=[t.read32(a) for a in (0xe000ed28,0xe000ed2c)]
  return r
 before=stats();strictAddress=sy['g_CMD']+strictOffset;previous=t.read8(strictAddress)
 results={}
 try:
  t.write8(strictAddress,previous|1)
  response=run('string_arguments',b'test "hello world" 0x12 0b11 -2.5\r\n',True)
  assert all(x in response for x in [b'hello world',b'18.00',b'3.00',b'-2.50']),response
  results['stringArguments']=response.decode('gbk',errors='replace')
  start=stats();response=run('mixed',b'test 7\n'+frame()+b'test 8\n')
  assert b'7.00' in response and b'8.00' in response and packet(response)[2:4]==b'\x00\x00',response
  end=stats();assert end['stringLines']-start['stringLines']==2 and end['hexFrames']-start['hexFrames']==1
  results['mixed']='two strings and one CRC-valid HEX response'
  start=stats();bad=bytearray(frame(payload=b'test 9\n'));bad[6]^=1;response=run('bad_crc',bad)
  p=packet(response);assert p[3]==1 and p[14]==255 and len(p)==29
  end=stats();assert end['stringLines']==start['stringLines'] and end['crcErrors']==start['crcErrors']+1
  results['badCRC']='error response; payload was not executed as text'
  start=stats()
  # Generate the overflowing line in Lua, keeping the uploaded script under 1005 bytes.
  response=run('overflow',b'test '+b'x'*300+b'\ntest 7\n',False);assert b'7.00' in response
  end=stats();assert end['stringOverflows']==start['stringOverflows']+1 and end['stringLines']==start['stringLines']+1
  results['overflow']='whole overflowing line discarded; next command executed'
  start=stats();response=run('partial_timeout',b'test 99');assert response==b''
  time.sleep(1.1);end=stats();assert end['timeouts']==start['timeouts']+1 and end['liveBlocks']==0
  response=run('after_timeout',b'test 3\n');assert b'3.00' in response
  results['timeout']='foreground poll released incomplete line; next command executed'
  for i in range(10):
   response=run('alternating_%02d'%i,frame()+b'test 1\n');assert b'1.00' in response and packet(response)[3]==0
  results['alternating']='10 HEX/string pairs'
 finally:t.write8(strictAddress,previous)
 after=stats()
 assert after['liveBlocks']==0 and after['usedBytes']==0 and after['faults']==[0,0]
 assert after['allocationFailures']==before['allocationFailures'] and after['invalidFrees']==before['invalidFrees']
 assert after['transmitRejected']==before['transmitRejected'] and after['guiFrames']>before['guiFrames']
 result={'before':before,'after':after,'tests':results};(OUT/'result.json').write_text(json.dumps(result,indent=2),encoding='utf-8');print(json.dumps(result,indent=2),flush=True)
