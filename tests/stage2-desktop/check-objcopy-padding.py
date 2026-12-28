#!/usr/bin/env python3
"""Exercise ROM gap fill, load addresses, padding and a KTCC binary resource."""
import argparse
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
coff = runpy.run_path(str(HERE/'check-objcopy-coff.py'))
elf = runpy.run_path(str(HERE/'check-objcopy-symbols.py'))
suite, COPY, STRIP = (coff[k] for k in ('suite', 'COPY', 'STRIP'))
BIN = COPY+'-O binary '
RAW = BIN+'-I binary '
BASE = 0x100000000


def linked(phy=BASE, second=BASE+16, vma=0x800000):
    # The two PT_LOADs have disjoint VMAs but are adjacent in ROM with a
    # small gap. Section headers are deliberately in reverse address order.
    strings = b'\0.run\0.boot\0.bss\0.shstrtab\0'
    buf = bytearray(256)
    struct.pack_into('<16sHHIQQQIHHHHHH', buf, 0, b'\x7fELF\x02\x01\x01',
                     2, 62, 1, 0x400001, 64, 256, 0, 64, 56, 2, 64, 5, 4)
    struct.pack_into('<II6Q', buf, 64, 1, 5, 176, 0x400000, phy, 4, 4, 1)
    struct.pack_into('<II6Q', buf, 120, 1, 6, 192, vma, second, 4, 20, 1)
    buf[176:180] = b'!ROM'
    buf[192:196] = b'RAM!'
    buf[208:208+len(strings)] = strings
    section = elf['SECTION'].pack
    return (bytes(buf)+bytes(64)+section(1, 1, 3, vma, 192, 4, 0, 0, 1, 0)
            +section(6, 1, 6, 0x400001, 177, 3, 0, 0, 1, 0)
            +section(12, 8, 3, vma+4, 196, 16, 0, 0, 1, 0)
            +section(17, 3, 0, 0, 208, len(strings), 0, 0, 1, 0))


def pe(is64=True, base=BASE):
    image = bytearray(coff['pe'](2, is64))
    header = 64+4+20
    struct.pack_into('<Q' if is64 else '<I', image, header+(24 if is64 else 28), base)
    return image


def check(work, kernel, private, require):
    llvm = runpy.run_path(str(HERE/'check-objcopy-bsd.py'))['llvm_tools']()
    if require and not llvm:
        raise RuntimeError('LLVM tools not found')
    manifest = suite['fixture_manifest'](suite['builder'], suite['ROOT']/'user/desktop-manifest.json')
    extra = {p: private/Path(p).name.lower() if private else manifest[p]
             for p in ('/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN')}
    bad = bytearray(linked())
    struct.pack_into('<Q', bad, 120+32, 2)    # second section crosses PT_LOAD file extent
    obj = bytearray(elf['coff_fixture']())
    obj[60:68] = b'abcdefgh'
    client = b'''extern unsigned char _binary__blob_start[], _binary__blob_end[];
int main(void) {
    unsigned char *p = _binary__blob_start;
    if (_binary__blob_end - p != 16) return 1;
    if (p[0]!='a' || p[1]!='b' || p[2]!='c') return 2;
    for (int i=3; i<16; i++) if (p[i]!=255) return 3;
    return 42;
}
'''
    inputs = {'rom':linked(), 'vma':linked(0, 0, 0x400010), 'image.exe':pe(),
              'pe32.exe':pe(False, 0x400000), 'data.obj':obj, 'blob':b'abc', 'empty':b'',
              'client.c':client, 'bad':bad, 'overlap':linked(second=BASE+3),
              'wrap':linked(second=2**64-2), 'pewrap':pe(base=2**64-4096),
              'twice':linked(vma=0x400002), 'guard':b'unchanged'}
    for name, content in inputs.items():
        path = work/name
        path.write_bytes(content)
        extra['/'+name] = path
    cases = [
        (BIN+'--gap-fill 0xa5 --pad-to=0x100000018 /rom /flash', 0),
        (BIN+'--pad-to 0 /rom /plain', 0),
        (BIN+'-j .run --pad-to 0x100000016 /rom /runsec', 0),
        (BIN+'--gap-fill 1 /vma /zero', 0),
        (BIN+'--gap-fill=255 --pad-to=0x100001018 /image.exe /wide', 0),
        (BIN+'--gap-fill 0177 --pad-to 0x401018 /pe32.exe /short', 0),
        (BIN+'--gap-fill=0x55 --pad-to=0x8000080d -i2 -b0 /image.exe /lane', 0),
        (BIN+'--gap-fill 0x5a --pad-to 10 /data.obj /coff', 0),
        (RAW+'--gap-fill 0x1ff --pad-to 010 /blob /tail', 0),
        (RAW+'--pad-to=2 /blob /intact', 0),
        (RAW+'--gap-fill=7 --pad-to=3 /empty /new', 0),
        (COPY+'-I binary -O elf64-x86-64 --gap-fill 0xff --pad-to 16 /blob /data.o', 0),
        ('/client.c /data.o -o /client.bin', 0), ('!/client.bin', 42),
        (BIN+'--pad-to 20 /data.o /round', 0),
        (COPY+'-I binary -i2 -b0 --gap-fill 42 --pad-to=4 /blob /two.o', 0),
        (BIN+'/two.o /raw', 0),
        (COPY+'--gap-fill=5 /data.o /guard', 1),
        (COPY+'-I binary --pad-to=0x4000001 /blob /guard', 1),
        (BIN+'--pad-to=0x104000002 /rom /guard', 1),
        (STRIP+'--pad-to=32 -o /guard /data.o', 1),
    ]
    for name in ('bad', 'overlap', 'wrap', 'pewrap', 'twice'):
        cases.append((BIN+f'--gap-fill 9 /{name} /guard', 1))
    for args in ('--pad-to -1', '--pad-to 0x10000000000000000', '--pad-to 0x',
                 '--gap-fill 08', '--gap-fill 42x', '--pad-to 0x4000001'):
        cases.append((RAW+args+' /blob /guard', 1))
    results = suite['run_batch'](work, kernel, extra, [c for c,_ in cases], memory=128, disk_mib=64)
    for (cmd, expected), (status, log) in zip(cases, results, strict=True):
        assert status==expected, (cmd, expected, status, log[:350])
        if '--gap-fill 0x1ff' in cmd:
            assert b'truncating --gap-fill' in log, log
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    for name, expected in {
        'flash':b'ROM'+b'\xa5'*12+b'RAM!'+b'\xa5'*4, 'plain':b'ROM'+bytes(12)+b'RAM!',
        'runsec':b'RAM!\0\0', 'zero':b'ROM'+bytes([1])*12+b'RAM!',
        'wide':b'beg'+b'\xff'*13+b'end'+b'\xff'*5, 'short':b'beg'+b'\x7f'*13+b'end'+b'\x7f'*5,
        'lane':b'bg'+b'U'*6+b'edUUU', 'coff':b'abcdefghZZ', 'tail':b'abc'+b'\xff'*5,
        'intact':b'abc', 'new':bytes([7])*3, 'round':b'abc'+b'\xff'*13+bytes(4),
        'raw':b'ac**', 'guard':b'unchanged', 'rom':inputs['rom'],
    }.items():
        actual = read('/'+name)
        assert actual==expected, (name, len(actual), actual[:64], expected)
    entries, refs = elf['inspect'](read('/data.o'))
    assert not refs and [s[5] for s in entries[1:]]==[0,16,16]
    if llvm:
        tool = llvm/'llvm-objcopy'
        def compare(options, name):
            subprocess.run([tool, '-O', 'binary', *options, work/'rom', work/'check'], check=True)
            assert (work/'check').read_bytes()==read(name)
        compare([], '/plain')
        help_text = subprocess.check_output([tool,'--help'])
        if b'--gap-fill' in help_text and b'--pad-to' in help_text:
            compare(['--gap-fill=0xa5', '--pad-to=0x100000018'], '/flash')
        (work/'data.o').write_bytes(read('/data.o'))
        subprocess.run([llvm/'llvm-readobj', '--sections', '--symbols', work/'data.o'],
                       check=True, stdout=subprocess.DEVNULL)
        print('PASS LLVM load address comparison and padded ELF64 resource')
    print(f'PASS {len(cases)} guest commands, ELF/PE/COFF padding, KTCC execution and guards')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--bin-dir', type=Path, default=suite['ROOT']/'build/fasm2')
    parser.add_argument('--tools', type=Path, help='directory containing private objcopy.bin and strip.bin')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-objcopy-pad.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.tools.resolve() if args.tools else None, args.require_llvm)
