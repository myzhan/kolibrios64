#!/usr/bin/env python3
"""Resolve real high-section EXPORTS tables and link generated DEF files in K64."""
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
wide = runpy.run_path(str(HERE/'check-ktcc-sections.py'))
ROOT, TOOL, suite = (objects[k] for k in ('ROOT', 'TOOL', 'suite'))
SECTION = struct.Struct('<IIQQQQIIQQ')
API = ['utf8.count_codepoints', 'utf8.validate']
LIB = '/lib/unicode.k64'


def compile_api(n):
    # Use empty NOBITS sections to force Clang's own SHNDX writer. Only
    # padding and the absolute symbol need assembler directives. Clang
    # emits all definitions, name pointers, addends and code from C.
    padding = ''.join(f'.section .pad{i},"aw",@nobits\n' for i in range(n))
    padding += '.text\n.globl absolute\n.set absolute,37\n'
    padding = padding.replace('"', '\\"').replace('\n', '\\n')
    lines = [f'__asm__("{padding}");', r'''
        int common;
        struct Pair { const char *name; void (*value)(void); };
        static void fn(void) {}
        const char names[] __attribute__((section(".defnames"))) =
            "base:utf8.count_codepoints\0utf8.validate";
    ''']
    lines += [f'const int gap{i} __attribute__((section(".gap{i}"))) = {i};'
              for i in range(16)]
    lines.append(r'''
        const struct Pair EXPORTS[] __attribute__((section(".defapi"))) = {
            {names+5,fn}, {names+sizeof("base:utf8.count_codepoints"),fn}, {0,0}
        };
    ''')
    return subprocess.check_output([os.environ.get('CLANG', 'clang'), '-target', 'x86_64-linux-gnu',
                                    '-ffreestanding', '-fcommon', '-O0', '-fno-addrsig',
                                    '-x', 'c', '-c', '-', '-o', '-'], input='\n'.join(lines).encode())


def tables(data):
    start, = struct.unpack_from('<Q', data, 40)
    count, = struct.unpack_from('<H', data, 60)
    if not count:
        count = SECTION.unpack_from(data, start)[5]
    records = list(SECTION.iter_unpack(data[start:start+count*64]))
    symtab, = (i for i, s in enumerate(records) if s[1] == 2)
    tab = records[symtab]
    strings = records[tab[6]][4]
    symbols = {}
    for i in range(tab[5]//24):
        pos = tab[4]+24*i
        name, _, _, section = struct.unpack_from('<IBBH', data, pos)
        label = data[strings+name:data.index(0, strings+name)]
        symbols[label] = (i, pos, section)
    return start, records, symtab, symbols


def malformed(obj):
    # Add one valid all-zero side table, then corrupt individual fields
    # on a compact input that would otherwise produce the expected DEF.
    start, headers, symtab, symbols = tables(obj)
    assert start+64*len(headers) == len(obj)
    n = headers[symtab][5]//24
    data = bytearray(obj[:start])+bytes(4*n)
    data.extend(bytes(-len(data) % 8))
    offset = len(data)
    data.extend(obj[start:])
    extra = len(data)
    data.extend(SECTION.pack(0, 18, 0, 0, start, 4*n, symtab, 0, 4, 4))
    struct.pack_into('<Q', data, 40, offset)
    struct.pack_into('<H', data, 60, len(headers)+1)
    duplicate = data+data[extra:]
    struct.pack_into('<H', duplicate, 60, len(headers)+2)
    yield duplicate
    i, name, _ = symbols[b'names']
    _, api, _ = symbols[b'EXPORTS']
    for pos, fmt, value in [
        (60, 'H', 0xff00), (60, 'H', 0), (62, 'H', 0xffff),
        (offset+32, 'Q', 1), (offset+40, 'I', 1), (extra+40, 'I', 0),
        (extra+32, 'Q', 4*n-4), (extra+56, 'Q', 8), (extra+8, 'Q', 1),
        (extra+44, 'I', 1), (extra+24, 'Q', start+1), (start, 'I', 1),
        (start+4*i, 'I', 65536), (name+6, 'H', 0xffff), (name+6, 'H', 0xfff2),
        (api+6, 'H', 0xff00), (api+6, 'H', 0xffff),
    ]:
        bad = bytearray(data)
        struct.pack_into('<'+fmt, bad, pos, value)
        yield bad
    struct.pack_into('<H', data, name+6, 0xffff)
    for value in (1, 0x10000):
        struct.pack_into('<I', data, start+4*i, value)
        yield bytes(data)
    struct.pack_into('<H', data, 60, 0)
    struct.pack_into('<Q', data, offset+32, (1 << 32)+len(headers)+1)
    yield data


def check(work, bin_dir):
    manifest = fixture_manifest(suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {k: manifest[k] for k in ('/PROGRAMS/OBJ2DEF.BIN', '/LIB/UNICODE.K64')}
    small = compile_api(0)
    high = compile_api(0xfff1-tables(small)[3][b'names'][2])
    _, indices = wide['inspect_extended'](high)
    assert indices[b'names'] == (0xffff, 0xfff1) and indices[b'EXPORTS'][1] > 65535
    _, headers, _, symbols = tables(high)
    x, = (s for s in headers if s[1] == 18)
    i, pos, _ = symbols[b'names']
    special = bytearray(high)
    # The real name section has number 0xfff1. The same literal value in
    # st_shndx is SHN_ABS, so it must never resolve to the name bytes.
    struct.pack_into('<H', special, pos+6, 0xfff1)
    struct.pack_into('<I', special, x[4]+4*i, 0)
    bad = [*malformed(small), special]
    inputs = {'main.c': objects['CLIENT'], 'high.o': high, 'regular.o': small}
    cases = [
        ('-r /high.o -o /linked.o', 0),
        (TOOL+'--library '+LIB+' /high.o /regular.o /linked.o', 0),
        ('/main.c /high.def -o /clang.bin', 0), ('!/clang.bin', 42),
        ('/main.c /linked.def -o /linked.bin', 0), ('!/linked.bin', 42),
    ]
    for i, broken in enumerate(bad):
        name = f'bad{i}'
        inputs[name+'.o'] = small
        inputs[name+'.obj'] = broken
        # Both inputs name the same destination. The valid first input
        # creates a writable DEF, which the failing second must preserve.
        cases.append((TOOL+f'/{name}.o /{name}.obj', 1))
    for name, data in inputs.items():
        path = work/name
        path.write_bytes(data)
        extra['/'+name] = path
    result = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _ in cases], memory=256,
                                disk_mib=48)
    for (cmd, expected), (rc, log) in zip(cases, result, strict=True):
        assert rc == expected, (cmd, rc, log[:300])
        if expected == 1:
            assert log.strip().endswith(cmd.split()[-1].encode()), log
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/high.o') == high
    names, indices = wide['inspect_extended'](read('/linked.o'))
    assert names > 65535 and indices[b'EXPORTS'][1] > 65535 and indices[b'names'][1] > 0xfeff
    expected = objects['definition'](LIB, API)
    assert read('/high.def') == read('/linked.def') == read('/regular.def') == expected
    for i in range(len(bad)):
        assert read(f'/bad{i}.def') == objects['definition'](f'/bad{i}.o', API)
    print('PASS Clang and KTCC extended EXPORTS, high name references, DEF imports and executable clients')
    print(f'PASS {len(bad)} malformed ELF64 inputs and writable output protection')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-obj2def-xindex.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
