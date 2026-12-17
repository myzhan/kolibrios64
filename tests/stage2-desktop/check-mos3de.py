#!/usr/bin/env python3
"""Exercise MOS3DE and 3DTCUB10 in a shared desktop session."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
run_command = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']


def check(art, bin_dir):
    data = (ROOT / 'user/mos3de/native.inc').read_text().split('\ntexture:\n')[1]
    palette = {int(v).to_bytes(3, 'big') for line in data.splitlines()
               if line.startswith('dd ') for v in line[3:].split(',')}
    palette.discard(bytes(3))

    def sample(frame):
        # Stay inside the client, away from decorations and the pointer path.
        return tuple(frame[i:i+3] for y in range(168, 348, 4)
                     for x in range(232, 472, 4) for i in [3*(1024*y+x)]
                     if frame[i:i+3] in palette)

    serial = art / 'serial.log'
    with HW['machine'](art, bin_dir, ROOT / 'build/fs-v1/disk-desktop.img',
                       cpus=2, memory=256, serial=f'file:{serial}'):
        ui = Desktop(art)
        ui.wait('desktop', lambda _: serial.exists() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        baseline = ui.wait('desktop texture baseline', lambda frame: (len(sample(frame)),))[0]
        run_command(ui, '/kolibrios/3d/mos3de')
        ui.wait('textured cube', lambda f: len(sample(f)) > 100)
        ui.move(290, 340)
        def enlarged(frame):
            pixels = sample(frame)
            return pixels if len(pixels) > 2200 else None
        first = ui.wait('zoom in', enlarged)
        ui.wait('rotation', lambda f: (p := enlarged(f)) and p != first)
        # Crossing the left edge at low Y must keep the enlarged scale.
        ui.move(158, 156)
        outside = ui.wait('hold zoom outside', enlarged)
        ui.wait('rotate outside', lambda f: (p := enlarged(f)) and p != outside)
        ui.move(290, 156)
        ui.wait('zoom out', lambda f: 40 < len(sample(f)) < 1500)
        ui.key('esc')
        ui.wait('exit', lambda f: len(sample(f)) <= baseline + 4)

        # Locate the original 6x9 glyphs independently of the window border.
        font = (ROOT / 'user/charsets/fonts/cp866-6x9.raw').read_bytes()
        title = b'3D TEXTURED CUBE'
        rows = [b''.join((b'\xff' if font[c*9+y] & (1 << x) else b'\0') * 3
                         for c in title for x in range(6)) for y in range(9)]
        row = max(rows, key=lambda line: line.count(255))
        def cube(frame):
            if row not in frame[:1024*100*3]:
                return None
            return b''.join(frame[3*(y*1024+300):3*(y*1024+500)]
                            for y in range(220, 420, 8))

        run_command(ui, '/kolibrios/3d/3dtcub10')
        initial = ui.wait('3DTCUB10 original title', cube)
        ui.wait('3DTCUB10 animation', lambda f: (p := cube(f)) and p != initial)
        ui.key('spc')
        ui.wait('3DTCUB10 key exit', lambda f: cube(f) is None)
    print('PASS MOS3DE rotation, zoom and Escape, 3DTCUB10 title, animation and key exit')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-mos3de.') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
