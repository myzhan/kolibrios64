#!/usr/bin/env python3
"""Exercise KTCC's scanf family against a binary FAT32 file and live terminal."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
TCC = '/KOLIBRIOS/DEVELOP/TCC/'


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = {'/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN', TCC + 'LIB/LIBC.A'}
    paths.update(TCC + 'INCLUDE/' + name for name in ('STDARG.H', 'STDDEF.H', 'STDIO.H', 'STRING.H'))
    manifest = {p: files[p] for p in paths}
    manifest['/S.C'] = HERE / 'ktcc-stream-scan.c'
    data = (b' \t-12,034 0xFf\nabcde ]A77\r\n'
            b' -1.25e+2|.5 7E-1!90\x00\xffxy\n code=1234%\r\n'
            b'0.' + b'0' * 75 + b'625e75;3e+x::2147483648')
    (work / 'scan.dat').write_bytes(data)
    manifest['/SCAN.DAT'] = work / 'scan.dat'
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)
        run('tcc -Werror -MD -o /s.bin /s.c -lc')
        line('TCC: /s.bin')
        line('[Program exited] Status 0')
        ui.key('esc')
        volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
        assert (TCC + 'LIB/LIBC.A').encode() in volume.read('/S.D').upper().split()
        run('term --exec /s.bin')
        line('scan exact width')
        print('PASS guest file and string scans, lookahead, positions, float fields, EOF and errors')
        # Deliver exactly two bytes. A read past the width would block here.
        ui.key('7')
        ui.key('2')
        line('scan across lines')
        for key in ('a', 'b', 'ret', 'minus', '1', 'dot', '5', 'x'):
            ui.key(key)
        line('stream scan OK')
        line('[Program exited] Status 0')
        ui.key('esc')
        print('PASS guest scanf and vscanf read live keys across lines and preserve the delimiter')


def check_wide(work, bin_dir):
    suite = runpy.run_path(str(HERE / 'check-ktcc-upstream.py'))
    files = {'/WIDE.C': HERE / 'ktcc-wide-scan.c', TCC + 'LIB/LIBC.A': ROOT / 'build/user-ktcc/libc.a'}
    commands = ['-Werror /wide.c -o /w.bin', '!/w.bin', '-Werror /wide.c -lc -o /w.bin', '!/w.bin']
    for cmd, (status, log) in zip(commands, suite['run_batch'](work, bin_dir, files, commands)):
        assert status == 0, (cmd, status, log)
        if cmd.startswith('!'):
            assert log == b'wide scan OK\r\n', log
    print('PASS guest UTF-8 wide fields, ranges, delimiter pushback and EILSEQ with embedded and archive libc')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-stream-scan.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-wide-scan.', dir='/tmp') as tmp:
        check_wide(Path(tmp), args.bin_dir.resolve())
