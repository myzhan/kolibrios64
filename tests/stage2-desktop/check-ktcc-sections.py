#!/usr/bin/env python3
"""Exercise ordinary and extended ELF64 section indices in the native KTCC linker."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
groups = runpy.run_path(str(HERE/'check-ktcc-groups.py'))
suite = groups['suite']
ROOT = groups['ROOT']
LIMIT = 0xfeff


def compile_unit(entry, bias, count=400):
    calls = '+'.join(f'part<{i}>()' for i in range(count))
    src = f'''
        extern "C" int identity(int);
        template<int I> __attribute__((noinline)) int part() {{
            return identity(I+{bias});
        }}
        extern "C" int {entry}() {{return {calls};}}
    '''
    return subprocess.check_output([os.environ.get('CLANG', 'clang'),
        '-target', 'x86_64-unknown-linux-gnu', '-O1', '-ffunction-sections', '-fPIC',
        '-ffreestanding', '-fno-exceptions', '-fno-asynchronous-unwind-tables',
        '-x', 'c++', '-c', '-', '-o', '-'], input=src.encode())


def cross_group(obj):
    # Select two distinct group owners that would alias in an 8-bit map.
    start, table = groups['headers'](obj)
    assert len(table) > 1024
    earlier = {}
    for i, h in enumerate(table):
        if h[1] != 17:
            continue
        members = struct.unpack_from('<II', obj, h[4]+4)
        code = next(k for k in members if table[k][1] == 1)
        rela = next(k for k in members if table[k][1] == 4)
        if i % 256 in earlier:
            bad = bytearray(obj)
            struct.pack_into('<I', bad, start+64*rela+44, earlier[i % 256])
            return bad
        earlier[i % 256] = code
    raise AssertionError('expected a pair of groups with colliding low bytes')


def padded(obj, total):
    # Add empty debug records to reach the ordinary limit without giving
    # the program a larger runtime footprint or requiring extended indices.
    start, table = groups['headers'](obj)
    end = start+64*len(table)
    assert end == len(obj)
    _, names = struct.unpack_from('<HH', obj, 60)
    strings = table[names]
    offset = obj.index(b'.comment\0', strings[4], strings[4]+strings[5])-strings[4]
    record = struct.pack('<IIQQQQIIQQ', offset, 1, 0, 0, 0, 0, 0, 0, 1, 0)
    data = bytearray(obj)
    struct.pack_into('<H', data, 60, total)
    return data+record*(total-len(table))


def many_sections(n, prefix):
    # KTCC contributes section zero, text/data/bss and three metadata
    # sections. Exercise the last usable slot with actual output sections.
    hdr = struct.Struct('<IIQQQQIIQQ')
    names = bytearray(b'\0.strtab\0.symtab\0')
    bodies = bytearray()
    for i in range(n):
        bodies += hdr.pack(len(names), 8, 3, 0, 0, 8, 0, 0, 8, 0)
        names += f'.{prefix}{i}\0'.encode()
    ident = b'\x7fELF\x02\x01\x01'
    sym = bytes(24)
    offset = (64+len(sym)+len(names)+7) & ~7
    obj = struct.pack('<16sHHIQQQIHHHHHH', ident, 1, 62, 1, 0, 0, offset,
                      0, 64, 0, 0, 64, n+3, 1)
    return ((obj+sym+names).ljust(offset, b'\0')+bytes(64)
            +hdr.pack(1, 3, 0, 0, 88, len(names), 0, 0, 1, 0)
            +hdr.pack(9, 2, 0, 0, 64, 24, 1, 1, 8, 24)+bodies)


def extended_object():
    # Make Clang itself choose SHN_XINDEX. In the KTCC output the first
    # six slots are reserved for the null section and standard sections.
    # Deliberately give real sections the numbers of ABS and COMMON.
    lines = []
    targets = {0xfff1: 'a', 0xfff2: 'b', 0x10000: 'c'}
    for i in range(0x10001-6):
        lines.append(f'.section .storage{i},"aw",@nobits')
        if i+6 in targets:
            name = targets[i+6]
            lines.extend([f'.globl {name}', name+':', '.zero 4'])
    lines.append("""
        .comm common,4,4
        .globl absolute
        .set absolute,37
        .section .late,"ax",@progbits
        .globl late
        late:
        mov a(%rip),%eax
        add b(%rip),%eax
        add c(%rip),%eax
        add common(%rip),%eax
        ret
    """)
    return subprocess.check_output([os.environ.get('CLANG', 'clang'),
        '-target', 'x86_64-unknown-linux-gnu', '-x', 'assembler', '-c', '-', '-o', '-'],
        input='\n'.join(lines).encode())


def inspect_extended(data, *, expected=None):
    start, = struct.unpack_from('<Q', data, 40)
    count, names = struct.unpack_from('<HH', data, 60)
    assert count == 0
    def header(i):
        return struct.unpack_from('<IIQQQQIIQQ', data, start+64*i)
    count = header(0)[5]
    assert start+count*64 <= len(data)
    if expected:
        assert count == expected and names == LIMIT
        return
    assert count > 65536
    if names == 0xffff:
        names = header(0)[6]
    assert 0 < names < count and header(names)[1] == 3
    xt, = (header(i) for i in range(count) if header(i)[1] == 18)
    tab = header(xt[6])
    assert tab[1] == 2 and tab[9] == 24 and xt[9] == 4 and xt[5]*6 == tab[5]
    names_base = header(tab[6])[4]
    symbols = {}
    for i in range(tab[5]//24):
        off, _, _, idx = struct.unpack_from('<IBBH', data, tab[4]+24*i)
        extra, = struct.unpack_from('<I', data, xt[4]+4*i)
        if idx == 0xffff:
            assert LIMIT < extra < count
        else:
            assert not extra
        at = names_base+off
        symbols[data[at:data.index(0, at)]] = (idx, extra)
    assert symbols[b'absolute'] == (0xfff1, 0) and symbols[b'common'] == (0xfff2, 0)
    return names, symbols


def malformed():
    # Compact malformed inputs exercise the validation before a failed
    # partial link can truncate a writable destination.
    hdr = struct.Struct('<IIQQQQIIQQ')
    unit = bytearray(many_sections(1, 'bad'))
    start, = struct.unpack_from('<Q', unit, 40)
    bad = bytearray(unit)
    struct.pack_into('<H', bad, 60, 0)
    struct.pack_into('<Q', bad, start+32, (1 << 32)+4)
    yield 'huge', bad
    struct.pack_into('<H', unit, 60, 5)
    unit += hdr.pack(1, 18, 0, 0, 64, 4, 2, 0, 4, 4)
    for name, offset, fmt, value in [
        ('wrongtab', start+4*64+40, 'I', 1),
        ('shorttab', start+4*64+32, 'Q', 0),
        ('unused', 64, 'I', 3),
        ('noindex', 70, 'H', 0xffff),
        ('badnames', 62, 'H', 0xffff),
    ]:
        bad = bytearray(unit)
        struct.pack_into('<'+fmt, bad, offset, value)
        yield name, bad


def check(work, binary):
    left, right = compile_unit('left', 1), compile_unit('right', 9)
    wide = extended_object()
    inspect_extended(wide)
    sdk = suite['SDK']
    files = {sdk+'LIB/LIBTCC.A': ROOT/'build/user-ktcc/libtcc.a'}
    broken = {name+'.o': data for name, data in malformed()}
    for name, data in {
        **broken,
        'ext.o': wide,
        'run.c': b'''extern int a,b,c,common; int late(void);
            int main(void) {a=10; b=20; c=8; common=4; return late();}
        ''',
        'embed.c': b'''#include <libtcc.h>
            int main(void) {
                TCCState *s=tcc_new();
                if(!s || tcc_set_output_type(s,TCC_OUTPUT_OBJ) ||
                   tcc_add_file(s,"/out.o",TCC_FILETYPE_BINARY) ||
                   tcc_output_file(s,"/copy.o")) return 1;
                tcc_delete(s);
                return 0;
            }
        ''',
        'wide.o': many_sections(LIMIT-7, 'part'), 'more.o': many_sections(1, 'new'),
        'left.o': left, 'right.o': right, 'cross.o': cross_group(left),
        'limit.o': padded(left, LIMIT), 'reserved.o': padded(left, LIMIT+1),
        'main.c': b'''int left(void); int right(void);
            int identity(int n) {return n;}
            int main(void) {return left()==80200 && right()==80200 ? 42 : 1;}
        '''
    }.items():
        path = work/name
        path.write_bytes(data)
        files['/'+name] = path
    cases = [
        ('-r wide.o -o /max.o', 0),
        ('-r /max.o -o /again.o', 0),
        ('-r left.o right.o -o /both.o', 0),
        # Use a writable guest-produced file. It must still link below.
        *[('-r '+name+' -o /both.o', 1) for name in broken],
        ('-r /max.o more.o -o /first.o', 0),
        ('-r ext.o -o /out.o', 0),
        ('-Wl,--whole-archive -ltcc -run embed.c', 0),
        ('run.c /copy.o -o /run.bin', 0), ('!/run.bin', 42),
        ('main.c /both.o -o /test.bin', 0), ('!/test.bin', 42),
        ('main.c limit.o right.o -o /test.bin', 0), ('!/test.bin', 42),
        ('main.c cross.o right.o -o /test.bin', 1),
        ('main.c reserved.o right.o -o /test.bin', 1), ('!/test.bin', 42),
    ]
    results = suite['run_batch'](work, binary, files, [cmd for cmd, _ in cases], memory=256, disk_mib=64)
    for (cmd, expected), (rc, log) in zip(cases, results):
        assert rc == expected, (cmd, rc, log[:500])
        if expected == 1:
            assert b'invalid ELF64 object' in log, log
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    maximum = disk.read('/max.o')
    assert struct.unpack_from('<H', maximum, 60)[0] == LIMIT
    assert disk.read('/again.o') == maximum
    inspect_extended(disk.read('/first.o'), expected=LIMIT+1)
    out = disk.read('/out.o')
    names, symbols = inspect_extended(out)
    assert names > 65536
    for name, index in [(b'a', 0xfff1), (b'b', 0xfff2), (b'c', 0x10000)]:
        assert symbols[name] == (0xffff, index), symbols
    assert out == disk.read('/copy.o')
    print('PASS Clang extended input, KTCC and libtcc partial links, high relocations, ABS and COMMON')
    _, table = groups['headers'](disk.read('/both.o'))
    assert len(table) > 1024 and sum(h[1] == 17 for h in table) == 400
    print('PASS 400 COMDAT groups, high section identities, partial link, execution and 65279-section input/output')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-sections.', dir='/tmp') as work:
        check(Path(work), parser.parse_args().bin_dir.resolve())
