"""Cross-wire USART1/2 raw DMA and FIFO byte-for-byte regression."""
from pathlib import Path
import json,time,hashlib
from elftools.elf.elffile import ELFFile
from pyocd.core.session import Session
from pyocd.core.helpers import ConnectHelper
boot=Session(None,options={'cmsis_dap.prefer_v1':True})
with Path('STM32H743XIH6/build/clang-debug/stm32_lua_car.elf').open('rb') as f:
 e=ELFFile(f);sy={s.name:s['st_value'] for s in e.get_section_by_name('.symtab').iter_symbols() if s.name};lo={}
 for cu in e.get_dwarf_info().iter_CUs():
  for d in cu.iter_DIEs():
   if d.tag=='DW_TAG_structure_type' and 'DW_AT_name' in d.attributes:
    n=d.attributes['DW_AT_name'].value.decode()
    if n in ['__UartBlock_T','__FIFO_T','tagTask_T']:lo[n]={c.attributes['DW_AT_name'].value.decode():c.attributes['DW_AT_data_member_location'].value for c in d.iter_children() if c.tag=='DW_TAG_member' and 'DW_AT_name' in c.attributes and 'DW_AT_data_member_location' in c.attributes}
u=lo['__UartBlock_T'];q=lo['__FIFO_T'];task=lo['tagTask_T']
s=ConnectHelper.session_with_chosen_probe(unique_id='002B00223131510339333437',target_override='stm32h743xx',frequency=4000000,connect_mode='attach',options={'cmsis_dap.prefer_v1':True,'resume_on_disconnect':True,'cache.enable_memory':False})

import subprocess
rows=[]
with s:
 t=s.target;t.resume();time.sleep(.1);t.halt()
 rxTask=t.read32(sy['g_UartRxTask'])
 def clean(a,n):
  """清理"""
  for x in range(a&~31,(a+n+31)&~31,32):t.write32(0xe000ef70,x)
 # 写 32 位
 def w32(a,v):clean(a,4);t.write32(a,v)
 def fifo(b,name):
  """FIFO"""
  a=b+u[name];return a,{n:t.read32(a+o) for n,o in q.items()}
 def wake(a):
  """唤醒"""
  w32(a+task['systemState'],1);clean(a+task['realPeriod'],2);t.write16(a+task['realPeriod'],1)
 # 计数器
 def counters(b):return {n:t.read32(b+u[n]) for n in ['RxBytes','RxDroppedBytes','RxErrors','RxIdleEvents','RxHalfEvents','RxFullEvents','TxBytes','TxErrors','TxDroppedBytes','TxCompleteEvents']}
 try:
  w32(sy['g_UartRxTask'],0);w32(rxTask+task['systemState'],3)
  b=sy['s_Uart6Block']
  for length in [20,511,512,1023,1024,1500,1800]:
   a,rx=fifo(b,'RxFIFO');w32(a+q['start'],rx['end']);before=counters(b)
   payload=bytes((i*37+length)%256 for i in range(length))
   text='print("H7_TEST_BEGIN")\nuart_cfg(1,115200,0,8,1)\nlocal s="" for i=0,'+str(length-1)+' do s=s..string.char((i*37+'+str(length)+')%256) end\nuart_send(1,s)\nprint("H7_TEST_END")\n'
   path=Path('Tests/h7tool/results/uart6_send.lua');path.write_text(text)
   t.resume()
   p=subprocess.run(['cpp/build/h7tool_mcp.exe','--lua-file',str(path)],capture_output=True,timeout=12)
   time.sleep(.1);t.halt();assert p.returncode==0,p.stderr
   _,rx=fifo(b,'RxFIFO');received=(rx['end']-rx['start'])%rx['size'];after=counters(b)
   assert received==length,(length,received,before,after)
   raw=bytes(t.read_memory_block8(rx['buffer'],rx['size']));raw=(raw[rx['start']:]+raw[:rx['start']])[:received]
   assert raw==payload,(length,'data mismatch')
   delta={k:after[k]-before[k] for k in before};assert delta['RxDroppedBytes']==0 and delta['RxErrors']==0,delta
   rows.append({'bytes':length,'sha256':hashlib.sha256(raw).hexdigest(),'delta':delta});print('USART6 RX',length,'PASS',flush=True)
   w32(a+q['start'],rx['end'])
 finally:
  w32(sy['g_UartRxTask'],rxTask);wake(rxTask);t.resume()
Path('Tests/h7tool/results/uart6_dma_fifo.json').write_text(json.dumps(rows,indent=2))
