#!/usr/bin/env python3
"""Exercise Libs v2 FS and LIBRARY through a native DU invocation."""
import argparse
import os
import subprocess
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk, serial = work / 'desktop.img', work / 'serial.log'
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/DU.BIN', '/LIB/LIBRARY.K64', '/LIB/ARRAY.K64', '/LIB/FS.K64', '/PROGRAMS/TERM.BIN')}
    # Nested siblings exercise resuming the parent after a directory and
    # >8 entries force a second page of the native long-name walker.
    for i, path in enumerate(['/D/A','/D/SUB/B','/D/SUB/Z/C','/D/W/LONG FILE NAME.TXT'] +
                             [f'/M/A{i}' for i in range(12)]):
        src = work / str(i)
        src.write_bytes(b'x' * i)
        manifest[path] = src
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work / 'fscb.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'fs-callback-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    manifest['/PROGRAMS/FSCB.BIN'] = probe
    manifest['/P/SUB/LONG NAME.TXT'] = work / '3'
    disk.write_bytes(builder['build_image'](manifest=manifest, writable_paths=('/P/SUB/LONG NAME.TXT',))[0])
    second = work / 'other.img'
    second.write_bytes(builder['build_image'](manifest={'/SUB/FILE': work / '3'}, include_roms=False)[0])
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    with HW['machine'](work, bin_dir, serial=f'file:{serial}', memory=256,
                       devices=('virtio-blk-pci,drive=desktop', 'virtio-blk-pci,drive=other'),
                       drives=(drive, f'if=none,id=other,format=raw,file={second}')):
        ui = Desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())

        def run(args):
            ui.click(32, 754)
            ui.click(100, 699)
            for ch in args:
                ui.key({' ': 'spc', '/': 'slash', '-': 'minus', ':': 'shift-semicolon'}.get(ch, ch))
            ui.key('ret')

        def line(text):
            glyphs = HW['runtime']['glyph_line'](text, bytes.fromhex('e9edf2'), bytes.fromhex('10171f'))
            width = len(text)*24

            def visible(frame):
                for x, y in ((204, 234), (332, 354), (332, 350)):
                    for i in range(17):
                        at = ((y+16*i)*1024+x)*3
                        if all(frame[at+3072*r:at+3072*r+width] == glyphs[r*width:(r+1)*width]
                               for r in range(16)):
                            return True
                return False
            ui.wait(text, visible)

        def command(args, *lines, status=0):
            run('du ' + args)
            for expected in lines:
                line(expected)
            line(f'[Program exited] Status {status}')
            ui.key('esc')

        command('/d', '6 bytes  4 files  3 dirs  /d')
        command('-a /d', '2 bytes  1 files  0 dirs  /d/SUB/Z',
                '3 bytes  2 files  1 dirs  /d/SUB',
                '3 bytes  1 files  0 dirs  /d/W/LONG FILE NAME.TXT',
                '6 bytes  4 files  3 dirs  /d')
        command('/d/a', '0 bytes  1 files  0 dirs  /d/a')
        command('/m', '114 bytes  12 files  0 dirs  /m')
        command('-a 1:/', '3 bytes  1 files  0 dirs  1:/SUB/FILE',
                '3 bytes  1 files  1 dirs  1:/')
        command('/missing', 'Cannot measure path', status=1)
        run('fscb')
        line('FS callbacks OK')
        line('[Program exited] Status 0')
    print('PASS FS callbacks, FS.K64 -> DU, nested totals, long names, batched reads, zero and missing files')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-du-test-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
