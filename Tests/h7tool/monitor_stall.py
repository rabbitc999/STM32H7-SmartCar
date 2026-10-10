exec(open('Tests/h7tool/inspect_stall.py',encoding='utf-8-sig').read().split('with s:')[0])
with s:
 t=s.target;t.resume();rows=[]
 for i in range(120):
  row={n:t.read32(symbols[n]) for n in ['g_RunTimerTicks','g_GUIFrameCount','g_KeyScanCount','g_GUIMaxServiceUs','g_GUIMaxFrameUs','g_GUITransferErrors','g_SleepFlag'] if n in symbols}
  row['elapsed']=i*.5;rows.append(row)
  if i%20==0:print(row,flush=True)
  time.sleep(.5)
 Path('Tests/h7tool/results/stall_monitor.json').write_text(json.dumps(rows,indent=2))
 print('resets',sum(b['g_RunTimerTicks']<a['g_RunTimerTicks'] for a,b in zip(rows,rows[1:])),flush=True)
