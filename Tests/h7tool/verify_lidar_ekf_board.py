"""Back up, flash no-actuation bringup build, verify readback and observe boot.

Explicit hardware operation: writes flash and resets the target. Requires a
firmware configured with CAR_BRINGUP_NO_ACTUATION=ON. No motion API calls.
"""
from pathlib import Path
import hashlib,json,time
from datetime import datetime
from h7tool_compat import disable_transfer_block
from pyocd.core.session import Session
from pyocd.core.helpers import ConnectHelper
from pyocd.flash.file_programmer import FileProgrammer
from elftools.elf.elffile import ELFFile

disable_transfer_block()
ROOT=Path(__file__).resolve().parents[2]
BUILD=ROOT/'STM32H743XIH6/build/clang-bringup'
assert 'CAR_BRINGUP_NO_ACTUATION:BOOL=ON' in (BUILD/'CMakeCache.txt').read_text()
OUT=ROOT/'Tests/h7tool/results'/('lidar_ekf_board_'+datetime.now().strftime('%Y%m%d_%H%M%S'))
OUT.mkdir(parents=True,exist_ok=False)
with (BUILD/'stm32_lua_car.elf').open('rb') as stream:
    symbols={s.name:s['st_value'] for s in ELFFile(stream).get_section_by_name('.symtab').iter_symbols() if s.name}
boot=Session(None,options={'cmsis_dap.prefer_v1':True})
session=ConnectHelper.session_with_chosen_probe(unique_id='002B00223131510339333437',target_override='stm32h743xx',frequency=1000000,connect_mode='attach',blocking=False,options={'cmsis_dap.prefer_v1':True,'cmsis_dap.limit_packets':True,'cmsis_dap.deferred_transfers':False,'resume_on_disconnect':False,'cache.enable_memory':False,'chip_erase':'sector'})
assert session
report={'noActuationBuild':True,'output':str(OUT),'flashWritten':False,'readbackVerified':False}
try:
    with session:
        target=session.target
        report['identity']={'cpuid':hex(target.read32(0xe000ed00)),'idcode':hex(target.read32(0x5c001000))}
        assert report['identity']['cpuid']=='0x411fc271'
        assert int(report['identity']['idcode'],16)&0xfff==0x450
        target.halt()
        target.write32(0x5c001054,target.read32(0x5c001054)|(1<<18))
        assert target.read16(0x1ff1e880)==2048
        original=bytearray()
        for offset in range(0,2*1024*1024,1024):
            original.extend(target.read_memory_block8(0x08000000+offset,1024))
            if offset%(256*1024)==0:print('Backup KiB',offset//1024,flush=True)
        backup=OUT/'original_flash.bin';backup.write_bytes(original)
        report['backup']=str(backup);report['backupSha256']=hashlib.sha256(original).hexdigest()
        (OUT/'result.json').write_text(json.dumps(report,indent=2))
        print('Backup complete; programming no-actuation firmware',flush=True)
        target.write32(0xe000ed94,0);target.write32(0xe000e010,0)
        report['programmingAttempted']=True
        (OUT/'result.json').write_text(json.dumps(report,indent=2))
        FileProgrammer(session,smart_flash=False,keep_unwritten=True).program(str(BUILD/'stm32_lua_car.elf'))
        report['flashWritten']=True
        target.halt()
        expected=(BUILD/'stm32_lua_car.bin').read_bytes();actual=bytearray()
        for offset in range(0,len(expected),1024):
            actual.extend(target.read_memory_block8(0x08000000+offset,min(1024,len(expected)-offset)))
        assert actual==expected,'Flash readback mismatch'
        report['readbackVerified']=True;report['imageSha256']=hashlib.sha256(expected).hexdigest()
        print('Readback verified; reset and observe startup',flush=True)
        target.reset();target.resume()
        # 字
        def word(name):return target.read32(symbols[name])
        def snapshot():
            """快照"""
            return {'tick':word('g_RunTimerTicks'),'guiFrames':word('g_GUIFrameCount'),
                'localizationTaskRuns':word('g_LidarLocalizationTaskRuns'),
                'ekfReady':target.read8(symbols['g_ChassisEKF_Ready']),
                'ekfStatus':word('g_ChassisEKF_Status'),
                'ekfEpoch':word('g_ChassisEKF_Epoch'),
                'ekfTimestampWords':target.read_memory_block32(symbols['g_ChassisEKF_TimestampUs'],2),
                'lidarStatus':word('g_LidarLocResult'),
                'faults':[target.read32(0xe000ed28),target.read32(0xe000ed2c)],
                'motorCCR':[target.read32(0x40010434+4*i) for i in range(4)],
                'servoCCER':target.read32(0x40010020),'coreState':str(target.get_state())}
        samples=[]
        for index in range(8):
            time.sleep(2);sample=snapshot();samples.append(sample);print('Boot sample',index,json.dumps(sample),flush=True)
        report['samples']=samples
        assert samples[-1]['tick']>samples[-2]['tick']
        assert samples[-1]['guiFrames']>samples[-2]['guiFrames']
        assert samples[-1]['localizationTaskRuns']>samples[-2]['localizationTaskRuns']
        assert samples[-1]['faults']==[0,0]
        assert all(v==0 for v in samples[-1]['motorCCR'])
        assert samples[-1]['servoCCER']==0
        assert samples[-1]['lidarStatus']==13
        report['bootPassed']=True
        print('PASS: board startup, GUI, localization task progress, zero faults and actuator outputs',flush=True)
except Exception as error:
    report['error']=repr(error)
    raise
finally:
    (OUT/'result.json').write_text(json.dumps(report,indent=2))
    print('Result:',OUT/'result.json',flush=True)
