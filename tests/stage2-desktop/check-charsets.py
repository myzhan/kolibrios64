#!/usr/bin/env python3
"""Check stock-font glyphs, Unicode pages, UTF-8 bytes and raw key display."""

import argparse
from pathlib import Path
import runpy
import time

REPO = Path(__file__).resolve().parents[2]
runtime = runpy.run_path(str(Path(__file__).with_name('check-runtime.py')))
monitor = runtime['monitor']
crop = runtime['crop']
glyph_line = runtime['glyph_line']
BACK = bytes.fromhex('182532')
PANEL = bytes.fromhex('263b4c')
TITLE = bytes.fromhex('ade8f4')
TEXT = bytes.fromhex('e9edf2')


def check(art):
    def wait(label, probe):
        until = time.monotonic() + 15
        while time.monotonic() < until:
            if probe():
                return
            time.sleep(0.10)
        raise ValueError(f'missing expected output in {label}')

    serial = art / 'serial.log'
    wait('boot', lambda: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
    wait('scanout', lambda: runtime['parse_ppm'](
        runtime['capture'](art, name='charsets-scanout.ppm'))[:2] == (2048, 1536))

    mouse_x, mouse_y = 517, 387

    def click(x, y):
        nonlocal mouse_x, mouse_y
        while (mouse_x, mouse_y) != (x, y):
            dx = min(127, max(-127, x - mouse_x))
            dy = min(127, max(-127, y - mouse_y))
            monitor(art, f'mouse_move {dx} {dy}')
            mouse_x += dx
            mouse_y += dy
            time.sleep(0.05)
        for button in (1, 0):
            monitor(art, f'mouse_button {button}')
            time.sleep(0.18)

    def keys(*names):
        for name in names:
            if 'invalid parameter' in monitor(art, f'sendkey {name} 30').lower():
                raise ValueError(f'QEMU rejected {name}')
            time.sleep(0.13)

    def has_text(image, x, y, value, ink=TEXT):
        return crop(image, x, y, len(value) * 8, 16) == glyph_line(value, ink, BACK)

    def frame(name, probe):
        wait(name, lambda: probe(runtime['logical_capture'](art, f'charsets-{name}.ppm')))

    def glyph(image, font, height, code, scale=4, msb=False):
        file = REPO / 'user/charsets/fonts' / font
        raw = file.read_bytes()[code * height:(code + 1) * height]
        expected = b''
        for row in raw:
            colors = ((TEXT if row & (1 << bit) else PANEL)
                      for bit in (range(7, -1, -1) if msb else range(8)))
            expected += b''.join(pixel * scale for pixel in colors) * scale
        y = 314 if height == 9 else 311
        return crop(image, 670, y, 8 * scale, height * scale) == expected

    click(32, 754)
    click(100, 466)
    click(300, 700)
    frame('small', lambda image: has_text(image, 216, 239, 'Charsets Viewer', TITLE)
          and has_text(image, 682, 440, '0041')
          and glyph(image, 'cp866-6x9.raw', 9, 0x41))
    keys('f3')
    frame('wide', lambda image: glyph(image, 'cp866-8x16.raw', 16, 0x41, msb=True))
    keys('f5', 'pgup', 'pgup', 'pgup', 'pgup')
    frame('unicode', lambda image: has_text(image, 682, 440, '0441')
          and has_text(image, 682, 462, 'D181')
          and glyph(image, 'Unicode-8x16.raw', 16, 0x441))
    click(270, 345)
    frame('selected', lambda image: has_text(image, 682, 440, '0442')
          and has_text(image, 682, 462, 'D182'))
    keys('kp_add')
    frame('scaled', lambda image: glyph(image, 'Unicode-8x16.raw', 16, 0x442, scale=5))
    keys('f6', 'b')
    frame('raw-key', lambda image: has_text(image, 682, 440, '0062')
          and has_text(image, 682, 484, '030'))
    keys('esc')
    print('PASS: stock bitmap fonts, Unicode pages, code point and UTF-8 display, scaling and raw key read')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    args = parser.parse_args()
    try:
        check(args.art_dir.resolve())
    except (OSError, ValueError) as error:
        parser.exit(1, f'FAIL: {error}\n')
