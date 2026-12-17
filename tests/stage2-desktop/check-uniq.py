#!/usr/bin/env python3
"""Exercise Libs v2 ARRAY and LIBRARY through a native UNIQ invocation."""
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
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/UNIQ.BIN', '/LIB/LIBRARY.K64', '/LIB/ARRAY.K64', '/PROGRAMS/TERM.BIN')}
    source = b'Alpha\r\nbeta\nAlpha\rbeta\r\nALPHA\n\nSolo\n\n'
    # Many common prefixes exercise collisions, rehashing and long probe chains.
    rows = [f'line-{i:04}'.encode() for i in range(900)] + [b'a\0b', b'a\0c', b'a\0', b'']
    (work / 'a').write_bytes(source)
    (work / 'b').write_bytes(b'\r\n'.join(rows + rows[::-1]) + b'\n')
    (work / 'protected').write_bytes(b'keep')
    manifest.update({'/A': work / 'a', '/B': work / 'b', '/Z': work / 'protected'})
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    with HW['machine'](work, bin_dir, serial=f'file:{serial}', memory=256,
                       devices=('virtio-blk-pci,drive=desktop',), drives=(drive,)):
        ui = Desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())

        def run(args):
            ui.click(32, 754)
            ui.click(100, 699)
            for ch in 'uniq ' + args:
                ui.key({' ': 'spc', '/': 'slash', '-': 'minus'}.get(ch, ch))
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

        command('-c -d -i /a', '3 Alpha', '2 beta')
        command('/a /o', 'Saved /o')
        command('-i -u /a /p', 'Saved /p')
        command('-c /b /q', 'Saved /q')
        command('/a /z', 'Cannot process file', status=1)
    fs = Fat32(disk.read_bytes(), long_names=True)
    assert fs.read('/O') == b'Alpha\nbeta\nALPHA\n\nSolo\n'
    assert fs.read('/P') == b'Solo\n'
    assert fs.read('/Q') == b''.join(b'2 ' + row + b'\n' for row in rows)
    assert fs.read('/Z') == b'keep'
    print('PASS LIBRARY.K64 -> ARRAY.K64, UNIQ ordering, counts, filters, growth and binary keys')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-uniq-test-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
