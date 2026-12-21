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

import subprocess,re
rows=[]
listen=Path('Tests/h7tool/results/live_uart2/tx_listen.lua')
listen.write_text('print("H7_TEST_BEGIN")\nuart_cfg(1,115200,0,8,1)\nlocal left=1500 while left>0 do local count=math.min(left,250) local n,s=uart_recive(1,count,1000) local h="" for i=1,#s do h=h..string.format("%02X",string.byte(s,i)) end print("rx_hex="..h) left=left-count end\nprint("H7_TEST_END")\n')
with s:
 t=s.target;t.resume();time.sleep(.1)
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
 for trial in range(3):
  proc=subprocess.Popen(['cpp/build/h7tool_mcp.exe','--lua-file',str(listen)],stdout=subprocess.PIPE,stderr=subprocess.PIPE)
  time.sleep(2);t.halt()
  try:
   b=sy['s_Uart1Block'];a,tx=fifo(b,'TxFIFO');before=counters(b)
   assert tx['start']==tx['end']
   payload=bytes((i*37+trial*61)%256 for i in range(1500))
   clean(tx['buffer'],tx['size'])
   count=min(len(payload),tx['size']-tx['end'])
   t.write_memory_block8(tx['buffer']+tx['end'],payload[:count])
   if count<len(payload):t.write_memory_block8(tx['buffer'],payload[count:])
   w32(a+q['end'],(tx['end']+len(payload))%tx['size']);wake(t.read32(sy['g_UartTxTask']))
  finally:t.resume()
  stdout,stderr=proc.communicate(timeout=12);assert proc.returncode==0,stderr
  raw=json.loads(stdout)['raw'];m=re.findall(r'rx_hex=([0-9A-F]*)',raw);assert m,raw
  actual=bytes.fromhex(''.join(m));assert actual==payload,(trial,len(actual))
  after=counters(b);delta={k:after[k]-before[k] for k in before}
  assert delta['TxBytes']==1500 and delta['TxCompleteEvents']==2 and delta['TxErrors']==0,delta
  rows.append({'trial':trial,'bytes':len(actual),'delta':delta,'sha256':hashlib.sha256(actual).hexdigest()});print('TX1500',trial,'PASS',flush=True)
Path('Tests/h7tool/results/uart1_tx_dma.json').write_text(json.dumps(rows,indent=2))
