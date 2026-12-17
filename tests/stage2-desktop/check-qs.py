#!/usr/bin/env python3
"""Exercise the dynamically loaded QS.K64 library and original 20,000-element example."""
import argparse
import math
import random
import struct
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
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/QS.BIN', '/LIB/QS.K64', '/PROGRAMS/TERM.BIN')}
    rng = random.Random(17)
    values = [rng.randrange(2**32) for _ in range(20001)]
    doubles = [math.nan, -2.5, -3e20, math.inf, -math.inf, 1.5, 0.0, 1.5]
    cases = {'A': struct.pack('<20001I', *values), 'B': struct.pack('<8d', *doubles),
             'C': b'\x00\x80\xff\x01\x7f', 'Z': b'keep'}
    for name, data in cases.items():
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
            for ch in 'qs ' + args:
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

        run('')
        line('Sorted 20000 integers')
        line('[Program exited] Status 0')
        ui.key('esc')
        convert('ui /a /d', 'd')
        convert('d /b /e', 'e')
        convert('c /c /f', 'f')
        run('s /c /z')
        line('Incomplete element')
        line('[Program exited] Status 1')
        ui.key('esc')
    fs = Fat32(disk.read_bytes(), long_names=True)
    assert fs.read('/D') == struct.pack('<20001I', *sorted(values))
    result = struct.unpack('<8d', fs.read('/E'))
    assert math.isnan(result[-1]) and list(result[:-1]) == sorted(doubles[1:]), result
    assert fs.read('/F') == b'\x80\xff\x00\x01\x7f'
    assert fs.read('/Z') == b'keep'
    print('PASS QS.K64 demo, multi-block unsigned data, signed byte, double, NaN and partial input')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-qs-test-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
