"""Exercise menu navigation via actual USART1 virtual keys without entering motor pages."""
from pathlib import Path
import json, subprocess, time, zlib
from elftools.elf.elffile import ELFFile
from pyocd.core.helpers import ConnectHelper
from pyocd.core.session import Session
bootstrap=Session(None, options={"cmsis_dap.prefer_v1": True})
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'Tests/h7tool/results/gui_virtual_keys';OUT.mkdir(exist_ok=True)
with (ROOT/'STM32H743XIH6/build/clang-debug/stm32_lua_car.elf').open('rb') as f:
    elf=ELFFile(f)
    symbols={s.name:s['st_value'] for s in elf.get_section_by_name('.symtab').iter_symbols() if s.name}
    layouts={}
    for cu in elf.get_dwarf_info().iter_CUs():
        for d in cu.iter_DIEs():
            if d.tag!='DW_TAG_structure_type' or 'DW_AT_name' not in d.attributes:continue
            name=d.attributes['DW_AT_name'].value.decode()
            if name not in ('__GUI_User_T','__GUI_Device_T','__GUI_Menu_T','__UartBlock_T'):continue
            layouts[name]={c.attributes['DW_AT_name'].value.decode():c.attributes['DW_AT_data_member_location'].value for c in d.iter_children() if c.tag=='DW_TAG_member' and 'DW_AT_name' in c.attributes and 'DW_AT_data_member_location' in c.attributes}

def packet(key):
    """数据包"""
    b=bytes([8,0,0,1])+bytes(8)+bytes([key])
    return b'\x55\xaa'+b+zlib.crc32(b).to_bytes(4,'big')+b'\xff\xfe'
# 字面量
def literal(data):return '"'+''.join('\\%03d'%x for x in data)+'"'
# ENTER opens root; enter IMU, scroll, return to root, then main.
actions=[0]+[3]*3+[0]+[3]*4+[2]*4+[0]+[2]*3+[0]
script='print("H7_TEST_BEGIN")\nuart_cfg(1,115200,0,8,1)\n'
script+='local p={'+','.join(literal(packet(k)) for k in range(4))+'}\n'
script+='local keys={'+','.join(str(k) for k in actions)+'}\n'
script+='for i,k in ipairs(keys) do uart_send(1,p[k+1]); local n,s=uart_recive(1,1,250); print("key="..(i-1)..","..k) end\n'
script+='print("H7_TEST_END")\n'
path=OUT/'navigation.lua';path.write_text(script)
session=ConnectHelper.session_with_chosen_probe(unique_id='002B00223131510339333437',target_override='stm32h743xx',frequency=4000000,connect_mode='attach',options={'cmsis_dap.prefer_v1':True,'resume_on_disconnect':True,'cache.enable_memory':False})
with session:
    t=session.target;t.resume()
    names=['g_KeyScanCount','g_KeyLastScanUs','g_KeyMaxScanUs','g_GUIFrameCount','g_GUILastFrameUs','g_GUIMaxFrameUs','g_GUILastServiceUs','g_GUIMaxServiceUs','g_GUITransferBytes','g_GUIDirtyBands','g_GUISkippedBands','g_GUIAllocationFailures','g_GUIInvalidFrees','g_GUITransferErrors']
    names=[n for n in names if n in symbols]
    def snap():
        """快照"""
        r={n:t.read32(symbols[n]) for n in names}
        o=layouts['__UartBlock_T']
        for port in (1,3,5):
            for field in ('RxBytes','RxDroppedBytes','RxErrors'):
                r['uart%d_'%port+field]=t.read32(symbols['s_Uart%dBlock'%port]+o[field])
        r['faults']=[t.read32(0xe000ed28),t.read32(0xe000ed2c)]
        user=symbols['g_GUI_User'];dev=user+layouts['__GUI_User_T']['device'];do=layouts['__GUI_Device_T']
        r['menuDepth']=t.read16(dev+do['menuStackTop']);r['pageRun']=t.read8(dev+do['pageRunFlag'])
        root=t.read32(user+layouts['__GUI_User_T']['rootMenu'])
        r['rootSelection']=t.read32(root+layouts['__GUI_Menu_T']['select'])
        r['plotIndex']=t.read8(user+layouts['__GUI_User_T']['showPlotIndex'])
        current=t.read32(dev+do['menuStack']+4*(r['menuDepth']-1)) if r['menuDepth'] else root
        r['selection']=t.read32(current+layouts['__GUI_Menu_T']['select'])
        title=t.read32(current+layouts['__GUI_Menu_T']['title'])
        r['menuTitle']=bytes(t.read_memory_block8(title,48)).split(bytes([0]))[0].decode('gbk',errors='replace')
        return r
    for n in ("g_GUIMaxFrameUs", "g_GUIMaxServiceUs", "g_KeyMaxScanUs"):
        if n in symbols: t.write32(symbols[n],0)
    before=snap(); records=[]
    proc=subprocess.Popen([str(ROOT/'cpp/build/h7tool_mcp.exe'),'--lua-file',str(path)],stdout=subprocess.PIPE,stderr=subprocess.PIPE)
    start=time.monotonic()
    while proc.poll() is None and time.monotonic()-start<35:
        r=snap();r['elapsed']=round(time.monotonic()-start,3);records.append(r);time.sleep(.05)
    if proc.poll() is None:proc.kill()
    stdout,stderr=proc.communicate();(OUT/'h7tool.json').write_bytes(stdout)
    time.sleep(1);after=snap()
    result={'actions':actions,'returncode':proc.returncode,'stderr':stderr.decode(errors='replace'),'before':before,'after':after,'samples':records}
    (OUT/'result.json').write_text(json.dumps(result,indent=2))
    print(json.dumps({'before':before,'after':after,'returncode':proc.returncode},indent=2))
    assert proc.returncode==0
    raw=json.loads(stdout)['raw'];assert 'key=17,0' in raw,raw
    assert after['g_GUIFrameCount']>before['g_GUIFrameCount']+20
    assert after['faults']==[0,0]
    assert len({r['selection'] for r in records})>=8, 'Navigation did not change selected items'
    assert any(r['plotIndex']==2 for r in records), 'IMU graph was not entered'
    assert after['plotIndex']==0 and after['pageRun']==1, 'Did not return to main page'
    for port in (1,3,5):
        for field in ('RxDroppedBytes','RxErrors'):assert after['uart%d_'%port+field]==before['uart%d_'%port+field]
    for field in ('g_GUIAllocationFailures','g_GUIInvalidFrees','g_GUITransferErrors'):assert after.get(field,0)==0
