exec(open('Tests/h7tool/test_can_pb89.py',encoding='utf-8-sig').read().split('with s:')[0])
from pyocd.core.target import Target
regs=[*['r'+str(i) for i in range(13)],'lr','pc','xpsr','msp','psp','control','primask','basepri','faultmask']
with s:
 t=s.target
 for i in range(100):
  t.halt()
  if not t.read_core_register_raw('xpsr')&511:break
  t.resume();time.sleep(.003)
 else:raise RuntimeError('ISR busy')
 t.write32(0x5c001054,t.read32(0x5c001054)|(1<<18))
 saved=t.read_core_registers_raw(regs);code=(out/'probe.bin').read_bytes();ram=t.read_memory_block8(0x20010000,len(code));stop=t.read16(0x20014000)
 gpio={a:t.read32(a) for a in [G,G+4,G+12,G+0x14]}
 try:
  t.write32(G,(gpio[G]&~(15<<16))|(1<<18));t.write32(G+4,gpio[G+4]&~(1<<9));t.write32(G+12,gpio[G+12]&~(3<<16));t.write32(G+0x18,1<<9)
  t.write_memory_block8(0x20010000,code);t.write16(0x20014000,0xbe00)
  t.write_core_registers_raw(['pc','lr','msp','control','primask','xpsr'],[0x20010001,0x20014001,0x20017fe0,0,1,0x01000000]);t.write32(0x58004800,0xaaaa);t.resume()
  end=time.monotonic()+1
  while t.get_state()!=Target.State.HALTED:
   assert time.monotonic()<end;time.sleep(.001)
  assert (t.read_core_register_raw('pc')&~1) in (0x20014000,0x20014002)
  value=t.read_core_register_raw('r0');r={'pulses':32,'txLowConfirmed':(value>>16)&255,'rxLowWhenTxLow':value&255,'rxHighWhenTxHigh':(value>>8)&255,'inputAfter':hex(t.read32(G+0x10))}
 finally:
  t.halt();t.write32(G+0x18,(1<<9) if gpio[G+0x14]&(1<<9) else (1<<25))
  for a,mask in [(G,15<<16),(G+4,1<<9),(G+12,3<<16)]:t.write32(a,(t.read32(a)&~mask)|(gpio[a]&mask))
  t.write_memory_block8(0x20010000,ram);t.write16(0x20014000,stop);t.write_core_registers_raw(regs,saved);t.resume()
 print(r);p=out/'result.json';result=json.loads(p.read_text());result['transceiverPulseProbe']=r;p.write_text(json.dumps(result,indent=2))
