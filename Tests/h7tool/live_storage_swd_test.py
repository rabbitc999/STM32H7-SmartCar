"""Run physical W25Q64/FatFs tests by submitting commands through SWD to the foreground RX FIFO.
This does not validate the UART wire or UART RX DMA path.
"""
from pathlib import Path
from datetime import datetime
import json,time,re
from elftools.elf.elffile import ELFFile
from pyocd.core.session import Session
from pyocd.core.helpers import ConnectHelper
root=Path(__file__).resolve().parents[2];out=root/'Tests/h7tool/results/w25q64';out.mkdir(exist_ok=True)
boot=Session(None,options={'cmsis_dap.prefer_v1':True})
with (root/'STM32H743XIH6/build/clang-debug/stm32_lua_car.elf').open('rb') as f:
 elf=ELFFile(f);sy={x.name:x['st_value'] for x in elf.get_section_by_name('.symtab').iter_symbols() if x.name};layout={};task_layout={}
 for cu in elf.get_dwarf_info().iter_CUs():
  for d in cu.iter_DIEs():
   if d.tag=='DW_TAG_structure_type' and 'DW_AT_name' in d.attributes and d.attributes['DW_AT_name'].value==b'__UartBlock_T':
    layout={m.attributes['DW_AT_name'].value.decode():m.attributes['DW_AT_data_member_location'].value for m in d.iter_children() if m.tag=='DW_TAG_member' and 'DW_AT_name' in m.attributes and 'DW_AT_data_member_location' in m.attributes}
   if d.tag=='DW_TAG_structure_type' and 'DW_AT_name' in d.attributes and d.attributes['DW_AT_name'].value==b'tagTask_T':
    task_layout={m.attributes['DW_AT_name'].value.decode():m.attributes['DW_AT_data_member_location'].value for m in d.iter_children() if m.tag=='DW_TAG_member' and 'DW_AT_name' in m.attributes and 'DW_AT_data_member_location' in m.attributes}
assert not any(n in sy for n in ['SDMMC_SD_Init','SDMMC_ReadDisk','SDMMC_WriteDisk','g_SdHandle'])
s=ConnectHelper.session_with_chosen_probe(unique_id='002B00223131510339333437',target_override='stm32h743xx',frequency=1000000,connect_mode='attach',options={'cmsis_dap.prefer_v1':True,'cmsis_dap.limit_packets':True,'cmsis_dap.deferred_transfers':False,'resume_on_disconnect':True,'cache.enable_memory':False})
result={'transport':'SWD injection into foreground UART RX software FIFO; UART physical link not tested'};path='0:/W25T'+datetime.now().strftime('%M%S')+'.BIN';result['testPath']=path
with s:
 t=s.target;t.resume()
 def snap():
  """快照"""
  r={n:t.read32(sy[n]) for n in ['g_StoragePhase','g_StorageOffset','g_StorageResult','g_StorageMaxStepMs','g_StorageGuardCRC','g_GUIFrameCount','g_GUITransferErrors','g_RunTimerTicks']}
  r['faults']=[t.read32(a) for a in [0xe000ed28,0xe000ed2c]];return r
 def text():
  """text"""
  parts=[]
  for n,size in [('s_UartBuffer',256),('s_Uart1TxTempBuffer',1024)]:
   if n in sy:parts.append(bytes(t.read_memory_block8(sy[n],size)).split(b'\0')[0].decode('gbk',errors='replace'))
  return '\n'.join(parts)
 def submit(command):
  """submit"""
  t.halt()
  try:
   fifo=sy['s_Uart1Block']+layout['RxFIFO'];start,end,size,count,esize,buffer=t.read_memory_block32(fifo,6)
   if start!=end:
    pending=bytes(t.read8(buffer+i%size) for i in range(start,start+(end-start+size)%size))
    assert pending==b'storage info\n',pending
    t.write32(fifo,end);start=end
   assert esize==1,esize
   data=(command+'\n').encode('ascii');assert len(data)<size
   for i,b in enumerate(data):t.write8(buffer+(end+i)%size,b)
   t.write32(fifo+4,(end+len(data))%size)
   task=t.read32(sy['g_UartRxTask'])
   t.write32(task+task_layout['systemState'],2) # Task_Enable: READY.
   t.write16(task+task_layout['realPeriod'],0)
  finally:t.resume()
  time.sleep(.3)
  assert t.read32(fifo)==t.read32(fifo+4),'Foreground did not consume debug command'
 def wait(expected=0,timeout=45):
  """等待"""
  deadline=time.monotonic()+timeout
  while t.read32(sy['g_StoragePhase'])!=0 and time.monotonic()<deadline:time.sleep(.25)
  r=snap();print(json.dumps(r),flush=True);assert r['g_StoragePhase']==0 and r['g_StorageResult']==expected,r
  return r
 result['before']=snap()
 submit('storage info');info=text();print(info,flush=True);assert 'mount_result=0' in info and 'JEDEC=EF4017' in info and 'erase_sectors=1' in info,info;result['info']=info
 submit('storage bounds');bounds=text();assert 'bounds=4/4/4/4' in bounds,bounds;result['bounds']=bounds
 print('Guard before writes',flush=True);submit('storage guard');result['guardBefore']=wait()
 print('File write/read/patch/append',flush=True);submit('storage test '+path);result['fileTest']=wait();assert result['fileTest']['g_StorageOffset']==12866
 submit('storage test '+path);result['existingRefused']=wait(8)
 print('Reset and wait 18 s',flush=True);t.reset();t.resume();time.sleep(18)
 submit('storage verify '+path);result['afterResetVerify']=wait()
 print('Guard after writes',flush=True);submit('storage guard');result['guardAfter']=wait()
 assert result['guardBefore']['g_StorageGuardCRC']==result['guardAfter']['g_StorageGuardCRC']
 submit('rm '+path);result['cleanup']=text();assert '成功' in result['cleanup'],result['cleanup']
 submit('ls 0:/');result['listing']=text();assert path.split('/')[-1] not in result['listing']
 result['after']=snap();assert result['after']['faults']==[0,0] and result['after']['g_GUITransferErrors']==0
 assert result['after']['g_GUIFrameCount']>result['afterResetVerify']['g_GUIFrameCount']
 result['passed']=True
(out/'swd_result.json').write_text(json.dumps(result,indent=2,ensure_ascii=False),encoding='utf-8')
print(json.dumps(result,indent=2,ensure_ascii=True),flush=True)
