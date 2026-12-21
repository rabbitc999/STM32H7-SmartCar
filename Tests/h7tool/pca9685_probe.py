"""Access board PCA9685 via SWD-controlled open-drain PH11/PH12; no flash changes."""
from pathlib import Path
import json,time
from pyocd.core.session import Session
from pyocd.core.helpers import ConnectHelper
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'Tests/h7tool/results/servo_pwm'
OUT.mkdir(parents=True,exist_ok=True)

class Bus:
    """数据结构/类：Bus"""
    # 初始化实例
    def __init__(self,target):self.t=target
    # 引脚
    def pin(self,pin,value):self.t.write32(0x58021c18,1<<(pin if value else pin+16))
    # 读取
    def read(self,pin):return (self.t.read32(0x58021c10)>>pin)&1
    def start(self):
        """启动"""
        self.pin(12,1);self.pin(11,1);self.pin(12,0);self.pin(11,0)
    def stop(self):
        """停止"""
        self.pin(12,0);self.pin(11,1);self.pin(12,1)
    def send(self,b):
        """发送"""
        for shift in range(7,-1,-1):
            self.pin(12,(b>>shift)&1);self.pin(11,1);self.pin(11,0)
        self.pin(12,1);self.pin(11,1);ack=self.read(12)==0;self.pin(11,0)
        return ack
    def receive(self,last):
        """接收"""
        self.pin(12,1);v=0
        for _ in range(8):
            self.pin(11,1);v=(v<<1)|self.read(12);self.pin(11,0)
        self.pin(12,1 if last else 0);self.pin(11,1);self.pin(11,0);self.pin(12,1)
        return v
    def registers(self,reg,n=1):
        """寄存器"""
        try:
            self.start();assert self.send(0x82),'PCA9685 address 0x41 NACK'
            assert self.send(reg),'Register pointer NACK'
            self.start();assert self.send(0x83),'Read address NACK'
            return [self.receive(i==n-1) for i in range(n)]
        finally:self.stop()
    def write(self,reg,values):
        """写入"""
        try:
            self.start();assert self.send(0x82)
            assert self.send(reg)
            for v in values:assert self.send(v)
        finally:self.stop()

def connect():
    """连接"""
    bootstrap=Session(None,options={'cmsis_dap.prefer_v1':True})
    session=ConnectHelper.session_with_chosen_probe(unique_id='002B00223131510339333437',target_override='stm32h743xx',frequency=4000000,connect_mode='attach',blocking=False,options={'cmsis_dap.prefer_v1':True,'resume_on_disconnect':True,'cache.enable_memory':False})
    assert session,'H7TOOL unavailable'
    return session,bootstrap

def capture(t,bus):
    """捕获"""
    mode=bus.registers(0)[0]
    values=bus.registers(0,70) if mode&32 else [bus.registers(i)[0] for i in range(70)]
    prescale=bus.registers(254)[0]
    channels=[]
    for ch in range(16):
        r=values[6+4*ch:10+4*ch];on=r[0]+((r[1]&15)<<8);off=r[2]+((r[3]&15)<<8)
        channels.append({'channel':ch,'on':on,'off':off,'fullOn':bool(r[1]&16),'fullOff':bool(r[3]&16),'pulseUsNominal':((off-on)&4095)*(prescale+1)/25})
    return {'mode1':values[0],'mode2':values[1],'prescale':prescale,'frequencyNominal':25000000/(4096*(prescale+1)),'registers':values,'channels':channels,'tim1':{hex(o):t.read32(0x40010000+o) for o in [0,0x20,0x28,0x2c,0x38,0x3c,0x44]}}

if __name__=='__main__':
    session,bootstrap=connect()
    with session:
        t=session.target;t.halt();bus=Bus(t)
        try:
            gpio={hex(o):hex(t.read32(0x58021c00+o)) for o in [0,4,16,20]}
            print('GPIOH',gpio,flush=True)
            assert bus.read(11) and bus.read(12),'I2C lines not idle'
            result=capture(t,bus);result['gpioH']=gpio
            (OUT/'initial.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
            print(json.dumps(result,indent=2),flush=True)
        finally:bus.stop();t.resume()
