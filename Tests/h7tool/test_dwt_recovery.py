"""Hardware regression: clear DWT enables, then detach and verify continued progress."""
exec(open('Tests/h7tool/inspect_stall.py',encoding='utf-8-sig').read().split('with s:')[0])
def snap(t):
 """快照"""
 r={n:t.read32(symbols[n]) for n in ['g_RunTimerTicks','g_GUIFrameCount','g_KeyScanCount','g_GUITransferErrors']}
 r['faults']=[t.read32(a) for a in (0xe000ed28,0xe000ed2c)]
 return r
result={}
with s:
 t=s.target;t.resume();result['before']=snap(t)
 for i in range(20):
  t.write32(0xe000edfc,0);t.write32(0xe0001000,t.read32(0xe0001000)&~1);time.sleep(.1)
 result['afterDisable']=snap(t)
 assert result['afterDisable']['g_GUIFrameCount']>result['before']['g_GUIFrameCount']+20,result
 assert result['afterDisable']['g_KeyScanCount']>result['before']['g_KeyScanCount']+50,result
print('Forced disable passed; detached for 15 seconds',flush=True)
time.sleep(15)
s2=ConnectHelper.session_with_chosen_probe(unique_id='002B00223131510339333437',target_override='stm32h743xx',frequency=4000000,connect_mode='attach',options={'cmsis_dap.prefer_v1':True,'resume_on_disconnect':True,'cache.enable_memory':False})
with s2:
 t=s2.target;result['afterDetach']=snap(t)
 assert result['afterDetach']['g_RunTimerTicks']>result['afterDisable']['g_RunTimerTicks']+14000,result
 assert result['afterDetach']['g_GUIFrameCount']>result['afterDisable']['g_GUIFrameCount']+250,result
 assert result['afterDetach']['faults']==[0,0],result
 assert result['afterDetach']['g_GUITransferErrors']==result['before']['g_GUITransferErrors'],result
Path('Tests/h7tool/results/dwt_recovery.json').write_text(json.dumps(result,indent=2))
print(json.dumps(result,indent=2),flush=True)
