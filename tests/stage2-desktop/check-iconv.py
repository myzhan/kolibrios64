#!/usr/bin/env python3
"""Exercise the dynamically loaded ICONV.K64 library and native file filter."""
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
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/ICONV.BIN', '/LIB/ICONV.K64', '/PROGRAMS/TERM.BIN')}
    # Split a four-byte scalar over the 4096-byte source boundary. The
    # target buffer fills midway through the first source buffer as well.
    source = ('a'*4095 + '🔍 Ёж' + '\0угол ╚').encode()
    legacy = bytes(range(256))*17
    bad = b'a'*5000 + b'\xf0\x9f'
    for name, data in (('A', source), ('B', legacy), ('C', bad), ('Z', b'keep')):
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
            for ch in 'iconv ' + args:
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

        convert('-t utf16le /a /d', 'd')
        convert('-f utf16le /d /e', 'e')
        convert('-f cp866 /b /f', 'f')
        convert('-t cp866 /f /g', 'g')
        convert('-c -t cp866 /a /h', 'h')
        for args, message in (('-t cp866 /a /z', 'Unrepresentable character'), ('/c /z', 'Truncated input')):
            run(args)
            line(message)
            line('[Program exited] Status 1')
            ui.key('esc')
    fs = Fat32(disk.read_bytes(), long_names=True)
    assert fs.read('/D') == source.decode().encode('utf-16le')
    assert fs.read('/E') == source
    assert fs.read('/F') == legacy.decode('cp866').encode()
    assert fs.read('/G') == legacy
    assert fs.read('/H') == source.decode().encode('cp866', errors='ignore')
    assert fs.read('/Z') == b'keep'
    print('PASS ICONV.K64 dynamic exports, CP866, UTF-8/16, split input, full output and rollback')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-iconv-test-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
