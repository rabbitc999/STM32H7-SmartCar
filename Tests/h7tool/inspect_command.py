from pathlib import Path
import json,struct,time
from elftools.elf.elffile import ELFFile
from pyocd.core.session import Session
from pyocd.core.helpers import ConnectHelper
boot=Session(None,options={'cmsis_dap.prefer_v1':True})
with Path('STM32H743XIH6/build/clang-debug/stm32_lua_car.elf').open('rb') as f:
 e=ELFFile(f);sy={x.name:x['st_value'] for x in e.get_section_by_name('.symtab').iter_symbols() if x.name};lo={}
 for cu in e.get_dwarf_info().iter_CUs():
  for d in cu.iter_DIEs():
   if d.tag=='DW_TAG_structure_type' and 'DW_AT_name' in d.attributes:
    name=d.attributes['DW_AT_name'].value.decode()
    if name in ['__UartBlock_T','__CMD_T']:lo[name]={c.attributes['DW_AT_name'].value.decode():c.attributes['DW_AT_data_member_location'].value for c in d.iter_children() if c.tag=='DW_TAG_member' and 'DW_AT_name' in c.attributes and 'DW_AT_data_member_location' in c.attributes}
s=ConnectHelper.session_with_chosen_probe(unique_id='002B00223131510339333437',target_override='stm32h743xx',frequency=4000000,connect_mode='attach',options={'cmsis_dap.prefer_v1':True,'resume_on_disconnect':True,'cache.enable_memory':False})
with s:
 t=s.target
 print('ports',{port:{n:t.read32(sy['s_Uart%dBlock'%port]+lo['__UartBlock_T'][n]) for n in ['RxBytes','RxErrors','RxDroppedBytes','TxBytes','TxErrors','TxCompleteEvents']} for port in range(1,8)})
 print('mode',{n:t.read8(sy['g_CMD']+lo['__CMD_T'][n]) for n in ['receiveMode','hexStrictMode']})
 print('stats',t.read_memory_block32(sy['g_CMD_RuntimeStats'],13));print('tick',t.read32(sy['g_RunTimerTicks']))
