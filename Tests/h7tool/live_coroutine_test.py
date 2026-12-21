exec(open('Tests/h7tool/live_storage_swd_test.py',encoding='utf-8-sig').read().split("result={'transport'")[0])
out=root/'Tests/h7tool/results/coroutine_board';out.mkdir(exist_ok=True)
with s:
 t=s.target;t.resume()
 def snap():
  """快照"""
  return {'tick':t.read32(sy['g_RunTimerTicks']),'frames':t.read32(sy['g_GUIFrameCount']),'switches':t.read32(sy['switches']),'faults':[t.read32(0xe000ed28),t.read32(0xe000ed2c)],'guiErrors':t.read32(sy['g_GUITransferErrors'])}
 before=snap();time.sleep(3);after=snap()
 assert after['tick']>before['tick']+2500,(before,after)
 assert after['frames']>before['frames'] and after['switches']>before['switches']+1000,(before,after)
 assert after['faults']==[0,0] and after['guiErrors']==0,after
 t.halt()
 try:
  t.write32(0x5c001054,t.read32(0x5c001054)|(1<<18))
  owners=t.read_memory_block32(sy['owners'],16);free=[]
  for i,p in enumerate(owners):
   if not p:continue
   data=bytearray()
   for offset in range(0,6144,1024):data.extend(t.read_memory_block8(sy['stacks']+i*6144+offset,1024))
   leading=next((n for n,v in enumerate(data) if v!=0xa5),6144)
   free.append({'slot':i,'freeBytes':leading,'usedBytes':6144-leading})
   assert leading>=512,free
 finally:t.resume()
 result={'passed':True,'before':before,'after':after,'stackWatermarks':free}
 (out/'result.json').write_text(json.dumps(result,indent=2))
 print(json.dumps(result,indent=2),flush=True)
