#!/usr/bin/env python3
"""Build and reindex archives of original i386 ELF32 and native ELF64 objects."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
ran = runpy.run_path(str(HERE/'check-ranlib.py'))
suite, bsd, thin, ROOT, AR, RANLIB, MAGIC, member, inspect = (
    ran[k] for k in ('suite', 'bsd', 'thin', 'ROOT', 'AR', 'RANLIB', 'MAGIC', 'member', 'inspect'))
HEADER = struct.Struct('<16sHHIIIIIHHHHHH')
SECTION = struct.Struct('<10I')
SYMBOL = struct.Struct('<IIIBBH')
EXPORTS = ['common32', 'legacy32', 'weak32']


def clang_object():
    source = b'''int common32;
        static volatile int local32 = 10;
        __attribute__((weak)) int weak32 = 1;
        extern int missing32(void);
        int legacy32(void) {return common32 + weak32 + local32 + missing32();}
    '''
    data = subprocess.check_output([os.environ.get('CLANG', 'clang'), '-target',
        'i386-unknown-linux-gnu', '-ffreestanding', '-fcommon', '-fno-pic',
        '-fno-addrsig', '-x', 'c', '-c', '-', '-o', '-'], input=source)
    hdr = HEADER.unpack_from(data)
    assert hdr[0][:7] == b'\x7fELF\1\1\1' and hdr[1:4] == (1, 3, 1)
    assert any(SECTION.unpack_from(data, hdr[6]+40*i)[1] == 9 for i in range(hdr[-2]))
    return data


def fixture(wide=False):
    # Use RELA for this fixture and REL in the Clang object. A 32-bit
    # r_info stores the symbol number in its high 24 bits.
    target = 0xfff1 if wide else 5
    names = b'\0extended32\0absolute32\0'
    symbols = (bytes(16) + SYMBOL.pack(1, 0, 4, 0x11, 0, 0xffff if wide else target)
               + SYMBOL.pack(names.index(b'absolute32'), 99, 0, 0x10, 0, 0xfff1))
    body = (symbols + struct.pack('<III', 0, target if wide else 0, 0)
            + struct.pack('<IIi', 0, 0x201, -4) + bytes(4) + names)
    header = HEADER.pack(b'\x7fELF\1\1\1', 1, 3, 1, 0, 0, 160, 0, 52, 0, 0, 40,
                         0 if wide else target+1, 1)
    return ((header+body).ljust(160, b'\0')
            + SECTION.pack(0, 0, 0, 0, 0, target+1 if wide else 0, 0, 0, 0, 0)
            + SECTION.pack(0, 3, 0, 0, 128, len(names), 0, 0, 1, 0)
            + SECTION.pack(0, 2, 0, 0, 52, len(symbols), 1, 1, 4, 16)
            + SECTION.pack(0, 18, 0, 0, 100, 12, 2, 0, 4, 4)
            + SECTION.pack(0, 4, 0, 0, 112, 12, 2, target, 4, 12)
            + bytes(40*(target-5))
            + SECTION.pack(0, 1, 3, 0, 124, 4, 0, 0, 4, 0))


def malformed():
    good = fixture()
    yield good[:51]
    for off, fmt, num in [
        (5, 'B', 2), (18, 'H', 62), (32, 'I', 0xffffffff),
        (46, 'H', 64), (48, 'H', 0xff00), (50, 'H', 6),
        (160+40+16, 'I', 0xfffffff0), (160+80+36, 'I', 24),
        (160+120+24, 'I', 1), (160+160+36, 'I', 8),
        (116, 'I', 0x301), (116, 'I', 0xfffffe01),
        (68, 'I', 100), (82, 'H', 0xffff), (104, 'I', 5),
    ]:
        bad = bytearray(good)
        struct.pack_into('<'+fmt, bad, off, num)
        yield bytes(bad)


def check(work, kernel, llvm):
    manifest = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {name: manifest[name] for name in ('/PROGRAMS/AR.BIN', '/PROGRAMS/RANLIB.BIN')}
    legacy, wide, broken = clang_object(), fixture(True), list(malformed())
    label = '__.SYMDEF_64 SORTED'
    bad_lib = MAGIC+member('unit.o/', broken[-1])
    seeds = {'proxy.a': thin['proxy'](b'old.o'), 'broken.a': bad_lib,
             'bsd.a': bsd['big_archive']([('old.o', legacy)], label, darwin=True)}
    sources = {'old.o': legacy, 'wide.o': wide, 'ok.o': fixture(),
               'seed.a': MAGIC+b''.join(member(name+'/', data) for name, data in seeds.items()),
               'answer.c': b'int answer(void) { return 42; }',
               'main.c': b'int answer(void); int main(void) { return answer(); }',
               **{f'bad{i}.o': data for i, data in enumerate(broken)}}
    for name, data in sources.items():
        extra['/'+name] = work/name
        (work/name).write_bytes(data)
    cases = [
        (AR+'x /seed.a', 0), (AR+'rcs /safe.a /ok.o', 0),
        *((AR+f'r /safe.a /bad{i}.o', 1) for i in range(len(broken))),
        (RANLIB+'/broken.a', 1),
        (AR+'rcs /legacy.a /old.o', 0),
        (AR+'rcS /high.a /wide.o', 0),
        (RANLIB+'-D /proxy.a /bsd.a /high.a', 0),
        ('-c /answer.c -o /answer.o', 0),
        (AR+'rcS /both.a /old.o /answer.o', 0), (RANLIB+'/both.a', 0),
        ('/main.c /both.a -o /client.bin', 0), ('!/client.bin', 42),
    ]
    results = suite['run_batch'](work, kernel, extra, [cmd for cmd, _ in cases])
    for (cmd, expected), (status, log) in zip(cases, results, strict=True):
        assert status == expected, (cmd, status, log[:250])
        if expected == 1:
            assert b'invalid ELF32 object' in log, (cmd, log[:250])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/broken.a') == bad_lib
    for archive, name in [('safe.a', 'ok.o'), ('high.a', 'wide.o')]:
        assert inspect(read('/'+archive)) == ([(name, sources[name])],
            [('extended32', name), ('absolute32', name)])
    records, symbols = inspect(read('/legacy.a'))
    assert records == [('old.o', legacy)] and sorted(symbols) == [(s, 'old.o') for s in EXPORTS]
    indices = [(s, 0) for s, _ in symbols]
    assert thin['thin'](read('/proxy.a')) == ([('old.o', 0, len(legacy))], indices)
    assert bsd['parse_big'](read('/bsd.a'), label, darwin=True) == (
        [('old.o', legacy+b'\n'*(-len(legacy)%8))], label, sorted(indices))
    assert inspect(read('/both.a')) == (records+[('answer.o', read('/answer.o'))],
                                       symbols+[('answer', 'answer.o')])
    print('PASS i386 REL/RELA, weak, COMMON, ABS, extended section indices, GNU, thin and BSD64')
    print(f'PASS ELF32/ELF64 selective KTCC link and execution, {len(broken)+1} rejected updates')
    if llvm:
        (work/'legacy.a').write_bytes(read('/legacy.a'))
        subprocess.run([llvm/'llvm-ar', 'rcS', 'host.a', 'old.o'], cwd=work, check=True)
        subprocess.run([llvm/'llvm-ranlib', '-D', 'host.a'], cwd=work, check=True)
        reports = [subprocess.check_output([llvm/'llvm-nm', '--print-armap', name], cwd=work)
                   for name in ('host.a', 'legacy.a')]
        assert reports[0] == reports[1], reports
        print('PASS LLVM ar, ranlib and nm i386 symbol map interoperability')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    tools = bsd['llvm_tools']()
    if tools and not (tools/'llvm-ranlib').is_file():
        tools = None
    if args.require_llvm and not tools:
        parser.error('set LLVM_BIN to a directory with llvm-ar, llvm-ranlib and llvm-nm')
    with tempfile.TemporaryDirectory(prefix='k64-ar-elf32.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), tools)
