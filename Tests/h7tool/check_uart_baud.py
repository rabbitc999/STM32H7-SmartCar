exec(open('Tests/h7tool/inspect_stall.py',encoding='utf-8-sig').read().split('with s:')[0])
with s:
 t=s.target
 for base in [0x40011000,0x40004400]:print(hex(base),{hex(o):hex(t.read32(base+o)) for o in [0,4,8,12,0x1c,0x2c]},flush=True)
