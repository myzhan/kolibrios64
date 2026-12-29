#!/usr/bin/env python3
"""Exercise native objcopy section address changes and ROM placement."""
import argparse
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
pad = runpy.run_path(str(HERE/'check-objcopy-padding.py'))
suite, COPY, STRIP, BIN, elf = (pad[k] for k in ('suite', 'COPY', 'STRIP', 'BIN', 'elf'))
add = runpy.run_path(str(HERE/'check-objcopy-add-symbol.py'))
ar = add['ar']
srec = runpy.run_path(str(HERE/'check-objcopy-srec.py'))
rec, header, ihex = (srec[k] for k in ('rec', 'header', 'ihex'))


def entry(data):
    return struct.unpack_from('<Q', data, 24)[0]


def section(image, name):
    off, = struct.unpack_from('<Q', image, 40)
    index, = struct.unpack_from('<H', image, 62)
    headers = list(elf['SECTION'].iter_unpack(image[off:]))
    strings = headers[index][4]
    for header in headers:
        if image.startswith(name+b'\0', strings+header[0]):
            return header[3], image[header[4]:header[4]+header[5]]
    raise AssertionError(name)


def check(work, kernel, private, require):
    llvm = runpy.run_path(str(HERE/'check-objcopy-bsd.py'))['llvm_tools']()
    if require and not llvm:
        raise RuntimeError('LLVM tools not found')
    manifest = suite['fixture_manifest'](suite['builder'], suite['ROOT']/'user/desktop-manifest.json')
    extra = {p: private/Path(p).name.lower() if private else manifest[p]
             for p in ('/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN')}
    bare = add['bare'](2)
    archive = ar['MAGIC']+ar['member']('/', bytes(4))+ar['member']('base.o/', bare)
    inputs = {'rom':pad['linked'](), 'image.exe':pad['pe'](), 'data.obj':elf['coff_fixture'](),
              'blob':b'abc', 'ref.o':elf['fixture'](), 'base.o':bare, 'none.a':archive,
              'client.c':b'extern long long answer; int main(void){return answer;}',
              'low':pad['linked'](0x10000, 0x10010), 'note':b'unchanged'}
    for name, content in inputs.items():
        path = work/name
        path.write_bytes(content)
        extra['/'+name] = path
    cases = [
        (BIN+'-I binary /note /guard', 0),
        (COPY+'--change-section-vma=.data=0x100000000 --rename-section .data=.items /ref.o /high.o', 0),
        (COPY+'--adjust-section-vma .items+010 /high.o /up.o', 0),
        (COPY+'--change-section-address .it*ms-8 /up.o /down.o', 0),
        (COPY+'--change-section-address .d?ta=0x2000 --add-symbol answer=.data:8 /base.o /new.o', 0),
        ('/client.c /new.o -o /new.bin', 0), ('!/new.bin', 42),
        (COPY+'--change-section-address .data=0x1000 --add-symbol answer=.data:8 /none.a /lib.a', 0),
        ('/client.c /lib.a -o /lib.bin', 0), ('!/lib.bin', 42),
        (BIN+'--change-section-lma=.boot=0x1000 --change-section-address .run=0x1008 '
         '--gap-fill=0xa5 --pad-to=0x1010 /rom /romout', 0),
        (BIN+'--adjust-section-vma .run-8 /rom /minus', 0),
        (BIN+'--change-section-lma .boot+4 /rom /plus', 0),
        (BIN+'--change-section-address .*=0x10 --change-section-lma .hi=0x16 /image.exe /pe', 0),
        (BIN+'--change-section-address .data=100 --pad-to=110 /data.obj /coff', 0),
        (COPY+'-I binary --change-section-address .data=0x100 --gap-fill 42 --pad-to=0x104 /blob /page.o', 0),
        (COPY+'--change-section-address .none=0 /base.o /warn.o', 0),
        (COPY+'--no-adjust-warnings --adjust-section-vma .none=0 /base.o /silent.o', 0),
        (COPY+'--no-change-warnings --change-warnings --change-section-vma .none+1 /base.o /warn2.o', 0),
        (COPY+'--change-section-vma .data=1 --change-section-vma .*=2 '
              '--change-section-vma .data=3 /base.o /last.o', 0),
        (BIN+'--change-section-lma .hi=1 --change-section-lma .*=2 '
         '--change-section-lma .hi=6 /image.exe /last', 0),
        # The bundled BFD keeps the last section and entry deltas.
        # --set-start supplies a base independent of the option order.
        (COPY+'--change-start 1 --adjust-vma 0x100000000 --set-start 16 /ref.o /shift.o', 0),
        (COPY+'--change-addresses -0x100000000 --adjust-start -010 /shift.o /sub.o', 0),
        (COPY+'--set-start=0x100000010 --change-start=0x24 /ref.o /entry.o', 0),
        (COPY+'--change-section-vma .data+4 --change-addresses 12 --change-start +3 '
              '--set-start 9 --adjust-start 5 /ref.o /rule.o', 0),
        (COPY+'--change-addresses 0x1000 --adjust-vma 32 --change-start=0 '
              '--dump-section .data=/bytes /ref.o /copy.o', 0),
        (COPY+'--set-start 0xffffffffffffffff /ref.o /maximum.o', 0),
        (COPY+'-I binary --change-addresses 0x1000 --set-start 12 --change-start 2 '
              '--pad-to 0x1005 /blob /blob.o', 0),
        (COPY+'--change-addresses 4096 --add-symbol answer=.data:8 /none.a /offset.a', 0),
        ('/client.c /offset.a -o /offset.bin', 0), ('!/offset.bin', 42),
        (BIN+'--change-addresses=-0x10000 --pad-to 0x16 /low /shifted', 0),
        (COPY+'-O srec --change-addresses=-0x10000 /low /low.s', 0),
        (COPY+'-I srec -O ihex --adjust-vma 0x100000 /low.s /shift.h', 0),
        (COPY+'-I ihex -O srec --change-addresses=-0x100000 --change-start 0 /shift.h /same.s', 0),
        (COPY+'-I ihex -O binary --change-addresses=-0x100000 --pad-to=0x16 /shift.h /reverse', 0),
        (COPY+'-I binary -O srec --adjust-vma=0x1000 --adjust-start=0 /blob /asset.s', 0),
        (COPY+'--change-start=-1 /ref.o /guard', 1),
        (COPY+'--change-start 1 /maximum.o /guard', 1),
        (COPY+'--set-start 1 --change-addresses -1 /ref.o /guard', 1),
        (COPY+'--change-addresses 0xffffffffffffffff /ref.o /guard', 1),
        (COPY+'-I srec -O ihex --adjust-vma -2 /low.s /guard', 1),
        (COPY+'-I ihex -O binary --change-addresses 0xfff00000 /shift.h /guard', 1),
        (COPY+'-I srec -O srec --change-start 0xffffffff /low.s /guard', 1),
        (COPY+'-O binary --set-start 16 /low /guard', 1),
        (COPY+'--set-start 32 /data.obj /guard', 1),
        (COPY+'--change-addresses 4 /data.obj /guard', 1),
        (COPY+'--adjust-start=-+3 /ref.o /guard', 1),
        (COPY+'--adjust-vma=0x10000000000000000 /ref.o /guard', 1),
        (STRIP+'--adjust-start=1 -o /guard /ref.o', 1),
        (COPY+'--change-section-address .data=4 --change-section-vma .data+1 /ref.o /guard', 1),
        (COPY+'--change-section-lma .data=4 /ref.o /guard', 1),
        (COPY+'--change-section-address .data=4 /data.obj /guard', 1),
        (BIN+'--change-section-vma .data=4 /ref.o /guard', 1),
        (BIN+'--change-section-lma .run=0x100000003 /rom /guard', 1),
        (BIN+'--change-section-address .*=0 /image.exe /guard', 1),
        (BIN+'--change-section-lma .run+0xffffffffffffffff /rom /guard', 1),
        (BIN+'--change-section-lma .boot-0x100000002 /rom /guard', 1),
        (STRIP+'--adjust-section-vma .data=4 -o /guard /ref.o', 1),
    ]
    for pattern in ('=1', '.data', '.data+', '.data--1', '.data=7x', '.data-1',
                    '.data=0xfffffffffffffff0', '.data=0x10000000000000000'):
        cases.append((COPY+'--change-section-address '+pattern+' /ref.o /guard', 1))
    results = suite['run_batch'](work, kernel, extra, [c for c,_ in cases], memory=128, disk_mib=64)
    for (cmd, expected), (status, log) in zip(cases, results, strict=True):
        assert status==expected, (cmd, expected, status, log[:350])
        if '.none' in cmd:
            assert (b'section address not applied: .none' in log)==('/silent.o' not in cmd), log
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    for name, expected in {
        'romout':b'ROM'+b'\xa5'*5+b'RAM!'+b'\xa5'*4, 'minus':b'ROM'+bytes(4)+b'RAM!',
        'plus':b'ROM'+bytes(8)+b'RAM!', 'pe':b'beg'+bytes(3)+b'end', 'coff':bytes(10),
        'last':b'beg\0end',
        'guard':b'unchanged', 'ref.o':inputs['ref.o'], 'rom':inputs['rom'],
    }.items():
        actual = read('/'+name)
        assert actual==expected, (name, len(actual), actual[:64], expected)
    assert section(read('/page.o'), b'.data')==(0x100, b'abc*')
    assert section(read('/last.o'), b'.data')==(3,struct.pack('<QQ',11,42))
    original = elf['inspect'](inputs['ref.o'])
    for name, offset in [('high',0), ('up',8), ('down',0)]:
        data = read('/'+name+'.o')
        assert section(data, b'.items')==(2**32+offset, bytes(48))
        assert elf['inspect'](data)==original
    assert section(read('/new.o'), b'.data')[0]==0x2000
    for name, vma, start in [('shift',2**32,2**32+16), ('sub',0,2**32+8),
                             ('entry',0,2**32+52), ('maximum',0,2**64-1),
                             ('rule',4,14), ('copy',32,0)]:
        image = read('/'+name+'.o')
        assert entry(image)==start and section(image, b'.data')[0]==vma, name
        assert section(image,b'.rela.data')[0]==0 and elf['inspect'](image)==original
    assert read('/bytes')==bytes(48)
    assert entry(read('/blob.o'))==14 and section(read('/blob.o'),b'.data')==(4096,b'abc\0\0')
    members, index = ar['inspect'](read('/offset.a'))
    assert index==[('answer','base.o')] and entry(members[0][1])==4096
    assert section(members[0][1], b'.data')[0]==4096
    assert read('/shifted')==read('/reverse')==b'ROM'+bytes(12)+b'RAM!'+bytes(2)
    body = rec(2,1,b'ROM')+rec(2,16,b'RAM!')
    assert read('/low.s')==header('low.s')+body+rec(8,0x3f0001)
    assert read('/same.s')==header('same.s')+body+rec(8,0x4f0001)
    assert read('/asset.s')==header('asset.s')+rec(1,4096,b'abc')+rec(9,0)
    record, number = ihex['record'], ihex['number']
    assert read('/shift.h')==(number(4,16)+record(0,1,b'ROM')+record(0,16,b'RAM!')+
                              number(5,0x4f0001)+record(1))
    members, index = ar['inspect'](read('/lib.a'))
    assert section(members[0][1], b'.data')[0]==0x1000 and index==[('answer', 'base.o')]
    if llvm:
        path = work/'high.o'
        path.write_bytes(read('/high.o'))
        info = subprocess.check_output([llvm/'llvm-readobj', '--sections', '--relocations', path])
        assert b'Address: 0x100000000' in info and b'R_X86_64_64 external' in info
        subprocess.run([llvm/'llvm-objcopy','--set-start=0x100000010','--change-start=0x24',
                        work/'ref.o',work/'oracle.o'],check=True)
        assert entry((work/'oracle.o').read_bytes())==entry(read('/entry.o'))
        (work/'shift.h').write_bytes(read('/shift.h'))
        subprocess.run([llvm/'llvm-objcopy','-I','ihex','-O','binary',
                        work/'shift.h',work/'ours.bin'],check=True)
        assert (work/'ours.bin').read_bytes()==read('/shifted')[:-2]
        print('PASS LLVM verified the 64-bit VMA and retained external relocation')
    print(f'PASS {len(cases)} guest commands, section addresses, ELF and PE ROM layout, KTCC links and guards')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--bin-dir', type=Path, default=suite['ROOT']/'build/fasm2')
    parser.add_argument('--tools', type=Path, help='directory containing private objcopy.bin and strip.bin')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-objcopy-addr.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.tools.resolve() if args.tools else None, args.require_llvm)
