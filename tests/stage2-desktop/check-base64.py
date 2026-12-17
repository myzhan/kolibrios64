#!/usr/bin/env python3
"""Exercise the dynamically loaded BASE64.K64 library and native file filter."""
import argparse
import base64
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
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/BASE64.BIN', '/LIB/BASE64.K64', '/PROGRAMS/TERM.BIN')}
    source = bytes(range(256))*25
    encoded = base64.b64encode(source)
    wrapped = b''.join(encoded[i:i+77]+b'\n' for i in range(0,len(encoded),77))
    # 3072-byte read ends in a valid padded quartet. Reject any later data
    # and abandon the entire staged output, including earlier good blocks.
    bad = b'QUJD'*767 + b'YQ==\r\nQUJD'
    for name, data in (('A', source), ('B', bad), ('C', b'ab'), ('Z', b'keep')):
        path = work / name
        path.write_bytes(data)
        manifest['/' + name] = path
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    with HW['machine'](work, bin_dir, serial=f'file:{serial}', memory=256,
                       devices=('virtio-blk-pci,drive=desktop',), drives=(drive,)):
        ui = Desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())

        def run(args):
            ui.click(32, 754)
            ui.click(100, 699)
            for ch in 'base64 ' + args:
                ui.key({' ': 'spc', '/': 'slash', '.': 'dot', '-': 'minus', 'O': 'shift-o'}.get(ch, ch))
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

        def convert(args, output):
            run(args)
            line('Saved /' + output)
            line('[Program exited] Status 0')
            ui.key('esc')

        convert('-w 77 /a /d', 'd')
        convert('-d /d /e', 'e')
        convert('/a /f', 'f')
        run('/c')
        line('YWI=')
        ui.key('esc')
        run('-d /b /z')
        line('Invalid Base64')
        line('[Program exited] Status 1')
        ui.key('esc')
    fs = Fat32(disk.read_bytes(), long_names=True)
    assert fs.read('/D') == wrapped
    assert fs.read('/E') == source
    assert fs.read('/F') == encoded
    assert fs.read('/Z') == b'keep'
    print('PASS BASE64.K64 binary round trip, wrapping, console, padding and rollback')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-base64-test-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
