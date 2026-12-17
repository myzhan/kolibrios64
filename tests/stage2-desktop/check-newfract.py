#!/usr/bin/env python3
"""Verify Newton fractal colors, conjugate symmetry and screensaver input."""
import argparse
from pathlib import Path
import runpy

image = runpy.run_path(str(Path(__file__).with_name('check-virtdisk.py')))
desktop = image['desktop']
runtime = desktop['runtime']
PALETTE = tuple(bytes.fromhex(color) for color in (
    'c5037d', '6d398b', '454e99', '2a71af', '0696bb', '008f5a',
    '8dbb25', 'f3e500', 'fcc609', 'f28e1c', 'e96220', 'e32322'))


def expected(x, y):
    z = complex(x, y) / 250
    delta = z
    for n in range(101):
        if abs(z)**2 >= 10000000 or abs(delta)**2 < 0.0000001:
            return PALETTE[n % len(PALETTE)]
        next_z = (2*z + 1/(z*z))/3
        delta, z = z - next_z, next_z
    return PALETTE[101 % len(PALETTE)]


def check(art):
    ui = image['ImageDesktop'](art)
    title = 'Open a program'
    glyphs = runtime['glyph_line'](title, bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
    width = len(title) * 24

    def run_dialog(rgb):
        for x, y in ((214, 252), (342, 372)):
            offset = (1024*y+x)*3
            if all(rgb[offset+j*3072:offset+j*3072+width] == glyphs[j*width:(j+1)*width]
                   for j in range(16)):
                return x, y
        return None

    def launch(path, saver=False):
        ui.key('meta_l-r')
        x, y = ui.wait('Run dialog', run_dialog)
        ui.type_line(path)
        if saver:
            ui.keys('spc', 'shift-2', 's', 's')
        command = path + (' @ss' if saver else '')
        ui.text('Run command', x+2, y+73, command, 'e9edf2', '263b4c')
        ui.key('ret')

    def colors(frame, left, top, w, h):
        samples = [(-350, -270), (70, -271), (-23, -212), (201, -143),
                   (161, -87), (-391, -29), (0, 0), (250, 0)]
        for x, y in samples:
            row = y + h//2 if y else h//2 - 1
            for side in (row, h - 1 - row):
                pos = 3 * ((top + side) * 1024 + left + w//2 + x)
                if frame[pos:pos+3] != expected(x, y):
                    return False
        return True

    points = [(8, 24), (1000, 210), (120, 390)]
    asset = (image['ROOT'] / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    base = tuple(tuple(asset[i:i+3][::-1]) for x, y in points for i in [(1024*y+x)*4])

    def background(rgb):
        return desktop['pixels'](rgb, points) == base

    ui.wait('classic desktop', background)
    launch('newfract')
    ui.wait('windowed Newton fractal', lambda frame: colors(frame, 36, 44, 952, 696))
    ui.key('esc')
    ui.wait('desktop after Escape', background)

    launch('/demos/newfract', saver=True)
    ui.wait('fullscreen Newton fractal', lambda frame: colors(frame, 0, 0, 1024, 768))
    ui.move(ui.cursor[0] + 5, ui.cursor[1])
    ui.wait('desktop after mouse motion', background)
    print('PASS Newton fractal palette, conjugate symmetry, window exit and screensaver wake')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('path', type=Path)
    check(parser.parse_args().path.resolve())
