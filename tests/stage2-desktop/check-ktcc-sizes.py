#!/usr/bin/env python3
"""Check ELF64 Z+A relocations from fasm2 through partial and final links."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
sections = runpy.run_path(str(HERE/'check-ktcc-archives.py'))['sections']
ROOT = suite['ROOT']
SIZE32, SIZE64 = 32, 33


def rows(obj):
    _, table = sections(obj)['.rela.data']
    assert table[1] == 4 and table[9] == 24
    return [i for i in range(table[4], table[4]+table[5], table[9])
            if struct.unpack_from('<Q', obj, i)[0] in (0, 8)]


def check(work, binary):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    asm = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    subprocess.run([asm, "-iInclude 'fasm2.inc'", HERE/'ktcc-sizes.asm', work/'ref.o'],
                   env=dict(os.environ, INCLUDE=str(fork/'include')), check=True)
    obj = bytearray((work/'ref.o').read_bytes())
    first, second = sorted(rows(obj), key=lambda at: struct.unpack_from('<Q', obj, at)[0])
    assert struct.unpack_from('<I', obj, first+12) == struct.unpack_from('<I', obj, second+12)
    files = {}

    def add(name, data):
        path = work/name
        path.write_bytes(data)
        files['/'+name] = path

    def field(at, kind, addend):
        struct.pack_into('<I', obj, at+8, kind)
        struct.pack_into('<q', obj, at+16, addend)

    field(second, SIZE64, 0x100000005)
    for name, addend in [('sizes', -2), ('under', -38), ('over', 0x100000000-37)]:
        field(first, SIZE32, addend)
        add(name+'.o', obj)
    add('data.c', b'unsigned char payload[37]={1};\n')
    add('test.c', b'''
        extern struct { unsigned size, sentinel; unsigned long wide; } sizes;
        int inspect(void) {
            return sizes.size==35 && sizes.sentinel==0x10203040 &&
                   sizes.wide==0x10000002aUL ? 42 : 7;
        }
    ''')
    add('main.c', b'int inspect(void); int main(void){return inspect();}\n')
    add('foreign.def', b'LIBRARY /foreign.k64\nEXPORTS\npayload\n')
    cases = [
        ('-r sizes.o -o /mid.o', 0),
        ('/mid.o data.c test.c main.c -o /keep.bin', 0),
        ('!/keep.bin', 42),
        ('-shared data.c sizes.o test.c -o /sizes.k64', 0),
        ('main.c /sizes.def -o /call.bin', 0),
        ('!/call.bin', 42),
        ('under.o data.c test.c main.c -o /keep.bin', 1),
        ('over.o data.c test.c main.c -o /keep.bin', 1),
        ('sizes.o test.c main.c foreign.def -o /keep.bin', 1),
        ('!/keep.bin', 42),
    ]
    results = suite['run_batch'](work, binary, files, [cmd for cmd, _ in cases])
    for (cmd, want), (status, log) in zip(cases, results):
        assert status == want, (cmd, status, log[:400])
        if want == 1:
            reason = b'unknown imported symbol size' if 'foreign' in cmd else b'exceeds 32 bits'
            assert reason in log, (cmd, log)
    volume = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    mid = volume.read('/MID.O')
    assert sorted((struct.unpack_from('<I', mid, i+8)[0], struct.unpack_from('<q', mid, i+16)[0])
                  for i in rows(mid)) == [(SIZE32, -2), (SIZE64, 0x100000005)]
    print('PASS SIZE32 and SIZE64 partial link, executable, shared module, overflow and input protection')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-sizes.', dir='/tmp') as work:
        check(Path(work), parser.parse_args().bin_dir.resolve())
