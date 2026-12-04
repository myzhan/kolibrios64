#!/usr/bin/env python3
"""Drive the native expression calculator through its desktop shortcut."""

import argparse
from pathlib import Path
import runpy
import time

runtime = runpy.run_path(str(Path(__file__).with_name('check-runtime.py')))
monitor = runtime['monitor']
crop = runtime['crop']
glyph_line = runtime['glyph_line']
BACK = bytes.fromhex('182532')
TITLE = bytes.fromhex('ade8f4')
ERROR = bytes.fromhex('ffab9b')


def check(art):
    def wait(label, probe):
        until = time.monotonic() + 15
        while time.monotonic() < until:
            if probe():
                return
            time.sleep(0.1)
        raise ValueError(f'missing expected output in {label}')

    serial = art / 'serial.log'
    wait('boot', lambda: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
    wait('scanout', lambda: runtime['parse_ppm'](
        runtime['capture'](art, name='calcplus-scanout.ppm'))[:2] == (2048, 1536))

    mouse_x, mouse_y = 517, 387

    def click(x, y):
        nonlocal mouse_x, mouse_y
        while (mouse_x, mouse_y) != (x, y):
            dx = min(127, max(-127, x - mouse_x))
            dy = min(127, max(-127, y - mouse_y))
            monitor(art, f'mouse_move {dx} {dy}')
            mouse_x += dx
            mouse_y += dy
            time.sleep(0.04)
        monitor(art, 'mouse_button 1')
        time.sleep(0.10)
        monitor(art, 'mouse_button 0')
        time.sleep(0.08)

    def keys(*names):
        for name in names:
            if 'invalid parameter' in monitor(art, f'sendkey {name} 30').lower():
                raise ValueError(f'QEMU rejected {name}')
            time.sleep(0.12)

    def has_text(image, x, y, value, ink):
        return crop(image, x, y, len(value) * 8, 16) == glyph_line(value, ink, BACK)

    def frame(name, probe):
        wait(name, lambda: probe(runtime['logical_capture'](art, f'calcplus-{name}.ppm')))

    def expect(name, value, ink=TITLE):
        frame(name, lambda image: has_text(image, 220, 306, value, ink))

    click(238, 25)
    click(238, 25)
    frame('open', lambda image: has_text(image, 212, 238, 'Calculator+', TITLE))
    keys('2', 'shift-equal', '3', 'shift-8', '4', 'ret')
    expect('precedence', '14')
    keys('f2', '2', 'shift-6', '3', 'shift-6', '2', 'ret')
    expect('right-power', '512')
    keys('f2', *'abs', 'shift-9', 'minus', '3', 'shift-0', 'shift-equal',
         *'sqr', 'shift-9', '2', 'shift-0', 'ret')
    expect('functions', '7')
    keys('f2', 'minus', '7', 'shift-5', '3', 'ret')
    expect('signed-remainder', '-1')
    keys('f2', '3', 'slash', '0', 'ret')
    expect('divide-error', 'Division by zero', ERROR)
    keys('f2', '2', 'shift-6', '6', '3', 'ret')
    expect('range-error', 'Integer out of range', ERROR)
    keys('f2', '6', 'shift-equal', 'shift-9', '2', 'ret')
    expect('syntax-error', 'Invalid expression', ERROR)
    click(250, 357)
    keys('ret')
    expect('recalled', '-1')

    keys('f2')
    for x, y in ((560, 452), (768, 416), (610, 452), (768, 452)):
        click(x, y)
    expect('mouse', '3')
    keys('esc')
    frame('closed', lambda image: not has_text(image, 212, 238, 'Calculator+', TITLE))
    print('PASS: Calculator+ precedence, right-associative power, functions, errors, history and keypad')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    args = parser.parse_args()
    try:
        check(args.art_dir.resolve())
    except (OSError, ValueError) as error:
        parser.exit(1, f'FAIL: {error}\n')
