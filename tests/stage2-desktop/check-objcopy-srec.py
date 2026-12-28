#!/usr/bin/env python3
"""Exercise native S-record creation, decoding and sparse Intel HEX exchange."""
import argparse
from pathlib import Path
import runpy
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
ihex = runpy.run_path(str(HERE/'check-objcopy-ihex.py'))
pad, suite, COPY, STRIP = (ihex[k] for k in ('pad','suite','COPY','STRIP'))
ENC = COPY+'-O srec '
RAW = ENC+'-I binary '
DEC = COPY+'-I srec -O binary '
TOHEX = COPY+'-I srec -O ihex '
FROMHEX = COPY+'-I ihex -O srec '


def rec(kind, addr, payload=b''):
    width = 4 if kind in (3,7) else 3 if kind in (2,6,8) else 2
    body = bytes([width+len(payload)+1])+addr.to_bytes(width,'big')+payload
    return f'S{kind}'.encode()+(body+bytes([255-sum(body)%256])).hex().upper().encode()+b'\r\n'


def header(name):
    return rec(0,0,('/'+name).encode()[:40])


def body(kind, at, data, size):
    return b''.join(rec(kind, at+i, data[i:i+size]) for i in range(0,len(data),size))


def check(work, kernel, private, require):
    llvm = runpy.run_path(str(HERE/'check-objcopy-bsd.py'))['llvm_tools']()
    if require and not llvm:
        raise RuntimeError('LLVM tools not found')
    manifest = suite['fixture_manifest'](suite['builder'], suite['ROOT']/'user/desktop-manifest.json')
    extra = {p: private/Path(p).name.lower() if private else manifest[p]
             for p in ('/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN')}
    blob = bytes(range(255))
    small = b'abc'
    lead = rec(1,1,b'test')
    tail = rec(9,3)
    unordered = rec(1,8,b'end')+lead
    long_name = 'long-record-name-with-over-forty-characters.s19'
    inputs = {'blob':blob, 'small':small, 'empty':b'', 'rom':pad['linked'](0,0xfffffff0),
              'guard':b'intact', 's5':unordered+rec(5,2)+tail,
              's6':(unordered+rec(6,2)+tail).replace(b'\r\n',b'\n'),
              'last':rec(3,0xffffffff,b'b')+rec(7,0xffffffff),
              'image.exe':pad['pe'](False,0x400000)}
    cases = [
        (RAW+'--set-start=01234 --change-section-lma .data=0xff01 /blob /one',0),
        (RAW+'--srec-len 0xff --change-section-lma=.data=0xff02 /blob /two',0),
        (RAW+'--srec-forceS3 --srec-len=999 --set-start=0xdeadbeef /blob /three',0),
        (RAW+'--srec-len 0 /small /'+long_name,0),
        (RAW+'--set-start=0x1000000 /small /entry',0),
        (RAW+'--srec-len=0x1000 /blob /max',0),
        (RAW+'/empty /none',0),
        (ENC+'/rom /sparse',0),
        (TOHEX+'/sparse /sparse.h',0),
        (FROMHEX+'/sparse.h /again',0),
        (DEC+'/sparse /guard',1),
        (DEC+'/one /a',0), (DEC+'/two /b',0), (DEC+'/three /c',0),
        (DEC+'--gap-fill=0x55 --pad-to=12 /s5 /back',0),
        (DEC+'/s6 /ordered',0), (DEC+'/last /top',0),
        (TOHEX+'/one /low.hex',0),
        (FROMHEX+'/low.hex /low.s',0),
        (COPY+'-I srec -O srec --set-start 0x777 --srec-len 5 /three /change',0),
        (ENC+'--gap-fill 0xff --pad-to 0x401016 /image.exe /pe.s',0),
        (DEC+'/pe.s /img',0),
        (TOHEX+'/three /wide.hex',0),
        (RAW+'--srec-len=-1 /blob /guard',1),
        (RAW+'--srec-len 0x100000000 /blob /guard',1),
        (RAW+'--change-section-address .data=0xfffffffe /small /guard',1),
        (TOHEX+'--srec-forceS3 /s5 /guard',1),
        (STRIP+'-O srec -o /guard /rom',1),
    ]
    bad = [lead, lead+tail+tail, lead+rec(5,2)+tail, lead+rec(6,1)+rec(5,1)+tail,
           lead+rec(5,1)+rec(1,9,b'x')+tail, rec(1,65535,b'ab')+tail,
           lead+rec(1,3,b'collision')+tail, lead+rec(9,0,b'x'), lead+rec(0,0)+tail,
           rec(0,0)+rec(0,0)+tail, lead[:-4]+b'00\n'+tail, lead[:-4]+b'G1\n'+tail,
           b'S10200FD\n'+tail, b'S301FE\n'+tail, b'S4'+lead[2:]+tail, b'S1F0']
    for i, badfile in enumerate(bad):
        inputs[f'bad{i}']=badfile
        cases.append(((DEC if i%2 else TOHEX)+f'/bad{i} /guard',1))
    for name, content in inputs.items():
        path = work/name
        path.write_bytes(content)
        extra['/'+name] = path
    results = suite['run_batch'](work, kernel, extra, [c for c,_ in cases], memory=128, disk_mib=64)
    for (cmd, expected), (status, log) in zip(cases, results, strict=True):
        assert status==expected, (cmd, expected, status, log[:350])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    sparse = rec(3,1,b'ROM')+rec(3,0xfffffff0,b'RAM!')+rec(7,0x400001)
    one = body(1,0xff01,blob,16)+rec(9,0o1234)
    for name, expected in {
        'one':one, 'two':body(2,0xff02,blob,251)+rec(8,0),
        'three':body(3,0,blob,250)+rec(7,0xdeadbeef), 'max':body(1,0,blob,252)+rec(9,0),
        long_name:body(1,0,small,1)+rec(9,0), 'entry':rec(3,0,small)+rec(7,0x1000000),
        'none':rec(9,0), 'sparse':sparse, 'again':sparse, 'low.s':one,
        'change':body(1,0,blob,5)+rec(9,0x777),
    }.items():
        actual=read('/'+name)
        assert actual==header(name)+expected, (name,actual[:100],(header(name)+expected)[:100])
    for name, expected in {'guard':b'intact','a':blob,'b':blob,'c':blob,'top':b'b',
                           'img':b'beg'+b'\xff'*13+b'end'+b'\xff'*3,
                           'ordered':b'test\0\0\0end','back':b'testUUUendU'}.items():
        assert read('/'+name)==expected, (name,read('/'+name)[:80])
    assert read('/wide.hex').endswith(ihex['number'](5,0xdeadbeef)+ihex['record'](1))
    if llvm:
        path=work/'wide.hex'
        path.write_bytes(read('/wide.hex'))
        subprocess.run([llvm/'llvm-objcopy','-I','ihex','-O','binary',path,work/'actual'],check=True)
        assert (work/'actual').read_bytes()==blob
        print('PASS LLVM extracted all 255 bytes from the guest S3 to Intel HEX conversion')
    print(f'PASS {len(cases)} guest commands, S0-S3, S5-S9, sparse round trips, entry points and guards')


if __name__ == '__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('--bin-dir',type=Path,default=suite['ROOT']/'build/fasm2')
    parser.add_argument('--tools',type=Path,help='directory containing private objcopy.bin and strip.bin')
    parser.add_argument('--require-llvm',action='store_true')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-objcopy-srec.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve(),args.tools.resolve() if args.tools else None,args.require_llvm)
