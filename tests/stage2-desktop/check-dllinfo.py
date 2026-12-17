#!/usr/bin/env python3
"""Exercise the dynamically loaded DLL.K64 symbol resolution, initialization and rollback."""
import argparse
from pathlib import Path
import runpy
import struct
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
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/DLLINFO.BIN',
             '/LIB/DLL.K64', '/LIB/CHARSET.K64', '/LIB/UTILS.K64', '/LIB/LIBGFX.K64')
    manifest = {p: files[p] for p in paths}
    # A valid K64LIB02 whose first export is a failing initializer. An
    # ordinary missing library alone would not exercise this branch.
    reject = work / 'reject.k64'
    header = struct.pack('<8s8I', b'K64LIB02', 4096, 1, 4096, 4096, 0, 64, 64, 40)
    body = (header + b'lib_init\0').ljust(64, b'\0') + bytes.fromhex('b8 01 00 00 00 c3')
    reject.write_bytes(body.ljust(4096, b'\0'))
    manifest['/LIB/REJECT.K64'] = reject
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    with HW['machine'](work, bin_dir, serial=f'file:{serial}', memory=256,
                       devices=('virtio-blk-pci,drive=desktop',), drives=(drive,)):
        ui = Desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())

        def run(args):
            ui.click(32, 754)
            ui.click(100, 699)
            for ch in ('dllinfo ' + args).strip():
                ui.key({' ': 'spc', '/': 'slash', '.': 'dot', '-': 'minus', '_': 'shift-minus'}.get(ch, ch))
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

        def command(args, *expected, status=0):
            run(args)
            for message in expected:
                line(message)
            line(f'[Program exited] Status {status}')
            ui.key('esc')

        command('charset', '#000 version', '#001 dos2win', '#002 win2dos', '#003 koi2dos')
        command('/lib/utils.k64', '#000 ftoa', '#001 atof', '#002 random')
        command('charset version dos2win -l utils random',
                'Linked version', 'Linked dos2win', 'Linked random')
        command('libgfx lib_init', 'Linked lib_init')
        command('utils random -l charset version bad', 'Missing export (0x101)', status=1)
        command('reject', 'Cannot load module (0x100)', status=1)
        command('utils random -l missing', 'Cannot load module (0x100)', status=1)
    print('PASS DLL.K64, bare/absolute names, native linking, initialization and error rollback')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-dll-test-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
