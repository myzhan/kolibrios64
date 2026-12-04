#!/usr/bin/env python3
"""Check Color Reference selection, formatting and help in a fresh desktop."""
import argparse
from pathlib import Path
import runpy
import time

runtime = runpy.run_path(str(Path(__file__).with_name('check-runtime.py')))
monitor = runtime['monitor']
crop = runtime['crop']
glyph_line = runtime['glyph_line']
# Run occupies the first window slot when it launches Color Reference.
CLIENT_X, CLIENT_Y = 320, 344
BACKGROUND = bytes.fromhex('182532')
TEXT = bytes.fromhex('e9edf2')


def check(art):
    mouse_x, mouse_y = 517, 387

    def click(x, y, button=1):
        nonlocal mouse_x, mouse_y
        while (mouse_x, mouse_y) != (x, y):
            dx = max(-127, min(127, x - mouse_x))
            dy = max(-127, min(127, y - mouse_y))
            monitor(art, f'mouse_move {dx} {dy}')
            mouse_x += dx
            mouse_y += dy
            time.sleep(.05)
        monitor(art, f'mouse_button {button}')
        time.sleep(.10)
        monitor(art, 'mouse_button 0')
        time.sleep(.10)

    def keys(*names):
        for name in names:
            monitor(art, f'sendkey {name} 30')
            time.sleep(.10)

    def expect(name, probe):
        deadline = time.monotonic() + 15
        while time.monotonic() < deadline:
            frame = runtime['logical_capture'](art, name + '.ppm')
            if probe(frame):
                return
            time.sleep(.15)
        raise ValueError(f'{name} did not appear')

    def swatch(frame, x, y, hex_color):
        return crop(frame, CLIENT_X + x, CLIENT_Y + y, 1, 1) == bytes.fromhex(hex_color)

    def label(frame, x, y, value):
        pixels = glyph_line(value, TEXT, BACKGROUND)
        return crop(frame, CLIENT_X + x, CLIENT_Y + y, len(value) * 8, 16) == pixels

    click(32, 754)
    click(100, 699)
    keys(*'colorref', 'ret')
    expect('palette', lambda frame:
           swatch(frame, 33, 41, 'e0e0e0') and swatch(frame, 550, 216, '4ba010'))
    click(CLIENT_X + 100, CLIENT_Y + 45)
    click(CLIENT_X + 165, CLIENT_Y + 45, button=2)
    expect('independent-picks', lambda frame:
           swatch(frame, 125, 256, 'e7e6a0') and swatch(frame, 125, 284, 'e7e05a')
           and label(frame, 158, 252, '#E7E6A0') and label(frame, 158, 280, '#E7E05A')
           and label(frame, 250, 280, 'Lemon Yellow'))
    click(CLIENT_X + 94, CLIENT_Y + 45)
    expect('gap', lambda frame: label(frame, 158, 252, '#E7E6A0'))
    keys('h')
    expect('help', lambda frame: label(frame, 32, 65, 'Left-click a swatch'))
    keys('h')
    expect('restored', lambda frame: label(frame, 158, 280, '#E7E05A'))
    keys('esc')
    expect('closed', lambda frame: not swatch(frame, 33, 41, 'e0e0e0'))
    print('PASS Color Reference palette, independent mouse picks, hex and names, help and close')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    args = parser.parse_args()
    check(args.art_dir.resolve())
