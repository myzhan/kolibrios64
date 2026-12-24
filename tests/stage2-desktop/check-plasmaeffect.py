#!/usr/bin/env python3
"""Compare two moving fullscreen PlasmaEffect frames with the JWasm formula."""
import argparse
import math
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

setup = runpy.run_path(str(Path(__file__).with_name('check-setup.py')))
root = setup['ROOT']
sine = [min(255, round(128 + 128 * math.sin(math.tau * i / 255))) for i in range(256)]
points = [(x, y) for x in (0, 56, 229, 255, 831, 1023) for y in (0, 87, 212, 511, 767)]


def color(x, y, frame):
    a = sine[(y + 50 - frame) % 256]
    b = sine[(90 + 2 * frame) % 256]
    i = (sine[(x+a) % 256] + sine[(y+b) % 256]) % 256
    if i < 128:
        v = min(i, 127-i)
        return v, 2*v, 4*v
    v = i-128 if i <= 189 else 255-i
    return min(255, 4*v), v, 2*v


def check(work, bin_dir):
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, root/'user/desktop-manifest.json')
    names = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/PLASMAEFFECT.BIN')
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest={n:files[n] for n in names}, include_roms=False)[0])
    expected = {tuple(color(x,y,i) for x,y in points) for i in range(256)}

    def sample(frame):
        return setup['DESKTOP']['pixels'](frame, points)

    with setup['machine'](work/'guest', bin_dir, disk) as ui:
        desktop = ui.wait('desktop', sample)
        setup['AC97SND']['run_command'](ui, 'plasmaeffect')
        first = ui.wait('first plasma frame', lambda f: sample(f) if sample(f) in expected else None)
        expected.remove(first)
        ui.wait('animation', lambda f: sample(f) in expected)
        ui.key('a')
        ui.wait('desktop restored', lambda f: sample(f) == desktop)
    print('PASS PlasmaEffect fullscreen palette, animation, tiled edges and key exit')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=root/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-plasmaeffect.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
