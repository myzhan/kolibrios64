#!/usr/bin/env python3
"""Exercise the Calendar and CPU ports with a fixed RTC in QEMU."""

import argparse
from pathlib import Path
import runpy
import time

REPO = Path(__file__).resolve().parents[2]
runtime = runpy.run_path(str(REPO / 'tests/stage2-desktop/check-runtime.py'))
monitor = runtime['monitor']
crop = runtime['crop']
glyph_line = runtime['glyph_line']

BACK = b'\x18\x25\x32'
TITLE = b'\xad\xe8\xf4'
TEXT = b'\xe9\xed\xf2'
SELECTED = b'\x36\x56\x72'


def check(art):
    serial = art / 'serial.log'
    deadline = time.monotonic() + 30
    while time.monotonic() < deadline:
        if serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text():
            break
        time.sleep(0.15)
    else:
        raise ValueError('desktop did not boot')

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
            time.sleep(0.20)

    def key(name):
        reply = monitor(art, f'sendkey {name} 30')
        if 'invalid parameter' in reply.lower():
            raise ValueError(f'QEMU rejected {name}')
        time.sleep(0.16)

    def has_text(frame, x, y, value, fg=TITLE, bg=BACK):
        return crop(frame, x, y, len(value) * 8, 16) == glyph_line(value, fg, bg)

    def wait_frame(name, predicate):
        deadline = time.monotonic() + 10
        while time.monotonic() < deadline:
            frame = runtime['logical_capture'](art, f'utilities-{name}.ppm')
            if predicate(frame):
                return frame
            time.sleep(0.15)
        raise ValueError(f'missing expected pixels in {name}')

    def calendar(name, month, year):
        return wait_frame(name, lambda frame: has_text(frame, 216, 242, month)
                          and has_text(frame, 304, 242, year))

    # Foundation publishes its marker before the desktop switches to VirtIO scanout.
    deadline = time.monotonic() + 10
    while time.monotonic() < deadline:
        raw = runtime['capture'](art, name='utilities-startup.ppm')
        if runtime['parse_ppm'](raw)[:2] == (2048, 1536):
            break
        time.sleep(0.15)
    else:
        raise ValueError('desktop never reached 2048x1536')
    initial = runtime['logical_capture'](art, 'utilities-initial.ppm')
    click(1000, 754)
    today = calendar('february', 'February', '2024')
    if not has_text(today, 480, 419, '29', TITLE, SELECTED):
        raise ValueError('29 February is not highlighted in its Thursday cell')
    key('pgup')
    calendar('january', 'January', '2024')
    key('pgup')
    calendar('december', 'December', '2023')
    key('home')
    calendar('home', 'February', '2024')
    key('bracket_right')
    shortened = calendar('next-year', 'February', '2025')
    if not has_text(shortened, 564, 419, '28', TEXT, SELECTED):
        raise ValueError('the selected day was not clamped to 28 in a non-leap year')
    key('home')
    calendar('home-after-year', 'February', '2024')
    click(412, 500)
    calendar('next-button', 'March', '2024')
    click(492, 500)
    calendar('today-button', 'February', '2024')
    print('PASS: RTC date, leap-day placement, year rollover, keyboard and mouse calendar controls')

    click(32, 754)
    click(100, 492)
    click(300, 622)
    wait_frame('processes', lambda frame: has_text(frame, 332, 356, 'Process manager')
               and has_text(frame, 500, 403, 'Calendar', TEXT, SELECTED)
               and has_text(frame, 500, 421, 'Processes', TEXT))
    key('delete')
    wait_frame('confirm', lambda frame: has_text(frame, 332, 606, 'Terminate PID'))
    key('esc')
    wait_frame('cancelled', lambda frame: has_text(frame, 500, 403, 'Calendar', TEXT, SELECTED)
               and not has_text(frame, 332, 606, 'Terminate PID'))
    key('delete')
    key('ret')
    wait_frame('terminated', lambda frame: has_text(frame, 500, 403, 'Processes', TEXT, SELECTED)
               and crop(frame, 200, 204, 64, 16) == crop(initial, 200, 204, 64, 16))
    key('delete')
    wait_frame('self-protected', lambda frame: has_text(frame, 500, 403, 'Processes', TEXT, SELECTED)
               and not has_text(frame, 332, 606, 'Terminate PID'))
    print('PASS: process snapshot, stop cancellation, termination cleanup and self protection')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    args = parser.parse_args()
    try:
        check(args.art_dir.resolve())
    except (OSError, ValueError) as error:
        parser.exit(1, f'FAIL: {error}\n')
