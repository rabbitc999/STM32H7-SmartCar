from pathlib import Path
exec(Path('Tests/h7tool/live_native_file_test.py').read_text().rsplit("result={'transport'",1)[0])
out=root/'Tests/h7tool/results/coroutine_native_events';out.mkdir(exist_ok=True)
with s:
 t=s.target;t.resume();wire=DebugWire(t)
 before=t.read32(sy['g_GUIFrameCount'])
 replies=[]
 for command in ['task_info','key enter']+['key down','key up']*8+['log status']:
  wire.write((command+'\n').encode('ascii'))
  text=bytes(wire.rx);wire.rx.clear();replies.append({'command':command,'reply':text.decode('gbk',errors='replace')})
  if command=='task_info':assert b'Coroutine switches=' in text and b'STACK_FREE/TOTAL' in text,text
  time.sleep(.08)
 time.sleep(1)
 after=t.read32(sy['g_GUIFrameCount']);faults=[t.read32(0xe000ed28),t.read32(0xe000ed2c)]
 assert after>before+20 and faults==[0,0] and t.read32(sy['g_GUITransferErrors'])==0,(before,after,faults)
 result={'passed':True,'transport':'SWD RX FIFO notification + actual UART TX DMA staging; physical UART not tested','framesBefore':before,'framesAfter':after,'faults':faults,'replies':replies}
 (out/'result.json').write_text(json.dumps(result,indent=2,ensure_ascii=False),encoding='utf-8')
 print('PASS native task_info, 17 virtual key events and logger status; GUI frames',before,after,flush=True)
 t.reset();t.resume();time.sleep(18)
