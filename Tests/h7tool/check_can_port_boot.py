exec(open('Tests/h7tool/test_can_pb89.py',encoding='utf-8-sig').read().split('with s:')[0])
out=root/'Tests/h7tool/results/can_port_boot';out.mkdir(exist_ok=True)
with s:
 t=s.target;t.resume()
 def snap():
  """快照"""
  return {'tick':t.read32(sy['g_RunTimerTicks']),'frames':t.read32(sy['g_GUIFrameCount']),'guiErrors':t.read32(sy['g_GUITransferErrors']),'switches':t.read32(sy['switches']),'faults':[t.read32(0xe000ed28),t.read32(0xe000ed2c)],'canClockEnabled':bool(t.read32(0x580244ec)&256),'canServiceInitialized':t.read8(sy['_ZL15s_CanPortStatus']+24)}
 a=snap();time.sleep(2);b=snap();r={'before':a,'after':b,'canTrafficTested':False,'verification':'boot/progress only; no CAN API calls'}
 assert b['tick']>a['tick'] and b['frames']>a['frames'] and b['switches']>a['switches']
 assert b['faults']==[0,0] and b['guiErrors']==0 and not b['canClockEnabled'] and not b['canServiceInitialized']
 (out/'result.json').write_text(json.dumps(r,indent=2));print(json.dumps(r,indent=2))
