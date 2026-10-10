from pathlib import Path
import json,time
from elftools.elf.elffile import ELFFile
from pyocd.core.session import Session
from pyocd.core.helpers import ConnectHelper
boot=Session(None,options={'cmsis_dap.prefer_v1':True})
p=Path('STM32H743XIH6/build/clang-debug/stm32_lua_car.elf')
with p.open('rb') as f:symbols={s.name:s['st_value'] for s in ELFFile(f).get_section_by_name('.symtab').iter_symbols() if s.name}
s=ConnectHelper.session_with_chosen_probe(unique_id='002B00223131510339333437',target_override='stm32h743xx',frequency=4000000,connect_mode='attach',blocking=False,options={'cmsis_dap.prefer_v1':True,'resume_on_disconnect':True,'cache.enable_memory':False})
with s:
 t=s.target;t.halt()
 try:
  r={'registers':{n:hex(t.read_core_register(n)) for n in ['pc','lr','sp','xpsr','primask','basepri']},'faults':{hex(a):hex(t.read32(a)) for a in [0xe000ed28,0xe000ed2c,0xe000ed34,0xe000ed38,0x580244d0]},'globals':{n:t.read32(a) for n,a in symbols.items() if n in ['uwTick','g_SleepFlag','g_GUIFrameCount','g_GUIMaxServiceUs','g_GUITransferErrors','g_GUIAllocationFailures','g_KeyScanCount','g_RunTick','g_GUICaptureState']}}
  print(json.dumps(r),flush=True)
  sp=int(r['registers']['sp'],16);count=min(32,max(0,(0x20020000-sp)//4)) if 0x20000000<=sp<0x20020000 else 0
  r['stack']=[hex(x) for x in t.read_memory_block32(sp,count)] if count else []
  Path('Tests/h7tool/results/gui_stall.json').write_text(json.dumps(r,indent=2))
 finally:t.resume()
 for i in range(4):
  time.sleep(1);print({n:t.read32(symbols[n]) for n in ['uwTick','g_GUIFrameCount','g_KeyScanCount'] if n in symbols},flush=True)
