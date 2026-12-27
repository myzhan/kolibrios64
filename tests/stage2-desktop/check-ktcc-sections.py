#!/usr/bin/env python3
"""Exercise ordinary ELF section indices above 255 in the native KTCC linker."""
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


def check(work, binary):
    left, right = compile_unit('left', 1), compile_unit('right', 9)
    files = {}
    for name, data in {
        'protected.o': b'do not overwrite',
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
        ('-r /max.o more.o -o /protected.o', 1),
        ('-r /max.o -o /again.o', 0),
        ('-r left.o right.o -o /both.o', 0),
        ('main.c /both.o -o /test.bin', 0), ('!/test.bin', 42),
        ('main.c limit.o right.o -o /test.bin', 0), ('!/test.bin', 42),
        ('main.c cross.o right.o -o /test.bin', 1),
        ('main.c reserved.o right.o -o /test.bin', 1), ('!/test.bin', 42),
    ]
    results = suite['run_batch'](work, binary, files, [cmd for cmd, _ in cases], memory=256)
    for (cmd, expected), (rc, log) in zip(cases, results):
        assert rc == expected, (cmd, rc, log[:500])
        if expected == 1:
            expected_error = b'too many ELF sections' if 'more.o' in cmd else b'invalid ELF64 object'
            assert expected_error in log, log
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    maximum = disk.read('/max.o')
    assert struct.unpack_from('<H', maximum, 60)[0] == LIMIT
    assert disk.read('/again.o') == maximum
    assert disk.read('/protected.o') == b'do not overwrite'
    _, table = groups['headers'](disk.read('/both.o'))
    assert len(table) > 1024 and sum(h[1] == 17 for h in table) == 400
    print('PASS 400 COMDAT groups, high section identities, partial link, execution and 65279-section input/output')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-sections.', dir='/tmp') as work:
        check(Path(work), parser.parse_args().bin_dir.resolve())
