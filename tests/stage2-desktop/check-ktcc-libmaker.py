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
    manifest = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    tools = {name: manifest[name] for name in ('/SYS/DEVELOP/TINY_LIBMAKER',
             '/PROGRAMS/LIBMAKER.BIN', suite['SDK']+'TINY_LIBMAKER.BIN')}
    assert len({Path(path).read_bytes() for path in tools.values()}) == 1
    runtime = suite['SDK']+'LIB/LIBC.A'
    files = {'/maker.c': maker, runtime: manifest[runtime], **tools}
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
    # The first two member names collide if truncated. The third uses
    # the full inline field. Keep the long-name table odd-sized.
    long_names = ['same_name_prefix1.o', 'same_name_prefix22.o', 'inline_123456.o']
    assert len(long_names[2]) == 15
    for i, name in enumerate(long_names):
        subprocess.run([os.environ.get('CLANG', 'clang'), '-target', 'x86_64-unknown-linux-gnu',
                        '-ffreestanding', '-x', 'c', '-c', '-', '-o', work/name],
                       input=f'int fn{i}(void){{return {i+13};}}'.encode(), check=True)
        files['/'+name] = work/name
    (work/'call.c').write_text('int fn0(void),fn1(void),fn2(void);'
                               'int main(void){return fn0()+fn1()+fn2();}')
    files['/call.c'] = work/'call.c'
    subprocess.run([work/'maker', 'rcs', 'names.a', *long_names], cwd=work, check=True)
    cases = [('-Werror maker.c -o /mk.bin', 0), ('!/mk.bin rcs /guest.a ext.o', 0)]
    cases.extend(('!/mk.bin rcs /guest.a '+name, 2) for name in bad)
    cases.extend([('main.c /guest.a -o /run.bin', 0), ('!/run.bin', 42)])
    cases.extend([('!/mk.bin rcs /long.a '+' '.join(long_names), 0),
                  ('call.c /long.a -o /call.bin', 0), ('!/call.bin', 42)])
    installed = '!/sys/develop/tiny_libmaker'
    files['/alias.a'] = work/long_names[0]
    cases.extend([
        (installed, 1),
        (installed+' rcs /installed.a ext.o', 0),
        (installed+' rcs /installed.a /missing.o', 2),
        (installed+' rcs /installed.a '+next(iter(bad)), 2),
        ('!/programs/libmaker.bin /alias.a /./ALIAS.A', 2),
        (installed+' /alias.a 0:/ALIAS.A', 2),
        ('!'+suite['SDK'].lower()+'tiny_libmaker.bin '+' '.join(long_names), 0),
        ('call.c /ar_test.a -o /pre.bin', 0), ('!/pre.bin', 42),
        ('main.c /installed.a -o /wide.bin', 0), ('!/wide.bin', 42),
    ])
    results = suite['run_batch'](work, binary, files, [c for c, _ in cases], memory=256)
    for (command, expected), (code, log) in zip(cases, results, strict=True):
        assert code == expected, (command, code, log[:250])
        if expected == 2:
            msg = b'would replace input' if '/alias.a' in command else b'Invalid object'
            assert msg in log, log
        if expected == 1:
            assert b'usage: tiny_libmaker' in log, log
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    assert disk.read('/alias.a') == (work/long_names[0]).read_bytes()
    assert disk.read('/installed.a') == disk.read('/guest.a')
    assert disk.read('/ar_test.a') == disk.read('/long.a')
    print('PASS installed, host and guest Tiny Libmaker, alias protection,',len(cases),'commands')
    archive = disk.read('/long.a')
    assert archive == (work/'names.a').read_bytes()
    inspect = runpy.run_path(str(HERE/'check-ar.py'))['inspect']
    members, index = inspect(archive)
    assert members == [(name, (work/name).read_bytes()) for name in long_names]
    assert index == [(f'fn{i}', name) for i, name in enumerate(long_names)]
    print('PASS GNU member names, alignment, symbol offsets and selective linking')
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
