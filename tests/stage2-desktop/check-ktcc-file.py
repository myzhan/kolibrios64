#!/usr/bin/env python3
"""Exercise native KTCC function 70 with upstream C clients and FAT32."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
UPSTREAM = suite['ROOT'].parent/'kolibrios/programs/develop/ktcc/libc.obj/source'


def check(work, bin_dir, require_upstream):
    files = {'/file.c': HERE/'ktcc-file.c'}
    commands = ['-DCHILD /file.c -o /child.bin']
    sources = ['stdio/rename.c', 'stdio/remove.c', 'sys/dir.c']
    original = all((UPSTREAM/source).is_file() for source in sources)
    if require_upstream and not original:
        raise FileNotFoundError(UPSTREAM)
    if original:
        # Keep the originals intact. Rename their public symbols to avoid
        # collisions with the program's native libc, including dirent calls.
        for source in sources:
            files['/'+Path(source).name] = UPSTREAM/source
        flags = ' '.join('-D'+s+'=original_'+s for s in ('getcwd','setcwd','rmdir','mkdir'))
        commands.extend(['-Drename=original_rename -c /rename.c -o /rn.o',
                         '-Dremove=original_remove -c /remove.c -o /rm.o',
                         flags+' -c /dir.c -o /dir.o',
                         '-DORIGINAL /file.c /rn.o /rm.o /dir.o -o /file.bin'])
    else:
        commands.append('/file.c -o /file.bin')
    commands.append('!/file.bin')
    results = suite['run_batch'](work, bin_dir, files, commands)
    for command, (status, out) in zip(commands, results, strict=True):
        assert status == 0, (command, status, out[:1000])
    assert b'KTCC 30/70 OK' in results[-1][1]
    volume = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    assert volume.read('/output.dat') == b'arg64'
    print('PASS positioned I/O, BDFE, 64-bit offset, cwd, spawn, rename, attributes and delete')
    if original:
        print('PASS original KTCC libc.obj rename.c, remove.c, sys/dir.c')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=suite['ROOT']/'build/fasm2')
    parser.add_argument('--require-upstream', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-file.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.require_upstream)
