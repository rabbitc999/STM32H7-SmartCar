"""Check actual UART screenshot bounds, readiness and stale-ID rejection."""
from capture_gui import request, read_chunk
from pyocd.core.session import Session
from pyocd.core.helpers import ConnectHelper
bootstrap=Session(None,options={'cmsis_dap.prefer_v1':True})
session=ConnectHelper.session_with_chosen_probe(unique_id='002B00223131510339333437',target_override='stm32h743xx',frequency=4000000,connect_mode='attach',options={'cmsis_dap.prefer_v1':True,'resume_on_disconnect':True,'cache.enable_memory':False})
with session:
    session.target.resume()
    info=request(0)
    for _ in range(10):
        if info[0]==2:break
        info=request(1)
    assert info[0]==2
    size=int.from_bytes(info[6:10],'big');capture_id=int.from_bytes(info[10:14],'big')
    assert len(read_chunk(capture_id,0,192))==192
    # 数据
    def data(i,offset,count):return i.to_bytes(4,'big')+offset.to_bytes(4,'big')+count.to_bytes(2,'big')
    invalid=[(2,b'\x00'),(2,data(capture_id^0x123,0,1)),(2,data(capture_id,size,1)),(2,data(capture_id,0,0)),(2,data(capture_id,0,193)),(3,b'')]
    for fn,payload in invalid:
        try:request(fn,payload)
        except AssertionError as e:assert '55aa1101' in str(e),str(e)
        else:raise AssertionError('Invalid screenshot request accepted')
    print('Live UART screenshot: valid chunk plus length, stale ID, offset, zero/oversized chunk and unknown operation checks passed')
