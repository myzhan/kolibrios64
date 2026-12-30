#!/usr/bin/env python3
"""Use original SQLite Kolibri VFS callbacks to query native KTCC descriptors."""
import argparse
import os
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']
REFERENCE = Path(os.environ.get('K64_SQLITE_REFERENCE',
                                 suite['REFERENCE'].parents[2]/'contrib/sdk/sources/sqlite3'))


def vfs_callbacks(source):
    text = source.read_text()
    result = ['#define SQLITE_DEMOVFS_BUFFERSZ 8192']
    for fragment in ('typedef struct KosFile', 'static int kosDirectWrite(',
                     'static int kosFlushBuffer(', 'static int kosWrite(', 'static int kosRead(',
                     'static int kosFileSize(', 'static int kosAccess('):
        start = text.index(fragment)
        result.append(text[start:text.index('\n}', start)+2]+(';' if fragment.startswith('typedef') else ''))
    return '\n'.join(result)+'\n'


def check(work, bin_dir, require_upstream):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p: files[p] for p in (SDK+'LIB/LIBC.A', SDK+'LIB/LIBNETWORK.A')}
    extra.update({'/CRT.O': files[SDK+'LIB/CRT0.O'], '/F.C': HERE/'ktcc-fdstat.c'})
    original = all((REFERENCE/p).is_file() for p in ('kolibri_vfs.c', 'sqlite3.h'))
    flags = ''
    if original or require_upstream:
        (work/'vfs.h').write_text(vfs_callbacks(REFERENCE/'kolibri_vfs.c'))
        extra.update({'/SQLITE3.H': REFERENCE/'sqlite3.h', '/VFS.H': work/'vfs.h'})
        flags = '-DUSE_VFS '
    # Distinct objects let the host inspect the bytes left by both clients.
    commands = []
    for name, link in (('implicit', '/f.o'), ('archive', '-nostdlib /crt.o /f.o -lnetwork -lc')):
        (work/(name+'.c')).write_text(f'#define JOURNAL "/{name}.jrn"\n#include "f.c"\n')
        extra['/'+name.upper()+'.C'] = work/(name+'.c')
        commands.extend([f'-Werror {flags}-c /{name}.c -o /f.o', f'{link} -o /f.bin', '!/f.bin'])
    results = suite['run_batch'](work, bin_dir, extra, commands)
    for cmd, (status, output) in zip(commands, results, strict=True):
        if status or (cmd.startswith('!') and b'PASS KTCC fstat access isatty' not in output):
            raise AssertionError((cmd, status, output[:750]))
        if original and cmd.startswith('!'):
            assert b'PASS SQLite Kolibri VFS' in output
    if original:
        disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
        data = bytearray((i*17) & 255 for i in range(8192+11))
        data[7:10] = b'K64'
        for name in ('IMPLICIT', 'ARCHIVE'):
            assert disk.read('/'+name+'.JRN') == data
        print('PASS original SQLite Kolibri VFS journal flush, size, access, short read and FAT bytes')
    print('PASS KTCC fstat, access, isatty, redirected console, pipes and sockets in both link modes')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--require-upstream', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='ktcc-fd-', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.require_upstream)
