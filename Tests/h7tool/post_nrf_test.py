import json,time
exec(open('Tests/h7tool/live_storage_swd_test.py',encoding='utf-8-sig').read().split("result={'transport'")[0])
p=root/'Tests/h7tool/results/nrf_registers/result.json';r=json.loads(p.read_text())
with s:
 t=s.target;t.resume()
 a={'tick':t.read32(sy['g_RunTimerTicks']),'frames':t.read32(sy['g_GUIFrameCount'])};time.sleep(1.2)
 b={'tick':t.read32(sy['g_RunTimerTicks']),'frames':t.read32(sy['g_GUIFrameCount'])}
 assert b['tick']>a['tick'] and b['frames']>a['frames']
 assert t.read8(sy['tasks']+6*216+192)==4
 assert not t.read32(0x58021c14)&(1<<7)
 r['afterTestProgress']={'before':a,'after':b};p.write_text(json.dumps(r,indent=2))
print('checks',len(r['checks']),'initial',r['initialRegisters'],'nop',r['statusNop'],'progress',r['afterTestProgress'])
o=root/'STM32H743XIH6/Tests/nrf_register_results';o.mkdir(exist_ok=True);(o/'result.json').write_bytes(p.read_bytes())
(o/'README.txt').write_text("""NRF24L01 register-only hardware validation, 2026-10-10, H7TOOL SWD.
Existing flashed ReadReg/WriteRegs and a RAM-linked copy of the same driver for
functions removed by linker GC were called with CPU context saved/restored.
No firmware flash writes; no UART transport dependency.
Pins: CE PH7, CSN PE2, SCK PI1, MOSI PI3, MISO PC2 (current PLA wiring branch).
18 checks: RF_CH 5 values, SETUP_RETR 4, RX_PW_P0 3, RX_ADDR_P0/P1/TX_ADDR
with two five-byte patterns each. All write/read comparisons passed.
CE held LOW, CONFIG PWR_UP cleared during tests. Tested writable registers and
addresses restored and reread; CE remains LOW. No radio Send/Receive/Init,
payload commands or FIFO flush called by the test.
Radio coroutine suspended in RAM until reset; reset restores normal firmware
radio behavior. GUI/tick progress checked afterward; CFSR/HFSR=0.
This verifies register/SPI communication only, not RF performance or authenticity.
Script/artifacts: REMOTE_CAR/Tests/h7tool/test_nrf_registers.py and results/nrf_registers/.
""")
