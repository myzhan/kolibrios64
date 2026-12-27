#!/usr/bin/env python3
"""Index ELF64 objects with extended section numbers using the guest C ar."""
import argparse
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
kt = runpy.run_path(str(HERE/'check-ktcc-sections.py'))
suite = kt['suite']
ar = runpy.run_path(str(HERE/'check-ar.py'))
bsd = runpy.run_path(str(HERE/'check-objcopy-bsd.py'))
AR = '!/programs/ar.bin '
SHDR = struct.Struct('<IIQQQQIIQQ')
FIRST = 0xff00


def small():
    # A legal all-zero parallel table accompanies two ordinary symbols.
    head = struct.pack('<16sHHIQQQIHHHHHH', b'\x7fELF\2\1\1', 1, 62, 1, 0, 0, 128,
                       0, 64, 0, 0, 64, 5, 1)
    body = bytes(24)+struct.pack('<IBBHQQ', 1, 0x10, 0, 3, 0, 4)+bytes(8)+b'\0ok\0'
    return ((head+body).ljust(128, b'\0')+bytes(64)
            +SHDR.pack(0, 3, 0, 0, 120, 4, 0, 0, 1, 0)
            +SHDR.pack(0, 2, 0, 0, 64, 48, 1, 1, 8, 24)
            +SHDR.pack(0, 8, 3, 0, 0, 4, 0, 0, 4, 0)
            +SHDR.pack(0, 18, 0, 0, 112, 8, 2, 0, 4, 4))


def malformed():
    yield from kt['malformed']()
    obj = small()
    x = 128+4*64
    for name, off, fmt, value in [
        ('count', 60, 'H', FIRST), ('scount', 160, 'Q', 5),
        ('slink', 168, 'I', 1), ('namelow', 62, 'H', FIRST),
        ('flags', x+8, 'Q', 2), ('info', x+44, 'I', 1),
        ('stride', x+56, 'Q', 8), ('unalign', x+24, 'Q', 113),
        ('longtab', x+32, 'Q', 12), ('orphan', 128+2*64+4, 'I', 1),
        ('low', 94, 'H', 0xff00), ('badzero', 70, 'H', 3),
        ('stray', 116, 'I', FIRST), ('noextra', 94, 'H', 0xffff),
    ]:
        data = bytearray(obj)
        struct.pack_into('<'+fmt, data, off, value)
        yield name, data
    duplicate = bytearray(obj+obj[x:])
    struct.pack_into('<H', duplicate, 60, 6)
    yield 'dup', duplicate
    for name, word in [('lowword', 3), ('pastend', 0xffffffff)]:
        data = bytearray(obj)
        struct.pack_into('<H', data, 94, 0xffff)
        struct.pack_into('<I', data, 116, word)
        yield name, data
    # SHN_ABS cannot exempt an *escaped* section number from the bounds
    # check. Unlike direct ABS, this would refer to a missing section.
    data = bytearray(obj+bytes((FIRST-5)*64))
    struct.pack_into('<H', data, 60, 0)
    struct.pack_into('<Q', data, 160, FIRST)
    struct.pack_into('<H', data, 94, 0xffff)
    struct.pack_into('<I', data, 116, 0xfff1)
    yield 'escabs', data


def check(work, bin_dir, tools):
    manifest = suite['fixture_manifest'](suite['builder'], suite['ROOT']/'user/desktop-manifest.json')
    extra = {'/PROGRAMS/AR.BIN': manifest['/PROGRAMS/AR.BIN']}
    wide = kt['extended_object']()
    kt['inspect_extended'](wide)
    broken = dict(malformed())
    client = b'''extern int a,b,c,common; int late(void);
        int main(void) {a=10; b=20; c=8; common=4; return late();}
    '''
    for name, data in {**{k+'.o': v for k,v in broken.items()},
                       'wide.o': wide, 'ok.o': small(), 'run.c': client}.items():
        extra['/'+name] = work/name
        (work/name).write_bytes(data)
    cases = [
        (AR+'rcs /safe.a /ok.o', 0),
        *((AR+'r /safe.a /'+name+'.o', 1) for name in broken),
        (AR+'rcs /clang.a /wide.o', 0),
        ('-r /wide.o -o /part.o', 0),
        (AR+'rcS /native.a /ok.o /part.o', 0),
        (AR+'s /native.a', 0),
        (AR+'t /native.a', 0),
        ('/run.c /native.a -o /run.bin', 0),
        ('!/run.bin', 42),
    ]
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _ in cases], memory=256, disk_mib=64)
    for (cmd, expected), (status, output) in zip(cases, results, strict=True):
        assert status == expected, (cmd, status, output[:400])
        if expected == 1:
            assert b'invalid ELF64 object' in output, (cmd, output[:400])
        if cmd == AR+'t /native.a':
            assert output.splitlines() == [b'ok.o', b'part.o']
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert ar['inspect'](read('/safe.a')) == ([('ok.o', small())], [('ok','ok.o')])
    print(f'PASS ar rejected {len(broken)} malformed ELF64 inputs without changing the archive')
    partial = read('/part.o')
    names, symbols = kt['inspect_extended'](partial)
    assert names > 65536
    for name, index in [(b'a', 0xfff1), (b'b', 0xfff2), (b'c', 0x10000)]:
        assert symbols[name] == (0xffff, index)
    for filename, expected in [('clang.a', [('wide.o', wide)]),
                               ('native.a', [('ok.o', small()), ('part.o', partial)])]:
        raw = read('/'+filename)
        records, index = ar['inspect'](raw)
        assert records == expected
        target = expected[-1][0]
        exports = ['a', 'b', 'c', 'common', 'absolute', 'late']
        want = [('ok', 'ok.o')] if len(records) == 2 else []
        want += [(symbol, target) for symbol in exports]
        assert sorted(index) == sorted(want), (filename, index)
        if tools:
            indexed = [(symbol, int(member == 'part.o')) for symbol, member in index]
            bsd['verify_tools'](work, tools, filename, raw, records, indexed)
            # Have LLVM independently choose exported symbols and their order.
            host = work/('host-'+filename)
            for name, data in records:
                (work/name).write_bytes(data)
            subprocess.run([tools/'llvm-ar', '--format=gnu', 'rcs', host,
                            *(work/name for name, _ in records)], check=True)
            armaps = [subprocess.check_output([tools/'llvm-nm', '--print-armap', path],
                      text=True).partition('\n\n')[0] for path in (work/filename, host)]
            assert armaps[0] == armaps[1], armaps
    print('PASS ar Clang and KTCC extended indices, ABS/COMMON, archive reindex and KTCC execution')
    if tools:
        print('PASS llvm-ar and llvm-nm archive directory interoperability')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=kt['ROOT'] / 'build/fasm2')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    tools = bsd['llvm_tools']()
    if not tools and args.require_llvm:
        parser.error('set LLVM_BIN to a directory containing llvm-ar and llvm-nm')
    with tempfile.TemporaryDirectory(prefix='k64-ar-xindex.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), tools)
