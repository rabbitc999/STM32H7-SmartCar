"""Physical W25Q64/FatFs regression through USART1; no SDMMC or USB test."""
from pathlib import Path
from datetime import datetime
import json,time,re
from elftools.elf.elffile import ELFFile
from pyocd.core.session import Session
from pyocd.core.helpers import ConnectHelper
from storage_command import command,out,root
boot=Session(None,options={'cmsis_dap.prefer_v1':True})
with (root/'STM32H743XIH6/build/clang-debug/stm32_lua_car.elf').open('rb') as f:
 sy={x.name:x['st_value'] for x in ELFFile(f).get_section_by_name('.symtab').iter_symbols() if x.name}
assert not any(n in sy for n in ['SDMMC_SD_Init','SDMMC_ReadDisk','SDMMC_WriteDisk','g_SdHandle'])
s=ConnectHelper.session_with_chosen_probe(unique_id='002B00223131510339333437',target_override='stm32h743xx',frequency=1000000,connect_mode='attach',options={'cmsis_dap.prefer_v1':True,'resume_on_disconnect':True,'cache.enable_memory':False})
result={};path='0:/W25T'+datetime.now().strftime('%M%S')+'.BIN';result['testPath']=path
with s:
 t=s.target;t.resume()
 def snap():
  """快照"""
  r={n:t.read32(sy[n]) for n in ['g_StoragePhase','g_StorageOffset','g_StorageResult','g_StorageMaxStepMs','g_StorageGuardCRC','g_GUIFrameCount','g_GUITransferErrors','g_RunTimerTicks']}
  r['faults']=[t.read32(a) for a in [0xe000ed28,0xe000ed2c]]
  return r
 result['before']=snap()
 info=command('storage info','info');assert b'JEDEC=EF4017' in info and b'mount_result=0' in info and b'erase_sectors=1' in info
 result['info']=info.decode('ascii')
 bounds=command('storage bounds','bounds');assert b'bounds=4/4/4/4' in bounds
 print('Read-only guard before file writes',flush=True)
 guard=command('storage guard','guard_before',40);assert b'storage PASS' in guard
 result['guardBefore']=snap();assert result['guardBefore']['g_StoragePhase']==0
 test=command('storage test '+path,'file_test',6);assert b'storage PASS' in test,test
 result['fileTest']=snap();assert result['fileTest']['g_StorageResult']==0 and result['fileTest']['g_StorageOffset']==12866
 existing=command('storage test '+path,'existing_refused',2);assert b'storage FAIL result=8' in existing
 print('Reset and wait for normal startup',flush=True)
 t.reset();t.resume();time.sleep(18)
 verify=command('storage verify '+path,'after_reset_verify',3);assert b'storage PASS' in verify,verify
 result['afterResetVerify']=snap()
 print('Read-only guard after file writes',flush=True)
 guard=command('storage guard','guard_after',40);assert b'storage PASS' in guard
 result['guardAfter']=snap();assert result['guardAfter']['g_StorageGuardCRC']==result['guardBefore']['g_StorageGuardCRC']
 # Remove only the uniquely named test file created by this run.
 cleanup=command('rm '+path,'cleanup');assert path.encode() in cleanup
 command('ls 0:/','after_ls')
 result['after']=snap();assert result['after']['faults']==[0,0] and result['after']['g_GUITransferErrors']==0
 assert result['after']['g_GUIFrameCount']>result['afterResetVerify']['g_GUIFrameCount']
 result['passed']=True
(out/'result.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
print(json.dumps(result,indent=2),flush=True)
