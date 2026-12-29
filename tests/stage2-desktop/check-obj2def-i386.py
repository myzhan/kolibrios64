#!/usr/bin/env python3
"""Extract i386 ELF and BigObj export tables, then import a native K64 module."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
legacy = runpy.run_path(str(HERE/'check-ar-i386.py'))
clink = runpy.run_path(str(HERE/'check-clink.py'))
big = runpy.run_path(str(HERE/'check-obj2def-bigobj.py'))
elf = runpy.run_path(str(HERE/'check-objcopy-elf32.py'))
ROOT, suite, objects, TOOL, LIB, API = (big[k] for k in ('ROOT', 'suite', 'objects', 'TOOL', 'LIB', 'API'))
SOURCE = br'''
extern int f(void);
const char names[] __attribute__((section(".names"))) =
    "base:utf8.count_codepoints\0utf8.validate";
struct Pair { const char *name; int (*value)(void); };
const struct Pair EXPORTS[] __attribute__((section(".defapi"))) = {
    {names+5,f}, {names+sizeof("base:utf8.count_codepoints"),f}, {0,0}
};
'''


def elf_object(high=False):
    source = SOURCE
    if high:
        # Force both the name and table symbols through SHT_SYMTAB_SHNDX.
        pad = ''.join(f'.section .pad{i},"aw",@nobits\n' for i in range(65536))+'.text\n'
        pad = pad.replace('"', '\\"').replace('\n', '\\n')
        source = f'__asm__("{pad}");'.encode()+source
    return subprocess.check_output([os.environ.get('CLANG', 'clang'), '-target', 'i386-linux-gnu',
        '-ffreestanding', '-fno-pic', '-fno-addrsig', '-O0', '-x', 'c', '-c', '-', '-o', '-'],
        input=source)


def verify_high_elf(data):
    start, = struct.unpack_from('<I', data, 32)
    n = elf['SECTION'].unpack_from(data, start)[5]
    assert n > 65536
    sections = list(elf['SECTION'].iter_unpack(data[start:start+40*n]))
    symbols, = (s for s in sections if s[1] == 2)
    indices, = (s for s in sections if s[1] == 18)
    names = sections[symbols[6]][4]
    high = {}
    for i in range(symbols[5]//16):
        name, _, _, _, _, idx = elf['SYMBOL'].unpack_from(data, symbols[4]+16*i)
        if idx == 65535:
            label = data[names+name:data.index(0, names+name)]
            high[label], = struct.unpack_from('<I', data, indices[4]+4*i)
    assert high[b'names'] > 65535 and high[b'EXPORTS'] > 65535


def explicit(obj):
    # Move the name symbol inside the string so that the first R_386_32
    # must apply a negative explicit addend. Poison the former inline value.
    result = bytearray(obj.data)
    start = obj.table[obj.names.index('.symtab')][4]
    symbol, = (i for i, s in enumerate(obj.symbols) if s[0] == 'names')
    struct.pack_into('<I', result, start+16*symbol+4, 6)
    api = obj.table[obj.names.index('.defapi')][4]
    rel = obj.pos+40*obj.names.index('.rel.defapi')
    records = bytearray()
    for off, info in struct.iter_unpack('<II', obj.section('.rel.defapi')):
        addend, = struct.unpack_from('<I', result, api+off)
        if info >> 8 == symbol:
            addend -= 6
        records.extend(struct.pack('<IIi', off, info, addend))
        struct.pack_into('<I', result, api+off, 0x7fffffff)
    struct.pack_into('<I', result, rel+4, 4)
    struct.pack_into('<II', result, rel+16, len(result), len(records))
    struct.pack_into('<I', result, rel+36, 12)
    return bytes(result+records)


def compact_big():
    # Keep i386 byte fixups and absolute R_PCRLONG outside the table.
    section, symbol = big['SECTION'], big['SYM']
    names = ('\0'.join(API)+'\0').encode()
    rows = struct.pack('<iIiI8x', -4, 0, len(API[0])-3, 0)
    records = b''.join(struct.pack('<IIH', 4*i, index, 6)
                       for i, index in enumerate([1, 0, 1, 0]))
    other = struct.pack('<IIHIIH', 7, 0, 15, 3, 0xffffffff, 20)
    first = 56+40*2
    table = first+8+len(other)
    rel = table+len(rows)+len(names)
    return (legacy['i386'](big['header'](2, rel+len(records), 3))
            + section.pack(b'.text', 0, 0, 8, first, first+8, 0, 2, 0, 0x60100020)
            + section.pack(b'.api', 0, 0, len(rows)+len(names), table, rel, 0, 4, 0, 0x40100040)
            + bytes(8)+other+rows+names+records
            + symbol.pack(b'_f', 0, 1, 32, 2, 0)
            + symbol.pack(b'_names', len(rows)+4, 2, 0, 2, 0)
            + symbol.pack(b'_EXPORTS', 0, 2, 0, 2, 0)+struct.pack('<I', 4))


def corrupt(data, changes):
    for off, fmt, value in changes:
        bad = bytearray(data)
        struct.pack_into('<'+fmt, bad, off, value)
        yield bytes(bad)


def malformed(obj, wide):
    rel = obj.pos+40*obj.names.index('.rel.defapi')
    r = obj.table[obj.names.index('.rel.defapi')][4]
    api = obj.table[obj.names.index('.defapi')][4]
    sym = obj.table[obj.names.index('.symtab')][4]
    table, = (sym+16*i for i, s in enumerate(obj.symbols) if s[0] == 'EXPORTS')
    label, = (sym+16*i for i, s in enumerate(obj.symbols) if s[0] == 'names')
    yield obj.data[:51]
    yield from corrupt(obj.data, [
        (4, 'B', 2), (5, 'B', 2), (16, 'H', 2), (18, 'H', 62), (32, 'I', 0xfffffff0),
        (46, 'H', 64), (48, 'H', 0xff00), (50, 'H', 65535),
        (table+8, 'I', 16), (table+14, 'H', 0xfff1), (label+14, 'H', 0xffff),
        (label+14, 'H', 0xfff2), (rel+24, 'I', 0), (rel+36, 'I', 24),
        (r+4, 'B', 2), (r+4, 'I', 1), (r+4, 'I', 0xffffff01), (r+8, 'I', 0),
        (api, 'I', 0xffffffff), (api+16, 'I', 42)])
    table, rel = struct.unpack_from('<II', wide, 56+40+20)
    r = 56+40*2+8
    yield from corrupt(wide, [
        (6, 'H', 0x8664), (6, 'H', 0x1c4), (r, 'I', 8), (r+8, 'H', 6),
        (r+10, 'I', 5), (r+18, 'H', 6), (rel+4, 'I', 3), (rel+8, 'H', 1),
        (table, 'i', -5), (table+16, 'I', 1)])


def check(work, kernel, llvm, upstream):
    manifest = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {k: manifest[k] for k in ('/PROGRAMS/OBJ2DEF.BIN', '/PROGRAMS/CLINK.BIN', '/LIB/UNICODE.K64')}
    obj = elf['Object'](elf_object())
    assert obj.relocs('.rel.defapi') == [(0, 1, 'names'), (4, 1, 'f'), (8, 1, 'names'), (12, 1, 'f')]
    high = elf_object(True)
    verify_high_elf(high)
    wide = compact_big()
    files = {'main.c': objects['CLIENT'], 'a.obj': legacy['original'](upstream)['a.obj'],
             'api.obj': legacy['clang'](SOURCE), 'pad.obj': legacy['i386'](clink['bigobj']()),
             'small.o': obj.data, 'rela.o': explicit(obj), 'high.o': high, 'wide.obj': wide}
    link = clink['LINK']+'--no-undefined '
    cases = [
        (TOOL+'--help', 0), (link+'/a.obj /api.obj -o /both.obj', 0),
        (link+'/pad.obj /a.obj /api.obj -o /big.obj', 0),
        (TOOL+'--library '+LIB+' /both.obj /big.obj /wide.obj /small.o /rela.o /high.o', 0),
        ('/main.c /big.def -o /coff.bin', 0), ('!/coff.bin', 42),
        ('/main.c /high.def -o /elf.bin', 0), ('!/elf.bin', 42)]
    broken = list(malformed(obj, wide))
    for i, data in enumerate(broken):
        files[f'e{i}.o'] = obj.data
        files[f'e{i}.obj'] = data
        cases.append((TOOL+f'/e{i}.o /e{i}.obj', 1))
    for name, data in files.items():
        path = work/name
        path.write_bytes(data)
        extra['/'+name] = path
    result = suite['run_batch'](work, kernel, extra, [cmd for cmd, _ in cases], memory=256, disk_mib=48)
    for (cmd, expected), (status, log) in zip(cases, result, strict=True):
        assert expected == status, (cmd, status, log[:300])
        if expected == 1:
            assert log.strip().endswith(cmd.split()[-1].encode()), (cmd, log)
    assert b'ELF32' in result[0][1]
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    for name in ('both', 'big', 'wide', 'small', 'rela', 'high'):
        assert read('/'+name+'.def') == objects['definition'](LIB, API)
    for i in range(len(broken)):
        assert read(f'/e{i}.def') == objects['definition'](f'/e{i}.o', API)
    data = read('/big.obj')
    _, _, _, cpu, _, _, n, start, count = big['HEADER'].unpack_from(data)
    assert cpu == 0x14c and n > 65536
    symbols = {}
    i = 0
    while i < count:
        name, _, section, _, _, aux = big['SYM'].unpack_from(data, start+20*i)
        symbols[name.rstrip(b'\0')] = section
        i += 1+aux
    assert symbols[b'EXPORTS'] > 65535 and symbols[b'_names'] > 65535 and symbols[b'_f']
    print(f'PASS {len(cases)} guest commands, Clink i386 BigObj, ELF32 REL/RELA, SHN_XINDEX, two K64 clients')
    print(f'PASS {len(broken)} invalid conversions preserve the writable DEF')
    if llvm:
        (work/'big.obj').write_bytes(data)
        for name, fmt in [('big.obj', b'COFF-i386'), ('high.o', b'elf32-i386'), ('rela.o', b'elf32-i386')]:
            report = subprocess.run([llvm/'llvm-readobj', '--file-headers', '--relocations', name],
                                    cwd=work, capture_output=True, check=True)
            assert fmt in report.stdout and not report.stderr, report.stderr
            assert (b'IMAGE_REL_I386_DIR32' if name.endswith('.obj') else b'R_386_32') in report.stdout
        print('PASS LLVM reads Clink output and i386 ELF relocation tables')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--require-upstream', action='store_true')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    tools = legacy['bsd']['llvm_tools']()
    if tools and not (tools/'llvm-readobj').is_file():
        tools = None
    if not tools and args.require_llvm:
        parser.error('set LLVM_BIN to a directory with llvm-readobj')
    with tempfile.TemporaryDirectory(prefix='k64-obj2def-i386.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), tools, args.require_upstream)
