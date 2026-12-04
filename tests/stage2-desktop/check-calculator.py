#!/usr/bin/env python3
"""Exercise decimal, scientific and radix modes of native Calculator."""

import argparse
from pathlib import Path
import runpy
import time

runtime = runpy.run_path(str(Path(__file__).with_name('check-runtime.py')))
monitor = runtime['monitor']
crop = runtime['crop']
glyph_line = runtime['glyph_line']
BACK = bytes.fromhex('182532')
PANEL = bytes.fromhex('263b4c')
TITLE = bytes.fromhex('ade8f4')
ERROR = bytes.fromhex('ffab9b')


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
        runtime['capture'](art, name='calculator-scanout.ppm'))[:2] == (2048, 1536))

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
            time.sleep(0.12)

    def has_text(image, x, y, value, ink=TITLE, bg=BACK):
        return crop(image, x, y, len(value) * 8, 16) == glyph_line(value, ink, bg)

    def frame(name, probe):
        wait(name, lambda: probe(runtime['logical_capture'](art, f'calculator-{name}.ppm')))

    def expect(name, value, ink=TITLE):
        frame(name, lambda image: has_text(image, 226, 281, value, ink, PANEL))

    click(32, 754)
    click(100, 518)
    click(300, 544)
    frame('open', lambda image: has_text(image, 216, 239, 'Calculator'))
    keys('1', 'dot', '5', 'shift-equal', '2', 'dot', '2', '5', 'ret')
    expect('decimal', '3.75')
    keys('f2', '2', '5', '5', 'f3')
    expect('hex', 'FF')
    keys('f3')
    expect('binary', '11111111')
    keys('f3')
    expect('decimal-again', '255')
    keys('f2', '9')
    click(580, 450)                     # square root
    expect('sqrt', '3')
    keys('f2', '4')
    click(580, 376)                     # reciprocal
    expect('reciprocal', '0.25')
    keys('f2', '0', 'dot', '5')
    click(752, 339)                     # arcsine
    expect('asin', '0.523598776')
    keys('f2', '1')
    click(752, 413)                     # arctangent
    expect('atan', '0.785398163')
    keys('f2', '3', 'slash', '0', 'ret')
    expect('divide-zero', 'Division by zero', ERROR)
    keys('4')
    click(407, 450)                     # negate
    click(580, 450)                     # square root of a negative value
    expect('domain-error', 'Invalid operation', ERROR)
    keys('esc')
    frame('closed', lambda image: not has_text(image, 216, 239, 'Calculator'))
    print('PASS: Calculator decimal arithmetic, radix conversion, x87 functions and error recovery')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    args = parser.parse_args()
    try:
        check(args.art_dir.resolve())
    except (OSError, ValueError) as error:
        parser.exit(1, f'FAIL: {error}\n')
