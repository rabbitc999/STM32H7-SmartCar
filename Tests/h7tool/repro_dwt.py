exec(open('Tests/h7tool/inspect_stall.py',encoding='utf-8-sig').read().split('with s:')[0])
with s:
 t=s.target;t.resume()
 # 快照
 def snap():return {n:t.read32(symbols[n]) for n in ['g_RunTimerTicks','g_GUIFrameCount','g_KeyScanCount']}
 print('before',snap(),hex(t.read32(0xe000edfc)),flush=True)
 t.write32(0xe000edfc,0)
 for i in range(3):time.sleep(1);print('disabled',snap(),hex(t.read32(0xe0001004)),flush=True)
 t.halt();print('pc',hex(t.read_core_register('pc')),flush=True);t.write32(0xe000edfc,0x1000000);t.resume()
 time.sleep(1);print('restored',snap(),flush=True)
