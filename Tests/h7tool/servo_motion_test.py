"""Small pulse-width sweeps with complete PCA9685 configuration restoration."""
import json,time
from pca9685_probe import connect,Bus,capture,OUT

session,bootstrap=connect()
rows=[]
with session:
    t=session.target;t.halt();bus=Bus(t)
    initial=capture(t,bus)
    try:
        mode=initial['mode1']
        bus.write(0,[(mode&~128)|16]);bus.write(254,[121]);bus.write(0,[(mode&~16)|32])
        time.sleep(.005);bus.write(0,[(mode&~16)|160])
        assert bus.registers(254)==[121]
        for ch in range(7):
            print('PCA9685 channel',ch,flush=True)
            for us in [1500,1400,1600,1500]:
                ticks=round(us*25/122);r=[0,0,ticks&255,ticks>>8]
                bus.write(6+ch*4,r);readback=bus.registers(6+ch*4,4)
                assert readback==r,(ch,r,readback)
                rows.append({'device':'PCA9685','channel':ch,'pulseUs':us,'ticks':ticks,'readback':readback})
                time.sleep(.6)
        for ch,offset in [(2,0x38),(3,0x3c)]:
            print('TIM1 channel',ch,'N',flush=True)
            for us in [1500,1400,1600,1500]:
                t.write32(0x40010000+offset,us)
                assert t.read32(0x40010000+offset)==us
                rows.append({'device':'TIM1','channel':ch,'pulseUs':us})
                time.sleep(.6)
    finally:
        bus.write(0,[(initial['mode1']&~128)|16]);bus.write(254,[initial['prescale']])
        # Keep auto-increment enabled while restoring channel registers.
        bus.write(0,[(initial['mode1']&~16)|32]);time.sleep(.005)
        bus.write(6,initial['registers'][6:70]);bus.write(0,[initial['mode1']])
        for offset in [0x38,0x3c]:t.write32(0x40010000+offset,initial['tim1'][hex(offset)])
        final=capture(t,bus)
        restored=final['prescale']==initial['prescale'] and final['registers']==initial['registers']
        (OUT/'motion.json').write_text(json.dumps({'initial':initial,'steps':rows,'final':final,'restored':restored},indent=2),encoding='utf-8')
        bus.stop();t.resume();assert restored
print('PASS',len(rows),'pulse settings; original registers restored',flush=True)
