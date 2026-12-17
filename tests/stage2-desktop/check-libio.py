#!/usr/bin/env python3
"""Exercise LibIO 0.4 in a native process, including on-disk byte preservation."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
Fat32 = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk, serial = work / 'desktop.img', work / 'serial.log'
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/FILEIO.BIN', '/LIB/LIBIO.K64', '/PROGRAMS/TERM.BIN')}
    for name, content in (('1', b'abcdefghij'), ('2', b'data'), ('3', b'locked')):
        (work / name).write_bytes(content)
        manifest['/' + name] = work / name
    disk.write_bytes(builder['build_image'](manifest=manifest, writable_paths=('/1',))[0])
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    with HW['machine'](work, bin_dir, serial=f'file:{serial}', memory=256,
                       devices=('virtio-blk-pci,drive=desktop',), drives=(drive,)):
        ui = Desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())

        def run(args):
            ui.click(32, 754)
            ui.click(100, 699)
            for ch in 'fileio ' + args:
                ui.key({' ': 'spc', '/': 'slash', '[': 'bracket_left', ']': 'bracket_right', '*': 'shift-8'}.get(ch, ch))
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
            run(args)
            for expected in lines:
                line(expected)
            line(f'[Program exited] Status {status}')
            ui.key('esc')

        command('list / [12]*', '1  10', '2  4')
        command('size /1', '10 bytes')
        command('put /1 2 xyz', 'Position 5')
        command('read /1 1 5', 'bxyzf')
        command('append /1 hi', 'Position 12 EOF')
        command('tail /1 4', 'ijhi')
        command('cut /1 6', 'Position 6 EOF')
        command('put /z 3 ok', 'Position 5 EOF')
        command('put /3 0 no', 'File operation failed', status=1)
    fs = Fat32(disk.read_bytes(), long_names=True)
    assert fs.read('/1') == b'abxyzf'
    assert fs.read('/2') == b'data'
    assert fs.read('/3') == b'locked'
    assert fs.read('/Z') == b'\0\0\0ok'
    print('PASS LIBIO.K64 wildcard search, positions, patching, EOF, resize, create and read-only')

if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-libio-test-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
