#!/usr/bin/env python3
"""Check all 1024 tiles of the original Circle silhouette in QEMU."""
import argparse
from hashlib import sha256
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))
ROOT = HW['REPO']
MASK_HASH = '4472cadf279166c1fec30186fc8d524313eec93ae74e3f989e21db31d3203506'
YELLOW = bytes.fromhex('cccc00')
BLUE = bytes.fromhex('5599cc')
SAMPLES = tuple(1024*y+x for y in range(102, 228, 4) for x in range(102, 228, 4))


def pixel(frame, x, y):
    start = (y * 1024 + x) * 3
    return frame[start:start+3]


def tiles(frame):
    return [frame[i*3:i*3+3] for i in SAMPLES]


def check(art, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    disk = art / 'desktop.img'
    path = '/KOLIBRIOS/DEVELOP/EXAMPLES/CIRCLE'
    files = {name: manifest[name] for name in ('/PROGRAMS/RUN.BIN', path)}
    disk.write_bytes(builder['build_image'](manifest=files)[0])
    serial = art / 'serial.log'
    with HW['machine'](art, bin_dir, disk, serial=f'file:{serial}'):
        ui = DESKTOP['Desktop'](art)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        # The boot marker can precede the first desktop scanout. Compare
        # transparency and restoration to the wallpaper, never a boot frame.
        base = (ROOT / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
        desktop = [base[i*4:i*4+3][::-1] for i in SAMPLES]
        ui.wait('desktop behind Circle', lambda f: tiles(f) == desktop)
        launch = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
        launch(ui, path.lower())

        def shaped(frame):
            current = tiles(frame)
            mask = bytes(color in (YELLOW, BLUE) for color in current)
            if sha256(mask).hexdigest() != MASK_HASH:
                return False
            # The source mask is scaled by 4. Verify the other fifteen
            # pixels in every cell, including the clipped close button.
            for y in range(128):
                for x in range(128):
                    if mask[(y // 4) * 32 + x // 4]:
                        color = BLUE if 78 <= x < 91 and 20 <= y < 33 else YELLOW
                    else:
                        start = 4 * ((y + 100) * 1024 + x + 100)
                        color = base[start:start+3][::-1]
                    if pixel(frame, x + 100, y + 100) != color:
                        return False
            return True

        ui.wait('Circle mask matches the original', shaped)
        ui.key('spc')
        ui.wait('ordinary key leaves Circle open', shaped)
        ui.click(177, 124)  # One pixel to the left of the button.
        ui.move(260, 130)
        ui.wait('yellow region leaves Circle open', shaped)
        ui.click(182, 124)
        ui.move(260, 130)
        ui.wait('blue button closes Circle', lambda frame: tiles(frame) == desktop)
    print('PASS', path, '16384 scaled pixels, transparent tiles, ignored keys and close button')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-circle.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve())
