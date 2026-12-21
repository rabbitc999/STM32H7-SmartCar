"""NRF register-only test via existing MCU functions; no flash modifications."""
exec(open('Tests/h7tool/live_storage_swd_test.py',encoding='utf-8-sig').read().split("result={'transport'")[0])
out=root/'Tests/h7tool/results/nrf_registers';out.mkdir(exist_ok=True)
from pyocd.core.target import Target
regs=[*['r'+str(i) for i in range(13)],'lr','pc','xpsr','msp','psp','control','primask','basepri','faultmask','fpscr',*['s'+str(i) for i in range(32)]]
# 在 SRAM 中放置断点停机向量/数据缓冲/独立栈，避免改写目标程序自身内存
STOP=0x20014000;DATA=STOP+64;STACK=0x20017fe0
result={'transport':'H7TOOL SWD calling existing MCU bit-banged SPI driver','radioTrafficTested':False}
with s:
 t=s.target
 # Stop only in Thread mode, outside the radio coroutine.
 # 仅在线程态且非 NRF 任务时停机，防止在 SPI 事务中途打断留下总线半状态
 for attempt in range(100):
  t.halt()
  if not(t.read_core_register_raw('xpsr')&511) and t.read32(sy['current'])!=6:break
  t.resume();time.sleep(.003)
 else:raise RuntimeError('Cannot stop outside radio task/ISR')
 t.write32(0x5c001054,t.read32(0x5c001054)|(1<<18))
 saved=t.read_core_registers_raw(regs);savedRam=t.read_memory_block8(STOP,128)
 ramCode=(out/'driver.bin').read_bytes();savedCode=t.read_memory_block8(0x20010000,len(ramCode))
 t.write_memory_block8(0x20010000,ramCode)
 with (out/'driver.elf').open('rb') as f:
  for symbol in ELFFile(f).get_section_by_name('.symtab').iter_symbols():
   if symbol.name.startswith('NRF24L01_') and symbol.name not in sy:sy[symbol.name]=symbol['st_value']
 task=sy['tasks']+6*216
 assert bytes(t.read_memory_block8(task+193,15)).split(b'\0')[0]==b'NRF24L01'
 t.write32(task+176,(t.read32(sy['g_RunTimerTicks'])+0x7fffffff)&0xffffffff);t.write8(task+192,4)
 t.write16(STOP,0xbe00)
 def call(name,*args):
  """call"""
  assert name in sy,name
  t.write32(0x58004800,0xaaaa)
  names=['r0','r1','r2','r3','lr','pc','msp','control','primask','basepri','faultmask','xpsr']
  values=list(args)+[0]*(4-len(args))+[STOP|1,sy[name]|1,STACK,0,1,0,0,0x01000000]
  t.write_core_registers_raw(names,values);t.resume()
  limit=time.monotonic()+2
  while t.get_state()!=Target.State.HALTED:
   if time.monotonic()>limit:t.halt();raise TimeoutError(name)
   time.sleep(.001)
  pc=t.read_core_register_raw('pc')&~1
  if pc not in (STOP,STOP+2):raise RuntimeError((name,hex(pc),hex(t.read32(0xe000ed28))))
  return t.read_core_register_raw('r0')&255
 # 读取
 def read(reg):return call('NRF24L01_ReadReg',reg)
 # 写入
 def write(reg,value):call('NRF24L01_WriteReg',reg,value)
 def read_many(reg,n=5):
  """读取 many"""
  call('NRF24L01_ReadRegs',reg,DATA,n)
  return t.read_memory_block8(DATA,n)
 def write_many(reg,values):
  """写入 many"""
  t.write_memory_block8(DATA,values);call('NRF24L01_WriteRegs',reg,DATA,len(values))
 backup={};addresses={};restored=False
 try:
  call('NRF24L01_GPIO_Init');call('NRF24L01_W_CE',0)
  selected=list(range(0x18))+[0x1c,0x1d]
  initial={f'{r:02X}':read(r) for r in selected}
  result['initialRegisters']=initial;result['statusNop']=call('NRF24L01_ReadStatus')
  print('Initial',json.dumps(initial),'NOP',result['statusNop'],flush=True)
  assert initial['07']!=255 and initial['03'] in (1,2,3), 'No valid NRF SPI response'
  backup={r:read(r) for r in (0,4,5,0x11)}
  addresses={r:read_many(r) for r in (0x0a,0x0b,0x10)}
  # CE remains low; power down during all writable register checks.
  write(0,backup[0]&~2)
  checks=[]
  for reg,values in [(5,[0,2,42,85,127]),(4,[0,0x55,0xaa,0xff]),(0x11,[1,16,32])]:
   for value in values:
    write(reg,value);actual=read(reg);checks.append({'register':f'{reg:02X}','write':value,'read':actual});assert actual==value,checks[-1]
  for reg in addresses:
   for pattern in ([0x11,0x22,0x33,0x44,0x55],[0xa5,0x5a,0,0xff,0x81]):
    write_many(reg,pattern);actual=read_many(reg);checks.append({'register':f'{reg:02X}','write':pattern,'read':actual});assert actual==pattern,checks[-1]
  result['checks']=checks;result['passed']=True
 finally:
  # Restore data first, CONFIG last; CE never goes high.
  for reg,value in addresses.items():write_many(reg,value)
  for reg,value in backup.items():
   if reg:write(reg,value)
  if 0 in backup:write(0,backup[0])
  call('NRF24L01_W_CE',0);call('NRF24L01_W_CSN',1)
  restored=all(read(r)==v for r,v in backup.items()) and all(read_many(r)==v for r,v in addresses.items())
  result['registersRestored']=restored;result['radioTaskPausedUntilReset']=True
  result['ceLow']=not bool(t.read32(0x58021c14)&(1<<7))
  t.write_memory_block8(0x20010000,savedCode);t.write_memory_block8(STOP,savedRam);t.write_core_registers_raw(regs,saved);t.resume()
  (out/'result.json').write_text(json.dumps(result,indent=2))
 assert restored and result['ceLow'],result
 time.sleep(1)
 result['faults']=[t.read32(0xe000ed28),t.read32(0xe000ed2c)]
 (out/'result.json').write_text(json.dumps(result,indent=2));print(json.dumps(result,indent=2),flush=True)
