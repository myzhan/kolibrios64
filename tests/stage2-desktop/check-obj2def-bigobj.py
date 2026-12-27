#!/usr/bin/env python3
"""Read high-section AMD64 BigObj tables and import their DEF names with KTCC."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
objects = runpy.run_path(str(HERE/'check-obj2def-objects.py'))
coff = runpy.run_path(str(HERE/'check-ar-coff.py'))
ROOT, TOOL, suite = (objects[k] for k in ('ROOT', 'TOOL', 'suite'))
SECTION, SYM, UUID = (coff[k] for k in ('SECTION', 'BIG_SYMBOL', 'BIG_UUID'))
HEADER = struct.Struct('<HHHHI16s16xIII')
LIB = '/lib/unicode.k64'
API = ['utf8.count_codepoints', 'utf8.validate']


def clang_api():
    # Empty assembler sections force LLVM's BigObj backend. All table
    # contents, symbol records, pointer values and fixups come from C.
    padding = ''.join(f'.section .b{i},"b"\n' for i in range(65536))+'.text\n'
    padding = padding.replace('"', '\\"').replace('\n', '\\n')
    source = f'__asm__("{padding}");'.encode()+br'''
        static void fn(void) {}
        struct Pair { const char *name; void (*value)(void); };
        const char names[] __attribute__((section(".names"))) =
            "base:utf8.count_codepoints\0utf8.validate";
        const struct Pair EXPORTS[] __attribute__((section(".exports"))) = {
            {names+5,fn}, {names+sizeof("base:utf8.count_codepoints"),fn}, {0,0}
        };
    '''
    raw = subprocess.check_output([os.getenv('CLANG', 'clang'), '-target', 'x86_64-pc-windows-msvc',
                                   '-ffreestanding', '-O0', '-fno-addrsig',
                                   '-x', 'c', '-c', '-', '-o', '-'], input=source)
    sig1, sig2, version, cpu, _, uuid, n, start, count = HEADER.unpack_from(raw)
    assert (sig1, sig2, version, cpu, uuid) == (0, 65535, 2, 0x8664, UUID) and n > 65536
    targets = {}
    i = 0
    while i < count:
        name, _, section, _, _, aux = SYM.unpack_from(raw, start+20*i)
        targets[name.rstrip(b'\0')] = section
        i += 1+aux
    assert targets[b'EXPORTS'] > 65535 and targets[b'names'] > 65535
    return raw


def header(n, start, count):
    return HEADER.pack(0, 65535, 2, 0x8664, 0, UUID, n, start, count)


def fixture(n):
    # Put _EXPORTS at a nonzero offset and resolve it through the COFF
    # string table. The first negative addend points before name_base.
    head = 56+40*n
    strings = ('\0'.join(API)+'\0').encode()
    names = head+1
    table = names+len(strings)
    cells = bytes(8)+struct.pack('<qQqQ', -4, 0, len(API[0])+1-4, 0)+bytes(16)
    rel = table+len(cells)
    records = b''.join(struct.pack('<IIH', 8+8*i, index, 1)
                       for i, index in enumerate([3, 0, 3, 0]))
    first = SECTION.pack(b'.text', 0, 0, 1, head, 0, 0, 0, 0, 0x60100020)
    padding = SECTION.pack(b'.empty', 0, 0, 0, 0, 0, 0, 0, 0, 0x40100040)
    data = SECTION.pack(b'.names', 0, 0, len(strings), names, 0, 0, 0, 0, 0x40100040)
    exports = SECTION.pack(b'.api', 0, 0, len(cells), table, rel, 0, 4, 0, 0x40100040)
    symbols = (SYM.pack(b'fn', 0, 1, 32, 2, 0)+SYM.pack(b'.names', 0, n-1, 0, 3, 1)
               + struct.pack('<IHHIHBBH2x', len(strings), 0, 0, 0, (n-1) & 65535, 0, 0, (n-1) >> 16)
               + SYM.pack(b'base', 4, n-1, 0, 2, 0)+SYM.pack(struct.pack('<II', 0, 4), 8, n, 0, 2, 0))
    return (header(n, rel+len(records), 5)+first+padding*(n-3)+data+exports+b'\xc3'
            + strings+cells+records+symbols+struct.pack('<I', 13)+b'_EXPORTS\0')


def overflow():
    # Reuse the existing fixture's payload and IMAGE_SCN_LNK_NRELOC_OVFL
    # marker. Widen each COFF symbol and adjust affected file offsets.
    small, labels = objects['overflow']()
    start, count = struct.unpack_from('<II', small, 8)
    sec = list(SECTION.unpack_from(small, 20))
    sec[4] += 36
    sec[5] += 36
    symbols = b''.join(SYM.pack(*coff['SYMBOL'].unpack_from(small, start+i*18))
                       for i in range(count))
    return (header(1, start+36, count)+SECTION.pack(*sec)+small[60:start]
            + symbols+struct.pack('<I', 4)), labels


def malformed(good):
    start, = struct.unpack_from('<I', good, 48)
    names, api = 56+40, 56+80
    table, rel = struct.unpack_from('<II', good, api+20)
    yield good[:55]
    yield good[:-1]
    yield coff['short'](b'EXPORTS')
    for pos, fmt, value in [
        (2, 'H', 0), (4, 'H', 0), (4, 'H', 1), (6, 'H', 0x14c),
        (12, 'I', 0), (28, 'I', 1), (32, 'I', 1), (36, 'I', 1), (40, 'I', 1),
        (44, 'I', 0), (44, 'I', 0xffffffff), (48, 'I', 56), (52, 'I', 0xffffffff),
        (names+20, 'I', table), (api+20, 'I', start), (api+16, 'I', 0xffffffff),
        (api+24, 'I', table), (api+24, 'I', 20), (api+32, 'H', 65535),
        (api+36, 'I', 0x41100040), (rel, 'I', 9), (rel+4, 'I', 2),
        (rel+4, 'I', 5), (rel+8, 'H', 2), (rel+10, 'I', 8), (rel+14, 'I', 2),
        (table+8, 'q', -5), (table+24, 'Q', 0xffffffff),
        (table+40, 'Q', 1), (start+39, 'B', 5), (start+54, 'B', 5),
        (start+72, 'I', 65538), (start+72, 'I', 0xffffffff),
        (start+84, 'I', 3), (start+88, 'I', 56), (start+92, 'I', 65539),
        (start+99, 'B', 1), (start+100, 'I', 0xffffffff),
    ]:
        bad = bytearray(good)
        struct.pack_into('<'+fmt, bad, pos, value)
        yield bad
    bad = bytearray(good)
    bad[start:start+8] = b'EXPORTS\0'
    yield bad


def check(work, bin_dir):
    manifest = fixture_manifest(suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {k: manifest[k] for k in ('/PROGRAMS/OBJ2DEF.BIN', '/LIB/UNICODE.K64')}
    native, high, small = clang_api(), fixture(65536), fixture(3)
    many, labels = overflow()
    inputs = {'main.c': objects['CLIENT'], 'clang.obj': native, 'high.obj': high,
              'many.obj': many, 'valid.obj': small}
    cases = [
        (TOOL+'--library '+LIB+' /clang.obj /high.obj /valid.obj', 0),
        ('/main.c /clang.def -o /clang.bin', 0), ('!/clang.bin', 42),
        ('/main.c /high.def -o /high.bin', 0), ('!/high.bin', 42),
        (TOOL+'/many.obj', 0),
    ]
    bad = list(malformed(small))
    for i, data in enumerate(bad):
        name = f'bad{i}'
        inputs[name+'.o'] = small
        inputs[name+'.obj'] = data
        cases.append((TOOL+f'/{name}.o /{name}.obj', 1))
    for name, data in inputs.items():
        path = work/name
        path.write_bytes(data)
        extra['/'+name] = path
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _ in cases], memory=128)
    for (cmd, expected), (rc, log) in zip(cases, results, strict=True):
        assert rc == expected, (cmd, expected, rc, log[:300])
        if expected == 1:
            assert log.strip().endswith(cmd.split()[-1].encode()), (cmd, log)
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    expected = objects['definition'](LIB, API)
    assert read('/clang.def') == read('/high.def') == read('/valid.def') == expected
    assert read('/clang.obj') == native and read('/high.obj') == high
    assert read('/many.def') == objects['definition']('/many.obj', labels)
    for i in range(len(bad)):
        assert read(f'/bad{i}.def') == objects['definition'](f'/bad{i}.o', API)
    print('PASS Clang and AMD64 BigObj high sections, ADDR64, 65536 relocations and KTCC DEF clients')
    print(f'PASS {len(bad)} invalid or unsupported inputs leave writable definitions unchanged')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-obj2def-bigobj.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
