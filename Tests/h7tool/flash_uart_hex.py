"""Back up H743 internal flash, program the CMake image and capture peripherals."""
from pathlib import Path
import csv, hashlib, json, struct, time, sys
from datetime import datetime, timezone, timedelta
from elftools.elf.elffile import ELFFile
from pyocd.core.helpers import ConnectHelper
from pyocd.core.session import Session
probe_options_session = Session(None, options={"cmsis_dap.prefer_v1": True})
from pyocd.flash.file_programmer import FileProgrammer

ROOT=Path(__file__).resolve().parents[2]
FW=ROOT/'STM32H743XIH6'
IMAGE=FW/'build/clang-debug/stm32_lua_car.elf'
OUT=ROOT/'Tests/h7tool/results'/datetime.now(timezone(timedelta(hours=8))).strftime('h743_uart_%Y%m%d_%H%M%S')
OUT.mkdir(parents=True)
with IMAGE.open('rb') as f:
    elf=ELFFile(f)
    symbols={s.name:s['st_value'] for s in elf.get_section_by_name('.symtab').iter_symbols() if s.name}
    layouts={}
    for cu in elf.get_dwarf_info().iter_CUs():
        for die in cu.iter_DIEs():
            if die.tag!='DW_TAG_structure_type' or 'DW_AT_name' not in die.attributes:continue
            name=die.attributes['DW_AT_name'].value.decode()
            if name not in ['__UartBlock_T','__ImuControl_T','Beep_T','__LidarState_T']:continue
            members={}
            for child in die.iter_children():
                if child.tag=='DW_TAG_member' and 'DW_AT_name' in child.attributes and 'DW_AT_data_member_location' in child.attributes:
                    members[child.attributes['DW_AT_name'].value.decode()]=child.attributes['DW_AT_data_member_location'].value
            if members:layouts[name]=members
print('Output',OUT,flush=True)
metadata={'image':str(IMAGE),'imageSha256':hashlib.sha256(IMAGE.read_bytes()).hexdigest(),'symbols':{k:v for k,v in symbols.items() if k in ['g_IMU','g_LidarState','s_Beep','s_Uart1Block','s_Uart2Block','s_Uart3Block','s_Uart4Block','s_Uart5Block','g_RunTimerTicks']},'layouts':layouts}
session=ConnectHelper.session_with_chosen_probe(unique_id='002B00223131510339333437',target_override='stm32h743xx',frequency=1000000,connect_mode='halt',options={'cmsis_dap.prefer_v1':True,'resume_on_disconnect':True,'chip_erase':'sector','cache.enable_memory':False})
assert session
with session:
    t=session.target
    t.halt()
    t.write32(0x5c001054, t.read32(0x5c001054) | (1 << 18)) # Freeze IWDG1 during backup/programming halt.
    chip=t.read32(0x5c001000);size=t.read16(0x1ff1e880)
    print('Target',hex(chip),'Flash KiB',size,flush=True)
    assert chip&0xfff==0x450 and size==2048,(chip,size)
    metadata.update(chipId=hex(chip),flashKiB=size)
    if '--monitor' not in sys.argv:
        backup=bytearray()
        for offset in range(0,size*1024,16384):
            backup.extend(t.read_memory_block8(0x08000000+offset,16384))
            if offset%(256*1024)==0:print('Backup',offset//1024,'KiB',flush=True)
        (OUT/'original_flash.bin').write_bytes(backup)
        metadata['backupSha256']=hashlib.sha256(backup).hexdigest()
        (OUT/'metadata.json').write_text(json.dumps(metadata,indent=2),encoding='utf-8')
        print('Backup complete; programming',flush=True)
        t.reset_and_halt()
        t.write32(0xe000ed94,0) # inherited MPU must not constrain the RAM flash algorithm
        t.write32(0xe000e010,0)
        FileProgrammer(session).program(str(IMAGE))
    binary=IMAGE.with_suffix('.bin').read_bytes()
    actual=bytes(t.read_memory_block8(0x08000000,len(binary)))
    assert actual==binary,'Flash readback mismatch'
    metadata['flashVerified']=True
    t.reset_and_halt();t.resume()
    records=[];start=time.monotonic()
    while time.monotonic()-start<18:
        time.sleep(.5)
        row={'elapsed':round(time.monotonic()-start,3),'tick':t.read32(symbols['g_RunTimerTicks'])}
        for name in ['g_GUIFrameCount','g_GUILastFrameUs','g_GUIMaxFrameUs','g_GUILastServiceUs','g_GUIMaxServiceUs','g_GUITransferBytes','g_GUIDirtyBands','g_GUISkippedBands','g_GUIAllocationFailures','g_GUIInvalidFrees','g_GUITransferErrors']:
            if name in symbols: row[name]=t.read32(symbols[name])
        raw=bytes(t.read_memory_block8(symbols['g_IMU'],68))
        values=struct.unpack('<16fI',raw)
        row.update(zip('gx gy gz ax ay az mx my mz pitch roll yaw q0 q1 q2 q3 imuState'.split(),values))
        row['quatNorm2']=sum(x*x for x in values[12:16])
        offsets=layouts['__UartBlock_T']
        for name in ['s_Uart1Block','s_Uart2Block','s_Uart3Block','s_Uart4Block','s_Uart5Block']:
            for field in ['RxBytes','RxDroppedBytes','RxErrors','RxIdleEvents','RxHalfEvents','RxFullEvents']:
                row[name+'_'+field]=t.read32(symbols[name]+offsets[field])
        row['beepEnable']=t.read8(symbols['s_Beep']+17)
        row['beepPin']=(t.read32(0x58021014)>>5)&1
        row['faultCFSR']=t.read32(0xe000ed28);row['faultHFSR']=t.read32(0xe000ed2c)
        records.append(row)
        if len(records)%4==0:print(json.dumps({k:row[k] for k in ['elapsed','tick','imuState','ax','ay','az','quatNorm2','s_Uart5Block_RxBytes','beepEnable','beepPin','faultCFSR']}),flush=True)
    with (OUT/'telemetry.csv').open('w',newline='',encoding='utf-8') as f:
        writer=csv.DictWriter(f,fieldnames=records[0]);writer.writeheader();writer.writerows(records)
    metadata['lastTelemetry']=records[-1]
    metadata['dma1Stream0']={hex(o):hex(t.read32(0x40020010+o)) for o in [0,4,8,12]}
    metadata['pc']=None
    t.halt();metadata['pc']=hex(t.read_core_register('pc'));t.resume()
    (OUT/'metadata.json').write_text(json.dumps(metadata,indent=2),encoding='utf-8')
assert records[-1]['faultCFSR']==0 and records[-1]['faultHFSR']==0, 'Target faulted; inspect saved telemetry'
assert records[-1].get('g_GUIFrameCount',0)>0, 'GUI did not run'
print('RESULT',OUT,flush=True)
