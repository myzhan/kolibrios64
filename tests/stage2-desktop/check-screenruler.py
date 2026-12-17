#!/usr/bin/env python3
"""Check ScreenRuler pixel sampling and measurements in QEMU."""
import argparse
from pathlib import Path
import runpy
import shutil
import subprocess
import tempfile
from types import SimpleNamespace


here = Path(__file__).resolve().parent
desktop = runpy.run_path(str(here / 'demo-session.py'))
runtime = desktop['runtime']
launcher = runtime['runner']
root = desktop['ROOT']
left, top = 100, 124


def crop(rgb, x, y, w, h):
    return b''.join(rgb[i:i+w*3] for row in range(y, y+h) for i in [(row*1024+x)*3])


def text_matches(label, y):
    expected = runtime['glyph_line'](label, bytes.fromhex('e9edf2'), bytes.fromhex('182532'))
    return lambda rgb: crop(rgb, left+8, top+y, 8*len(label), 16) == expected


def samples_match(origin, samples):
    def matches(rgb):
        for x, y in samples:
            source_x, source_y = origin[0]+x, origin[1]+y
            color = bytes(3)
            if (x, y) not in ((23, 14), (25, 14), (23, 16), (25, 16)):
                if 0 <= source_x < 1024 and 0 <= source_y < 768:
                    color = crop(rgb, source_x, source_y, 1, 1)
            if crop(rgb, left+4*x, top+4*y, 4, 4) != color*16:
                return False
        return True

    return matches


def check(art, bin_dir, source):
    disk = art / 'disk.img'
    shutil.copyfile(source, disk)
    esp = launcher['make_esp'](str(art), str(bin_dir))
    opts = SimpleNamespace(qemu='qemu-system-x86_64', mem=128, cpu='qemu64,+popcnt',
                           disk=str(disk), desktop=True, display='none')
    argv = launcher['qemu_argv'](opts, str(art), esp)
    with (art / 'qemu.log').open('w') as log:
        vm = subprocess.Popen(argv, cwd=art, stdout=log, stderr=subprocess.STDOUT)
        try:
            ui = desktop['Desktop'](art)
            ui.wait('desktop', lambda _: 'K64-FOUNDATION-OK' in (art / 'serial.log').read_text())
            ui.click(32, 754)
            ui.click(100, 699)
            for key in 'screenruler':
                ui.key(key)
            ui.key('ret')
            ui.wait('ScreenRuler initial point', text_matches('Pixel 1 (0, 0)', 124))

            ui.move(550, 320)
            ui.wait('pointer at first point', text_matches('Pixel 2 (550, 320)', 144))
            ui.key('spc')
            ui.wait('anchor set', text_matches('Pixel 1 (550, 320)', 124))
            center = ui.wait('pixel before pointer arrives', lambda rgb: crop(rgb, 580, 360, 1, 1))
            ui.move(580, 360)
            ui.wait('distance x', text_matches('Distance x (30)', 164))
            ui.wait('distance y', text_matches('Distance y (40)', 184))
            ui.wait('diagonal', text_matches('Diagonal (50)', 204))
            ui.wait('fourfold pixels and target marks',
                    samples_match((556, 345), ((6, 4), (19, 6), (47, 27), (23, 14), (25, 16))))
            ui.wait('sample excludes cursor overlay',
                    lambda rgb: crop(rgb, left+24*4, top+15*4, 4, 4) == center*16)
            ui.move(4, 8)
            ui.wait('pointer at upper-left edge', text_matches('Pixel 2 (4, 8)', 144))
            ui.wait('centered edge padding',
                    samples_match((-20, -7), ((0, 0), (19, 18), (22, 6), (32, 17))))
            ui.key('esc')
            ui.wait('ruler closed', lambda rgb: not text_matches('Pixel 1 (550, 320)', 124)(rgb))
        finally:
            if vm.poll() is None:
                vm.terminate()
                vm.wait(timeout=10)
    print('PASS ScreenRuler live 4x samples, clipped edges, Space anchor and Euclidean distance')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    parser.add_argument('--disk', type=Path, default=root / 'build/fs-v1/disk-desktop.img')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-screenruler-test-', dir='/tmp') as directory:
        check(Path(directory), args.bin_dir.resolve(), args.disk.resolve())
