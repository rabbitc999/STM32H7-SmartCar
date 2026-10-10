from pathlib import Path
import subprocess
root=Path(__file__).resolve().parents[2]
src=root/'STM32H743XIH6/Middleware/Coroutine'
out=root/'Tests/h7tool/results/coroutine_host';out.mkdir(parents=True,exist_ok=True)
(out/'port.S').write_text(".text\n.global Co_PortStart\nCo_PortStart:\n mov %rcx,%rsp\n sub $40,%rsp\n jmp *%rdx\n")
(out/'test.c').write_text(r"""
#include "task_scheduler.h"
#include <assert.h>
#include <stdio.h>
#include <limits.h>
static _Alignas(16) unsigned char stacks[16][65536];
static uint32_t clockMs;static unsigned done,loops;static int target;
static CoCondition_T event;
uint32_t Clock(void){return clockMs++;}
void Co_PortIdle(void){}
uint8_t Co_PortTakeFlag(volatile uint8_t *p){uint8_t v=*p;*p=0;return v;}
static void Worker(int arg){
 volatile unsigned char local[512];for(unsigned i=0;i<512;i++)local[i]=(unsigned char)(i+arg);
 for(int n=0;n<500;n++){Co_Wait(n%3);for(unsigned i=0;i<512;i++)assert(local[i]==(unsigned char)(i+arg));++loops;}
 assert(Co_Start()==CO_ERROR_RUNNING);++done;
}
static void Producer(int arg){(void)arg;Co_Wait(5);Co_ConditionNotify(&event);Co_Wait(0);++done;}
static void Consumer(int arg){(void)arg;Co_ConditionWait(&event);Co_Join(target);++done;}
static void Deadline(int arg){(void)arg;uint32_t before=clockMs;Co_Wait(8);assert((uint32_t)(clockMs-before)>=8);++done;}
int main(void){
 assert(Co_CreateWithStack(Worker,"x",stacks[0],65536,1)==CO_ERROR_NOT_INIT);
 Co_Init(Clock);assert(Co_GetPid()==-1);
 assert(Co_CreateWithStack(NULL,"x",stacks[0],65536,1)==CO_ERROR_ARGUMENT);
 assert(Co_CreateWithStack(Worker,"x",stacks[0]+1,65520,1)==CO_ERROR_STACK);
 assert(Co_CreateWithStack(Worker,"x",stacks[0],16,1)==CO_ERROR_STACK);
 assert(Co_Create(Worker,"shared",0)==CO_ERROR_UNSUPPORTED);
 target=Co_CreateWithStack(Worker,"worker",stacks[0],65536,11);assert(target>=0);
 assert(Co_CreateWithStack(Worker,"overlap",stacks[0],65536,2)==CO_ERROR_OVERLAP);
 assert(Co_CreateWithStack(Worker,"worker2",stacks[1],65536,22)>=0);
 Co_ConditionInit(&event);assert(Co_CreateWithStack(Producer,"producer",stacks[2],65536,0)>=0);
 assert(Co_CreateWithStack(Consumer,"consumer",stacks[3],65536,0)>=0);
 assert(Co_Start()==0);assert(done==4&&loops==1000);assert(Co_GetStackFree(target)>1024);assert(Co_GetSwitchCount()>1000);
 Co_Init(Clock);done=0;clockMs=UINT32_MAX-4;
 assert(Co_CreateWithStack(Deadline,"wrap",stacks[0],65536,0)>=0);assert(Co_Start()==0&&done==1);
 Co_Init(Clock);for(int i=0;i<16;i++)assert(Co_CreateWithStack(Deadline,"capacity",stacks[i],65536,0)>=0);
 assert(Co_CreateWithStack(Deadline,"full",(void*)0x10000,65536,0)==CO_ERROR_FULL);
 puts("PASS coroutine: 1000 yields/local stack retention, condition, join, return, wraparound, alignment, overlap, capacity, reentry, shared refusal");
}
""")
for opt in ['-O0','-O2','-Os']:
 exe=out/('test'+opt[1:]+'.exe')
 subprocess.run(['D:/MINGW64_YACC/bin/gcc.exe','-std=c11',opt,'-static','-I'+str(src),str(src/'task_scheduler.c'),str(out/'test.c'),str(out/'port.S'),'-o',str(exe)],check=True)
 subprocess.run([str(exe)],check=True,timeout=15)
