"""Host regressions for actual C++ command core and C UART/timestamp functions."""
from pathlib import Path
import ctypes as C
import json,re,subprocess
ROOT=Path(__file__).resolve().parents[2]
FW=ROOT/'STM32H743XIH6'
OUT=ROOT/'Tests/h7tool/results/uart_hex_host'
OUT.mkdir(parents=True,exist_ok=True)
# 读取
def read(p):return (FW/p).read_bytes().decode('latin1')
def function(s,name):
 """函数"""
 m=re.search(r'(?m)^(?:static )?(?:void|uint64_t|uint32_t) '+name+r'\(',s)
 assert m,name
 start=s.index('{',m.start());level=1;end=start+1
 while level:
  level+=(s[end]=='{')-(s[end]=='}');end+=1
 return s[m.start():end]
def build(name,source):
 """构造"""
 src=OUT/(name+'.c');dll=OUT/(name+'.dll');src.write_bytes(source.encode('latin1'))
 subprocess.run(['D:/MINGW64_YACC/bin/gcc.exe','-std=c11','-shared','-O0','-Wall','-Wno-unused-parameter',str(src),'-o',str(dll)],check=True)
 return C.CDLL(str(dll))
subprocess.run(['python',str(ROOT/'Tests/h7tool/test_command_runtime.py')],check=True)
cases=json.loads((ROOT/'Tests/h7tool/results/command_cpp/result.json').read_text())['passed']
uart=read('Board/Hardware/bsp_uart.c')
mock='''#include <stdint.h>
#include <stddef.h>
#include <string.h>
#define HAL_UART_RXEVENT_IDLE 0
#define HAL_UART_RXEVENT_HT 1
#define HAL_UART_RXEVENT_TC 2
#define FIFO_OK 0
typedef unsigned HAL_UART_RxEventTypeTypeDef;
typedef struct {unsigned Instance;} UART_HandleTypeDef;
typedef struct {void *Instance; unsigned remaining;} DMA_HandleTypeDef;
typedef struct {uint8_t data[8192];unsigned length;} FIFO_T;
typedef struct {
 UART_HandleTypeDef UART_Handle;
 DMA_HandleTypeDef RxDMA_IRQnHandle;
 uint8_t *RxTempBuffer; unsigned RxTempBufferSize, RxDmaPosition;
 unsigned RxErrors, RxDroppedBytes, RxBytes, RxSendTick, PortNumber;
 unsigned RxIdleEvents, RxHalfEvents, RxFullEvents;
 FIFO_T RxFIFO;
 void (*receiveFinishCallback)(unsigned,uint8_t*,unsigned);
} UartBlock_T;
uint8_t storage[1024];UartBlock_T block;unsigned event, primask;
unsigned __get_PRIMASK(void){return primask;}
void __disable_irq(void){primask=1;}
void __set_PRIMASK(unsigned p){primask=p;}
unsigned HAL_GetTick(void){return 1;}
UartBlock_T *UART_FindBlockByDevice(unsigned instance){return &block;}
unsigned HAL_UARTEx_GetRxEventType(UART_HandleTypeDef *h){return event;}
#define __HAL_DMA_GET_COUNTER(h) ((h)->remaining)
void SCB_InvalidateDCache_by_Addr(uint32_t *p,unsigned n){}
void UART_ReceiveToIdle(UartBlock_T *p){}
unsigned FIFO_WriteBuffer(FIFO_T *f,uint8_t *p,unsigned n){if(f->length+n>8192)return 1;memcpy(f->data+f->length,p,n);f->length+=n;return 0;}
void setup(void){memset(&block,0,sizeof(block));block.RxTempBuffer=storage;block.RxTempBufferSize=1024;block.RxDMA_IRQnHandle.Instance=(void*)1;for(unsigned i=0;i<1024;i++)storage[i]=i;}
'''
mock+=function(uart,'UART_PublishRx')+'\n'+function(uart,'HAL_UARTEx_RxEventCallback')
mock+='''
void rx(unsigned position,unsigned e){event=e;block.RxDMA_IRQnHandle.remaining=1024-position;HAL_UARTEx_RxEventCallback(&block.UART_Handle,position);}
unsigned count(void){return block.RxBytes;}
unsigned dropped(void){return block.RxDroppedBytes;}
unsigned valid(void){for(unsigned i=0;i<block.RxFIFO.length;i++)if(block.RxFIFO.data[i]!=(uint8_t)i)return 0;return 1;}
'''
rx=build('uart',mock);rx.setup()
for pos,e in [(100,0),(100,0),(512,1),(700,0),(700,1),(0,2),(0,0),(512,1),(0,2)]:rx.rx(pos,e)
assert rx.count()==2048 and rx.valid();cases+=1
rx.setup()
for i in range(20):rx.rx(512,1);rx.rx(0,2)
assert rx.count()==8192 and rx.dropped()==12288;cases+=1

timer=read('Board/System/bsp_timer.c')
clock='''#include <stdint.h>
uint64_t s_OverflowCount1,s_TimeBaseMs,s_TimeBaseTicks;
unsigned counter, pending, primask;
#define TIM16 0
unsigned __get_PRIMASK(void){return primask;}
void __disable_irq(void){primask=1;}
void __set_PRIMASK(unsigned p){primask=p;}
unsigned LL_TIM_GetCounter(unsigned t){return counter;}
unsigned LL_TIM_IsActiveFlag_UPDATE(unsigned t){return pending;}
'''
for name in ['Timer_GetTicks','Timer_GetTimestampMs','Timer_SetTimestampMs']:clock+=function(timer,name)+'\n'
tm=build('timer',clock);tm.Timer_GetTicks.restype=C.c_uint64;tm.Timer_GetTimestampMs.restype=C.c_uint64;tm.Timer_SetTimestampMs.argtypes=[C.c_uint64]
C.c_uint64.in_dll(tm,'s_OverflowCount1').value=0x100000001
C.c_uint.in_dll(tm,'counter').value=17
assert tm.Timer_GetTicks()==0x100000001*65536+17;cases+=1
C.c_uint.in_dll(tm,'pending').value=1
assert tm.Timer_GetTicks()==0x100000002*65536+17;cases+=1
C.c_uint.in_dll(tm,'pending').value=0
tm.Timer_SetTimestampMs(1700000000123)
C.c_uint.in_dll(tm,'counter').value=2017
assert tm.Timer_GetTimestampMs()==1700000000125;cases+=1
C.c_uint.in_dll(tm,'primask').value=1;tm.Timer_GetTimestampMs();assert C.c_uint.in_dll(tm,'primask').value==1;cases+=1
result={'passed':cases,'scope':'Actual firmware functions compiled with mocked hardware; no flash or on-board validation.'}
(OUT/'result.json').write_text(json.dumps(result,indent=2),encoding='utf-8');print(json.dumps(result))
