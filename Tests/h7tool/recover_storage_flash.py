"""Recover the current image after a failed SWD transfer; preserve existing full backups."""
from pathlib import Path
import hashlib,json,time
from pyocd.core.session import Session
from pyocd.core.helpers import ConnectHelper
from pyocd.flash.file_programmer import FileProgrammer
root=Path(__file__).resolve().parents[2];fw=root/'STM32H743XIH6/build/clang-debug'
backup=root/'Tests/h7tool/results/h743_uart_20261010_152035/original_flash.bin'
assert backup.stat().st_size==2097152
boot=Session(None,options={'cmsis_dap.prefer_v1':True})
s=ConnectHelper.session_with_chosen_probe(unique_id='002B00223131510339333437',target_override='stm32h743xx',frequency=1000000,connect_mode='halt',options={'cmsis_dap.prefer_v1':True,'cmsis_dap.limit_packets':True,'cmsis_dap.deferred_transfers':False,'resume_on_disconnect':True,'cache.enable_memory':False,'chip_erase':'sector'})
with s:
 t=s.target;t.reset_and_halt();t.write32(0x5c001054,t.read32(0x5c001054)|(1<<18))
 t.write32(0xe000ed94,0);t.write32(0xe000e010,0)
 assert t.read16(0x1ff1e880)==2048
 print('Recovery programming; full backup preserved:',backup,flush=True)
 FileProgrammer(s, smart_flash=False, keep_unwritten=False).program(str(fw/'stm32_lua_car.elf'))
 expected=(fw/'stm32_lua_car.bin').read_bytes();actual=bytearray()
 for i in range(0,len(expected),1024):actual.extend(t.read_memory_block8(0x08000000+i,min(1024,len(expected)-i)))
 assert actual==expected
 print('Full image verified',flush=True);t.reset();t.resume();time.sleep(18)
 (root/'Tests/h7tool/results/w25q64/recovery.json').write_text(json.dumps({'verified':True,'imageSha256':hashlib.sha256(expected).hexdigest(),'backup':str(backup)},indent=2))
 print('Recovery complete',flush=True)
