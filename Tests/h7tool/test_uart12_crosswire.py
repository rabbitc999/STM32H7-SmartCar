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
rows=[]
with s:
 t=s.target;t.resume();time.sleep(.1);t.halt()
 rxTask=t.read32(sy['g_UartRxTask']);txTask=t.read32(sy['g_UartTxTask'])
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
  for src,dst in [(1,2),(2,1)]:
   sb=sy['s_Uart%dBlock'%src];db=sy['s_Uart%dBlock'%dst]
   for trial in range(3):
    txa,tx=fifo(sb,'TxFIFO');rxa,rx=fifo(db,'RxFIFO');assert tx['start']==tx['end']
    w32(rxa+q['start'],rx['end']);before=counters(db);txbefore=counters(sb)
    payload=bytes((i*37+trial*61+src)%256 for i in range(1500))
    for i in range(0,len(payload)):
     a=tx['buffer']+(tx['end']+i)%tx['size']
     if i==0 or a%32==0:clean(a,min(32,len(payload)-i))
     t.write8(a,payload[i])
    w32(txa+q['end'],(tx['end']+len(payload))%tx['size']);wake(txTask);t.resume();time.sleep(.35);t.halt()
    _,rx=fifo(db,'RxFIFO');length=(rx['end']-rx['start'])%rx['size'];assert length==len(payload),(src,dst,trial,length,before,counters(db),txbefore,counters(sb),fifo(sb,'TxFIFO'),t.read32(txTask+task['systemState']))
    actual=bytes(t.read_memory_block8(rx['buffer'],rx['size']));actual=(actual[rx['start']:]+actual[:rx['start']])[:length]
    assert actual==payload,(src,dst,trial,'content mismatch')
    after=counters(db);txafter=counters(sb)
    delta={k:after[k]-before[k] for k in before};td={k:txafter[k]-txbefore[k] for k in txbefore}
    assert delta['RxBytes']==1500 and delta['RxDroppedBytes']==0 and delta['RxErrors']==0
    assert td['TxBytes']==1500 and td['TxCompleteEvents']==2 and td['TxErrors']==0
    rows.append({'source':src,'destination':dst,'trial':trial,'bytes':length,'sha256':hashlib.sha256(actual).hexdigest(),'rxDelta':delta,'txDelta':td});print(src,'->',dst,trial,'PASS',flush=True)
    w32(rxa+q['start'],rx['end'])
 finally:
  w32(sy['g_UartRxTask'],rxTask);wake(rxTask);t.resume()
Path('Tests/h7tool/results/uart12_crosswire.json').write_text(json.dumps(rows,indent=2))
