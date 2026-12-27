#!/usr/bin/env python3
"""Rebuild tiny_libmaker in the guest and index a Clang extended-section object."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
wide = runpy.run_path(str(HERE/'check-ktcc-sections.py'))
suite, ROOT = wide['suite'], wide['ROOT']


def check(work, binary):
    maker = ROOT/'user/ktcc/tiny_libmaker.c'
    files = {'/maker.c': maker}
    bad = {name+'.o': data for name, data in wide['malformed']()}
    for name, data in {
        **bad, 'ext.o': wide['extended_object'](),
        'main.c': b'''int late(void); extern int a,b,c,common;
            int main(void) {a=20; b=1; c=14; common=7; return late();}
        '''
    }.items():
        (work/name).write_bytes(data)
        files['/'+name] = work/name
    subprocess.run([os.environ.get('CLANG', 'clang'), '-DK64_HOST', '-std=c11', '-O2',
                    maker, '-o', work/'maker'], check=True)
    subprocess.run([work/'maker', 'rcs', 'host.a', 'ext.o'], cwd=work, check=True)
    cases = [('-Werror maker.c -o /mk.bin', 0), ('!/mk.bin rcs /guest.a ext.o', 0)]
    cases.extend(('!/mk.bin rcs /guest.a '+name, 2) for name in bad)
    cases.extend([('main.c /guest.a -o /run.bin', 0), ('!/run.bin', 42)])
    results = suite['run_batch'](work, binary, files, [c for c, _ in cases], memory=256)
    for (command, expected), (code, log) in zip(cases, results):
        assert code == expected, (command, code, log[:250])
        if expected == 2:
            assert b'Invalid object' in log, log
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    data = disk.read('/guest.a')
    assert data == (work/'host.a').read_bytes()
    assert len(data) > 4*1024*1024 and data.startswith(b'!<arch>\n/')
    size = int(data[56:66])
    offset = 68+size+(size&1)
    count, = struct.unpack_from('>I', data, 68)
    assert count == 6 and struct.unpack_from('>6I', data, 72) == (offset,)*6
    names = set(data[96:68+size].rstrip(b'\0').split(b'\0'))
    assert names == {b'absolute', b'common', b'a', b'b', b'c', b'late'}, names
    assert data[offset:offset+6] == b'ext.o/'
    assert data[offset+60:] == (work/'ext.o').read_bytes()
    print('PASS host and guest archives match, extended indices, COMMON, ABS, rollback and executable')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-maker.', dir='/tmp') as work:
        check(Path(work), parser.parse_args().bin_dir.resolve())
