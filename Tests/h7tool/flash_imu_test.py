"""H7TOOL CMSIS-DAP: backup, sector program, verify and live IMU capture.
Only programs the explicitly requested IMU test image. Existing flash is retained
as a full 512 KiB backup before the first erase. Exact F407VE target is required.
"""
from pathlib import Path
import csv, hashlib, json, struct, time
from datetime import datetime
from pyocd.core.helpers import ConnectHelper
from pyocd.flash.file_programmer import FileProgrammer
from elftools.elf.elffile import ELFFile
root=Path(__file__).resolve().parents[2]
image=root/'firmware/C30D/build/clang-release/imu_oled_test.bin'
elfpath=image.with_suffix('.elf')
out=root/'Tests/h7tool/results'/datetime.now().strftime('%Y%m%d_%H%M%S')
out.mkdir(parents=True)
with elfpath.open('rb') as stream:
    elf=ELFFile(stream)
    symbols={s.name:s['st_value'] for s in elf.get_section_by_name('.symtab').iter_symbols()}
address=symbols['g_imuTelemetry']
print('Telemetry address',hex(address),flush=True)
session=ConnectHelper.session_with_chosen_probe(unique_id='002B00223131510339333437',
    target_override='stm32f407vetx',frequency=1000000,connect_mode='halt',
    options={'chip_erase':'sector','resume_on_disconnect':True})
assert session is not None,'H7TOOL not found'
fields='magic version sequence tickMs state samples readErrors calibrationSamples imuAddress imuIdentity oledFrames accelerationRejected dtRejected motorEnabled qw qx qy qz ax ay az gx gy gz bx by bz dt normSquared'.split()
records=[]
with session:
    target=session.target
    target.reset_and_halt()
    target.write32(0xe000ed94,0) # Disable inherited MPU before RAM flash code.
    target.write32(0xe000e010,0) # Stop inherited SysTick.
    target.write_core_register("primask",1)
    chip=target.read32(0xe0042000)
    size=target.read16(0x1fff7a22)
    assert chip&0xfff==0x413 and size==512,(hex(chip),size)
    # Halted timers may keep producing PWM: disable their motor channels first.
    for base in [0x40010000,0x40014000,0x40014400,0x40014800]:
        target.write32(base+0x20,0)
    target.write32(0x40010044,0)
    print('Backing up current 512 KiB Flash; first original backup remains in 20261008_164402',flush=True)
    backup=bytearray()
    for offset in range(0,512*1024,16384):
        backup.extend(target.read_memory_block8(0x08000000+offset,16384))
    (out/'original_flash.bin').write_bytes(backup)
    metadata={'chipId':hex(chip),'flashKiB':size,'backupSha256':hashlib.sha256(backup).hexdigest(),
        'firmwareSha256':hashlib.sha256(image.read_bytes()).hexdigest(),'telemetryAddress':hex(address)}
    (out/'metadata.json').write_text(json.dumps(metadata,indent=2),encoding='utf-8')
    print('Backup saved',str(out),flush=True)
    FileProgrammer(session).program(str(image),base_address=0x08000000)
    expected=image.read_bytes()
    actual=bytes(target.read_memory_block8(0x08000000,len(expected)))
    assert actual==expected,'Flash readback mismatch'
    metadata['flashVerified']=True
    print('Flash verified; starting application',flush=True)
    target.reset_and_halt()
    target.resume()
    start=time.monotonic()
    while time.monotonic()-start<20:
        time.sleep(.2)
        for attempt in range(10):
            raw=bytes(target.read_memory_block8(address,116))
            values=struct.unpack('<14I15f',raw)
            seq=target.read32(address+8)
            if values[2]==seq and not seq&1:
                break
        else:
            continue
        row=dict(zip(fields,values)); records.append(row)
        if len(records)%10==0:
            print(json.dumps({key:row[key] for key in ['state','samples','readErrors','imuAddress','imuIdentity','oledFrames','dtRejected','motorEnabled','qw','qx','qy','qz','normSquared']}),flush=True)
    with (out/'telemetry.csv').open('w',newline='',encoding='utf-8') as stream:
        writer=csv.DictWriter(stream,fieldnames=fields);writer.writeheader();writer.writerows(records)
    if 's_pixels' in symbols:
        pixels=bytes(target.read_memory_block8(symbols['s_pixels'],1024))
        (out/'oled_frame.bin').write_bytes(pixels)
    metadata['lastTelemetry']=records[-1] if records else None
    metadata['faultRegisters']={hex(a):hex(target.read32(a)) for a in [0xe000ed28,0xe000ed2c]}
    (out/'metadata.json').write_text(json.dumps(metadata,indent=2),encoding='utf-8')
print('RESULT',out,flush=True)
assert records and records[-1]['magic']==0x51494d55,'Application did not start'
assert records[-1]['state']==2,'IMU did not reach running state'
assert records[-1]['motorEnabled']==0,'Motor output must stay disabled'
assert records[-1]['readErrors']==0,'IMU communication errors'
assert abs(records[-1]['normSquared']-1)<.001,'Quaternion normalization failed'
