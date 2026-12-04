#!/usr/bin/env python3
"""Check both native clocks and the keyboard scan-code history in QEMU."""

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
TEXT = bytes.fromhex('e9edf2')
MUTED = bytes.fromhex('acbccd')
LED_ON = bytes.fromhex('ff5465')
LED_OFF = bytes.fromhex('263b4c')


def check(art):
    def wait(label, probe):
        until = time.monotonic() + 15
        while time.monotonic() < until:
            result = probe()
            if result:
                return result
            time.sleep(0.1)
        raise ValueError(f'missing expected output in {label}')

    serial = art / 'serial.log'
    wait('boot', lambda: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
    wait('scanout', lambda: runtime['parse_ppm'](
        runtime['capture'](art, name='clocks-input-scanout.ppm'))[:2] == (2048, 1536))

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

    def key(name):
        if 'invalid parameter' in monitor(art, f'sendkey {name} 30').lower():
            raise ValueError(f'QEMU rejected {name}')
        time.sleep(0.14)

    def has_text(image, x, y, text, ink=TEXT):
        return crop(image, x, y, 8 * len(text), 16) == glyph_line(text, ink, BACK)

    def frame(name, probe):
        return wait(name, lambda: probe(runtime['logical_capture'](art, f'clocks-input-{name}.ppm')))

    click(32, 754)
    click(100, 570)
    click(300, 544)
    frame('analog', lambda image: has_text(image, 216, 242, 'Analog clock', TITLE)
          and has_text(image, 488, 429, 'Jan 23', MUTED)
          and crop(image, 598, 386, 1, 1) == TEXT)
    key('esc')
    frame('analog-closed', lambda image: not has_text(image, 216, 242, 'Analog clock', TITLE))
    print('PASS: analog clock renders fixed RTC date and minute hand')

    click(32, 754)
    click(100, 570)
    click(300, 570)

    def seconds(image):
        if not has_text(image, 216, 242, 'Binary clock', TITLE):
            return None
        if not all(has_text(image, x, 472, digit) for x, digit in zip(
                (296, 344, 476, 524), '0315')):
            return None
        if any(crop(image, 345, y, 1, 1) != color for y, color in (
                (326, LED_OFF), (362, LED_OFF), (398, LED_ON), (434, LED_ON))):
            return None
        value = 0
        for x in (652, 700):
            digit = 0
            for y in (326, 362, 398, 434):
                ink = crop(image, x, y, 1, 1)
                if ink not in (LED_ON, LED_OFF):
                    return None
                digit = digit * 2 + (ink == LED_ON)
            value = 10 * value + digit
        return value + 1

    first = frame('binary', seconds)
    frame('binary-ticks', lambda image: seconds(image) not in (None, first))
    key('esc')
    frame('binary-closed', lambda image: not has_text(image, 216, 242, 'Binary clock', TITLE))
    print('PASS: binary clock displays RTC 03:15 and updates BCD seconds')

    click(32, 754)
    click(100, 466)
    click(300, 726)
    frame('scan-start', lambda image: has_text(image, 216, 236, 'Key SCAN-codes', TITLE))
    key('a')
    key('left')
    frame('scan-events', lambda image: all(
        has_text(image, 216, y, code) and has_text(image, 352, y, state)
        for y, code, state in ((279, '1E', 'Down'), (295, '9E', 'Up'),
                               (311, 'E0 4B', 'Down'), (327, 'E0 CB', 'Up')))
        and has_text(image, 456, 279, 'a'))
    for _ in range(7):
        key('b')
    frame('scan-last-16', lambda image: has_text(image, 216, 279, 'E0 4B')
          and has_text(image, 216, 519, 'B0'))
    key('esc')
    frame('scan-closed', lambda image: not has_text(image, 216, 236, 'Key SCAN-codes', TITLE))
    print('PASS: ASCII, extended make/break, 16-event history and Escape')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    args = parser.parse_args()
    try:
        check(args.art_dir.resolve())
    except (OSError, ValueError) as error:
        parser.exit(1, f'FAIL: {error}\n')
