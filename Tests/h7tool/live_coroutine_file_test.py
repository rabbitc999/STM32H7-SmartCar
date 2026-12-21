"""On-board file protocol test using debug FIFO injection and actual UART TX DMA staging.
Validates physical W25Q64/FatFs and the Python client; does not validate UART wiring/RX DMA.
"""
exec(open('Tests/h7tool/live_storage_swd_test.py',encoding='utf-8-sig').read().split("result={'transport'")[0])
from file_transfer import FileTransfer
import zlib,struct,hashlib
out=root/'Tests/h7tool/results/coroutine_file_transfer_board';out.mkdir(exist_ok=True)
class DebugWire:
 """数据结构/类：Debug Wire"""
 # 初始化实例
 def __init__(self,target):self.t=target;self.rx=bytearray();self.frames=0
 def write(self,data):
  """写入"""
  t=self.t;block=sy['s_Uart1Block'];fifo=block+layout['RxFIFO']
  t.halt()
  try:
   begin=t.read32(block+layout['TxBytes']);complete=t.read32(block+layout['TxCompleteEvents'])
   start,end,size,_,esize,buffer=t.read_memory_block32(fifo,6);assert start==end and esize==1
   assert len(data)<size
   count=min(len(data),size-end);t.write_memory_block8(buffer+end,data[:count])
   if count<len(data):t.write_memory_block8(buffer,data[count:])
   t.write32(fifo+4,(end+len(data))%size)
   task=t.read32(sy['g_UartRxTask']);t.write32(task+task_layout['systemState'],2);t.write16(task+task_layout['realPeriod'],0)
  finally:t.resume()
  deadline=time.monotonic()+4
  while time.monotonic()<deadline:
   if t.read32(block+layout['TxCompleteEvents'])>complete:break
   time.sleep(.02)
  else:raise TimeoutError('No target UART DMA response')
  count=t.read32(block+layout['TxBytes'])-begin
  assert 0<count<=1024,count
  actual=bytes(t.read_memory_block8(sy['s_Uart1TxTempBuffer'],count))
  # Preserve actual target framing/CRC for validation by the production client.
  self.rx+=actual;self.frames+=1;return len(data)
 # 刷新
 def flush(self):pass
 def read(self,n):
  """读取"""
  result=bytes(self.rx[:n]);del self.rx[:n];return result
result={'transport':'SWD -> foreground RX FIFO -> actual command framework/FatFs/W25Q64 -> actual TX DMA stage; UART wire/RX DMA not tested'}
with s:
 t=s.target;t.resume()
 def snapshot():
  """快照"""
  return {'frames':t.read32(sy['g_GUIFrameCount']),'tick':t.read32(sy['g_RunTimerTicks']),'faults':[t.read32(0xe000ed28),t.read32(0xe000ed2c)],'guiErrors':t.read32(sy['g_GUITransferErrors']),'commandStats':t.read_memory_block32(sy['g_CMD_RuntimeStats'],13)}
 result['before']=snapshot();wire=DebugWire(t);client=FileTransfer(wire)
 remote='0:/FT'+datetime.now().strftime('%M%S')+'.BIN';source=out/'source.bin';data=bytes(range(256))*17+b'\0\n\x55\xaa\xff\xfe\r\nFINAL';source.write_bytes(data)
 print('Uploading',remote,len(data),flush=True);size,crc=client.upload(source,remote);assert size==len(data) and crc==zlib.crc32(data)
 assert client.stat(remote)[0]==len(data)
 print('Reset and wait 18 s',flush=True);t.reset();t.resume();time.sleep(18)
 downloaded=out/('download_'+datetime.now().strftime('%H%M%S')+'.bin');size2,crc2=client.download(remote,downloaded)
 assert downloaded.read_bytes()==data and size2==size and crc2==crc
 print('Binary round trip verified',flush=True)
 # Remove only this run's newly created remote test file via existing string command.
 wire.write(('rm '+remote+'\n').encode('ascii'));wire.rx.clear();time.sleep(.1)
 try:client.stat(remote);raise AssertionError('test file remained')
 except RuntimeError as error:assert 'FatFs result=4' in str(error),str(error)
 result['after']=snapshot();assert result['after']['faults']==[0,0] and result['after']['guiErrors']==0
 assert result['after']['commandStats'][1]==0 and result['after']['commandStats'][3]==0
 result.update(passed=True,bytes=size,crc32=f'{crc:08X}',sha256=hashlib.sha256(data).hexdigest(),frames=wire.frames,remoteTestFileRemoved=True)
(out/'result.json').write_text(json.dumps(result,indent=2));print(json.dumps(result,indent=2),flush=True)
