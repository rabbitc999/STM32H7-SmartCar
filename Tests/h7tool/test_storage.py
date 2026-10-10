"""Run actual FatFs, disk glue and cooperative W25Q64 test against a RAM NOR model."""
from pathlib import Path
import subprocess,json
root=Path(__file__).resolve().parents[2];fw=root/'STM32H743XIH6';out=root/'Tests/h7tool/results/storage_host';out.mkdir(exist_ok=True)
header=r'''
#ifndef MOCK_BSP_SYSTEM_H
#define MOCK_BSP_SYSTEM_H
#include <stdint.h>
#include <stdio.h>
#include <stddef.h>
#define W25QXX_OK 0
#define W25QXX_FLASH_ID 0xEF4017U
#define W25QXX_FLASH_SIZE 0x800000U
#define QSPI_DISK_START_ADDRESS 0x247000U
#define QSPI_SECTOR_SIZE 4096U
#define QSPI_DISK_SECTOR_COUNT ((W25QXX_FLASH_SIZE-QSPI_DISK_START_ADDRESS)/QSPI_SECTOR_SIZE)
typedef struct {uint32_t CR;} MockQSPI;
extern MockQSPI mockQSPI;
#define QUADSPI (&mockQSPI)
uint32_t HAL_GetTick(void);
uint32_t HAL_RCC_GetHCLKFreq(void);
uint32_t W25QXX_ReadId(void);
int W25QXX_ReadBuffer(uint8_t*,uint32_t,uint32_t);
int8_t W25QXX_WriteBuffer(uint8_t*,uint32_t,uint32_t);
#define UART_Printf(port,...) printf(__VA_ARGS__)
#endif
'''
(out/'bsp_system.h').write_text(header)
source=r'''
#include "bsp_system.h"
#include "ff.h"
#include "diskio.h"
#include "storage.h"
#include <stdlib.h>
#include <assert.h>
#include <string.h>
MockQSPI mockQSPI={1U<<24};
static uint8_t flash[W25QXX_FLASH_SIZE];
static unsigned reads,writes,tick;
static uint32_t id=W25QXX_FLASH_ID;
extern volatile uint32_t g_StoragePhase,g_StorageResult,g_StorageGuardCRC;
uint32_t HAL_GetTick(void){return tick++;}
uint32_t HAL_RCC_GetHCLKFreq(void){return 240000000;}
uint32_t W25QXX_ReadId(void){return id;}
int W25QXX_ReadBuffer(uint8_t *p,uint32_t a,uint32_t n){assert(p && a<=sizeof flash && n<=sizeof flash-a);reads++;memcpy(p,flash+a,n);return 0;}
int8_t W25QXX_WriteBuffer(uint8_t *p,uint32_t a,uint32_t n){assert(p && a>=QSPI_DISK_START_ADDRESS && a%4096==0 && n%4096==0 && n<=sizeof flash-a);writes++;memset(flash+a,255,n);memcpy(flash+a,p,n);return 0;}
void *ff_memalloc(UINT n){return malloc(n);}
void ff_memfree(void *p){free(p);}
DWORD get_fattime(void){return (46U<<25)|(10U<<21)|(10U<<16);}
static void finish(void){unsigned n=0;while(g_StoragePhase){Storage_Poll();assert(++n<2000);}assert(g_StorageResult==FR_OK);}
int main(void){
 memset(flash,0x5A,QSPI_DISK_START_ADDRESS);memset(flash+QSPI_DISK_START_ADDRESS,255,sizeof flash-QSPI_DISK_START_ADDRESS);
 assert(disk_status(0)==0);id=0;assert(disk_status(0)==STA_NOINIT);assert(disk_initialize(0)==STA_NOINIT);id=W25QXX_FLASH_ID;
 assert(disk_status(1)==STA_NOINIT);unsigned old=reads+ writes;uint8_t b[4096];
 assert(disk_read(0,b,0,0)==RES_PARERR);assert(disk_read(0,b,0xFFFFFFFFU,1)==RES_PARERR);
 assert(disk_write(0,b,QSPI_DISK_SECTOR_COUNT-1,2)==RES_PARERR);assert(disk_write(0,b,0,0xFFFFFFFFU)==RES_PARERR);
 assert(disk_read(0,NULL,0,1)==RES_PARERR);assert(disk_ioctl(0,GET_SECTOR_COUNT,NULL)==RES_PARERR);assert(old==reads+writes);
 DWORD erase=0;assert(disk_ioctl(0,GET_BLOCK_SIZE,&erase)==RES_OK && erase==1);
 static uint8_t work[4096];MKFS_PARM opt={FM_FAT|FM_SFD,1,0,0,4096};FATFS fs;
 assert(f_mkfs("0:",&opt,work,sizeof work)==FR_OK);assert(f_mount(&fs,"0:",1)==FR_OK);
 assert(Storage_Command(0,"guard",NULL));finish();uint32_t crc=g_StorageGuardCRC;
 assert(Storage_Command(0,"test","0:/W25TEST.BIN"));finish();
 assert(Storage_Command(0,"test","0:/W25TEST.BIN"));while(g_StoragePhase)Storage_Poll();assert(g_StorageResult==FR_EXIST);
 assert(f_mount(NULL,"0:",0)==FR_OK);assert(f_mount(&fs,"0:",1)==FR_OK);
 assert(Storage_Command(0,"verify","0:/W25TEST.BIN"));finish();
 assert(Storage_Command(0,"guard",NULL));finish();assert(crc==g_StorageGuardCRC);
 FIL f;UINT n;assert(f_open(&f,"0:/W25TEST.BIN",FA_WRITE)==FR_OK);b[0]=0;assert(f_write(&f,b,1,&n)==FR_OK);assert(f_close(&f)==FR_OK);
 assert(Storage_Command(0,"verify","0:/W25TEST.BIN"));while(g_StoragePhase)Storage_Poll();assert(g_StorageResult==FR_INT_ERR);
 assert(f_unlink("0:/W25TEST.BIN")==FR_OK);puts("PASS: disk bounds/status/geometry, real FatFs cross-sector write/patch/append, remount, existing-file refusal, corruption detection, reserved preservation");
 return 0;
}
'''
(out/'test.c').write_text(source)
exe=out/'test_storage.exe';fat=fw/'Middleware/FatFs/source'
subprocess.run(['D:/MINGW64_YACC/bin/gcc.exe','-std=c11','-O0','-g','-I'+str(out),'-I'+str(fat),'-I'+str(fw/'User'),str(out/'test.c'),str(fw/'User/storage.c'),str(fat/'diskio.c'),str(fat/'ff.c'),str(fat/'ffunicode.c'),'-o',str(exe)],check=True)
r=subprocess.run([str(exe)],capture_output=True,text=True);(out/'output.txt').write_text(r.stdout+r.stderr);print(r.stdout);assert r.returncode==0,r.stderr
(out/'result.json').write_text(json.dumps({'passed':True,'scope':'Actual FatFs/diskio/storage test, mocked NOR and HAL; not hardware validation.'},indent=2))

# Exercise the actual flash write wrapper's zero-size and overflow checks.
driver=(fw/'Board/Hardware/bsp_qspi_w25q64.c').read_bytes().decode('latin1')
start=driver.index('int8_t W25QXX_WriteBuffer(')
brace=driver.index('{',start);end=brace+1;depth=1
while depth:
    if driver[end]=='{':depth+=1
    elif driver[end]=='}':depth-=1
    end+=1
wrapper=driver[start:end]
stub='''
#include "bsp_system.h"
#include <assert.h>
#define W25QXX_ERROR_TRANSMIT -5
static unsigned erases, programs;
int8_t W25QXX_EraseBySectorRange(uint32_t a,uint32_t n){assert(n>0 && a+n<=2048);erases++;return 0;}
static int8_t __W25QXX_WriteBuffer(uint8_t *p,uint32_t a,uint32_t n){programs++;return 0;}
'''
main='''
int main(void){uint8_t b=0;
assert(W25QXX_WriteBuffer(&b,0,0)==0);assert(erases==0 && programs==0);
assert(W25QXX_WriteBuffer(&b,0xFFFFFFFFU,2)==-5);
assert(W25QXX_WriteBuffer(&b,1,0xFFFFFFFFU)==-5);
assert(W25QXX_WriteBuffer(&b,W25QXX_FLASH_SIZE,1)==-5);
assert(W25QXX_WriteBuffer(NULL,0,1)==-5);assert(erases==0 && programs==0);
assert(W25QXX_WriteBuffer(&b,W25QXX_FLASH_SIZE-1,1)==0);assert(erases==1 && programs==1);
puts("PASS: actual W25QXX_WriteBuffer zero length and address overflow guards");return 0;}
'''
(out/'write_wrapper.c').write_bytes((stub+wrapper+main).encode('latin1'))
subprocess.run(['D:/MINGW64_YACC/bin/gcc.exe','-I'+str(out),str(out/'write_wrapper.c'),'-o',str(out/'write_wrapper.exe')],check=True)
subprocess.run([str(out/'write_wrapper.exe')],check=True)
