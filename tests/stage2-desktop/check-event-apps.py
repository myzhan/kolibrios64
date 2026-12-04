#!/usr/bin/env python3
"""Exercise native Timer and Base Converter using QEMU keyboard and mouse input."""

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
TEXT = bytes.fromhex('e9edf2')
TITLE = bytes.fromhex('ade8f4')
ERROR = bytes.fromhex('ffab9b')


def check(art):
    def wait(name, probe):
        deadline = time.monotonic() + 15
        while time.monotonic() < deadline:
            result = probe()
            if result:
                return result
            time.sleep(0.1)
        raise ValueError(f'missing expected output in {name}')

    serial = art / 'serial.log'
    wait('boot', lambda: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
    wait('scanout', lambda: runtime['parse_ppm'](
        runtime['capture'](art, name='event-apps-scanout.ppm'))[:2] == (2048, 1536))

    mouse_x, mouse_y = 517, 387

    def click(x, y):
        nonlocal mouse_x, mouse_y
        while (mouse_x, mouse_y) != (x, y):
            dx = min(127, max(-127, x - mouse_x))
            dy = min(127, max(-127, y - mouse_y))
            monitor(art, f'mouse_move {dx} {dy}')
            mouse_x += dx
            mouse_y += dy
            time.sleep(0.06)
        for button in (1, 0):
            monitor(art, f'mouse_button {button}')
            time.sleep(0.18)

    def key(name):
        reply = monitor(art, f'sendkey {name} 30')
        if 'invalid parameter' in reply.lower():
            raise ValueError(f'QEMU rejected {name}')
        time.sleep(0.12)

    def keys(*names):
        for name in names:
            key(name)

    def has_text(frame, x, y, value, fg=TEXT, bg=BACK):
        return crop(frame, x, y, 8 * len(value), 16) == glyph_line(value, fg, bg)

    def read_frame(name, predicate):
        return wait(name, lambda: predicate(runtime['logical_capture'](art, f'event-apps-{name}.ppm')))

    def open_timer():
        click(32, 754)
        click(100, 570)
        click(300, 622)

    def read_uptime(frame):
        if not has_text(frame, 216, 244, 'System uptime', TITLE):
            return None
        digits = {
            glyph_line(ch, TEXT, PANEL): ch for ch in '0123456789:'
        }
        chars = [digits.get(crop(frame, 234 + 8 * i, 293, 8, 16)) for i in range(8)]
        if None in chars or chars[2] != ':' or chars[5] != ':':
            return None
        hours, minutes, seconds = map(int, ''.join(chars).split(':'))
        return 1 + hours * 3600 + minutes * 60 + seconds

    open_timer()
    first = read_frame('timer', read_uptime)
    read_frame('timer-advances', lambda frame: (read_uptime(frame) or 0) > first)
    open_timer()
    read_frame('timer-raise', read_uptime)
    key('esc')
    read_frame('timer-exits', lambda frame: read_uptime(frame) is None)
    print('PASS: Timer menu launch, timed wakeups, duplicate launch and Escape')

    click(32, 754)
    click(100, 466)
    click(300, 674)
    read_frame('converter', lambda frame: has_text(frame, 216, 242, 'Base Converter', TITLE))

    def value(name, binary, unsigned, signed, hex_value):
        read_frame(name, lambda frame: has_text(frame, 288, 278, binary)
                   and has_text(frame, 288, 302, unsigned)
                   and has_text(frame, 288, 326, signed)
                   and has_text(frame, 288, 350, hex_value))

    keys('f', 'e', 'backspace', 'f', 'h', 'ret')
    value('hexadecimal', '0' * 56 + '1' * 8, '255', '255', '0' * 14 + 'FF')
    click(239, 447)
    value('left-shift', '0' * 55 + '1' * 8 + '0', '510', '510', '0' * 13 + '1FE')
    keys('ctrl-a', 'delete', 'minus', '2', 'd')
    click(600, 447)
    value('signed', '1' * 63 + '0', '18446744073709551614', '-2', 'F' * 15 + 'E')
    click(480, 447)
    value('arithmetic-right', '1' * 64, '18446744073709551615', '-1', 'F' * 16)
    click(360, 447)
    value('logical-right', '0' + '1' * 63, '9223372036854775807', '9223372036854775807', '7' + 'F' * 15)
    click(720, 447)
    keys('1', '0', '2', 'b', 'ret')
    read_frame('invalid-digit', lambda frame: has_text(
        frame, 216, 481, 'Invalid digits or number out of 64-bit range', ERROR)
        and has_text(frame, 288, 350, '7' + 'F' * 15))
    keys('ctrl-a', 'delete', *'18446744073709551616', 'ret')
    read_frame('overflow', lambda frame: has_text(
        frame, 216, 481, 'Invalid digits or number out of 64-bit range', ERROR)
        and has_text(frame, 288, 350, '7' + 'F' * 15))
    keys('ctrl-a', 'delete', '1', '0', '1', '0', 'b', 'ret')
    value('binary', '0' * 60 + '1010', '10', '10', '0' * 15 + 'A')
    click(816, 208)
    read_frame('converter-exits', lambda frame: not has_text(frame, 216, 242, 'Base Converter', TITLE))
    print('PASS: Base Converter keyboard and mouse wakeups, signed values, shifts and overflow')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    args = parser.parse_args()
    try:
        check(args.art_dir.resolve())
    except (OSError, ValueError) as error:
        parser.exit(1, f'FAIL: {error}\n')
