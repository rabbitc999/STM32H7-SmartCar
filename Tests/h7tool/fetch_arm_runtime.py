"""Fetch only newlib headers and Cortex-M7 libraries from Arm's official ZIP.

LLVM is already installed. ZIP entry CRCs validate the extracted contents.
"""
from pathlib import Path
import concurrent.futures as futures
import io, struct, subprocess, zipfile
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'Tests/h7tool/toolchain'
OUT.mkdir(parents=True,exist_ok=True)
URL='https://armkeil.blob.core.windows.net/developer/Files/downloads/gnu/14.3.rel1/binrel/arm-gnu-toolchain-14.3.rel1-mingw-w64-i686-arm-none-eabi.zip'
SIZE=291670457
def fetch(a,b):
    """获取"""
    return subprocess.check_output(['curl.exe','-sS','--fail','--max-time','90','-r',f'{a}-{b}',URL])
tail=(OUT/'zip-tail.bin').read_bytes() if (OUT/'zip-tail.bin').exists() else fetch(SIZE-65536,SIZE-1)
(OUT/'zip-tail.bin').write_bytes(tail)
i=tail.rfind(b'PK\x05\x06');assert i>=0
eocd=struct.unpack_from('<4s4H2LH',tail,i)
cdsize,cdpos=eocd[5:7]
print('ZIP directory',cdsize,flush=True)
cd=(OUT/'zip-directory.bin').read_bytes() if (OUT/'zip-directory.bin').exists() else fetch(cdpos,cdpos+cdsize-1)
(OUT/'zip-directory.bin').write_bytes(cd)
p=OUT/'runtime-sparse.zip'
with p.open('wb') as f:
    f.truncate(SIZE);f.seek(cdpos);f.write(cd);f.seek(SIZE-len(tail));f.write(tail)
with zipfile.ZipFile(p) as z:
    entries=[]
    for x in z.infolist():
        n=x.filename
        if x.is_dir():continue
        if (n.startswith('arm-none-eabi/include/') and '/c++/' not in n) or (
            '/thumb/v7e-m+dp/hard/' in n and n.endswith(('/libc.a','/libm.a','/libnosys.a','/libgcc.a','/crtbegin.o','/crtend.o','/crti.o','/crtn.o','/crt0.o'))):entries.append(x)
        elif n.endswith(('/share/doc/gcc/Copying.html','/share/doc/gcc/Copying-lib.html')):entries.append(x)
    ranges=[]
    for x in sorted(entries,key=lambda x:x.header_offset):
        a=x.header_offset;b=a+30+len(x.filename.encode())+len(x.extra)+x.compress_size+256
        if ranges and a-ranges[-1][1]<4096:ranges[-1][1]=max(ranges[-1][1],b)
        else:ranges.append([a,b])
    print('Runtime entries',len(entries),'ranges',len(ranges),'bytes',sum(b-a+1 for a,b in ranges),flush=True)
    # 获取
    def get(r):return r[0],fetch(*r)
    with futures.ThreadPoolExecutor(max_workers=8) as ex, p.open('r+b') as f:
        for a,data in ex.map(get,ranges):f.seek(a);f.write(data)
    destination=OUT/'arm-runtime'
    for x in entries:z.extract(x,destination)
print('Runtime ready',destination,flush=True)
