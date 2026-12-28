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
              'guard':b'unchanged'}
    for name, content in inputs.items():
        path = work/name
        path.write_bytes(content)
        extra['/'+name] = path
    cases = [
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
    members, index = ar['inspect'](read('/lib.a'))
    assert section(members[0][1], b'.data')[0]==0x1000 and index==[('answer', 'base.o')]
    if llvm:
        path = work/'high.o'
        path.write_bytes(read('/high.o'))
        info = subprocess.check_output([llvm/'llvm-readobj', '--sections', '--relocations', path])
        assert b'Address: 0x100000000' in info and b'R_X86_64_64 external' in info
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
