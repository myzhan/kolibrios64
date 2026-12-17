#!/usr/bin/env python3
"""Use an actual mouse to type into Tinypad with the screen keyboard."""

import argparse
from pathlib import Path
import runpy
import time

runtime = runpy.run_path(str(Path(__file__).with_name('check-runtime.py')))
window_control = runpy.run_path(str(Path(__file__).with_name('check-window-control.py')))
monitor = runtime['monitor']
crop = runtime['crop']
glyph_line = runtime['glyph_line']
BACK = bytes.fromhex('182532')
PANEL = bytes.fromhex('263b4c')
TEXT = bytes.fromhex('e9edf2')
MUTED = bytes.fromhex('acbccd')
TITLE = bytes.fromhex('ade8f4')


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
        runtime['capture'](art, name='keypanel-scanout.ppm'))[:2] == (2048, 1536))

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
            time.sleep(0.20)

    def key(name):
        monitor(art, f'sendkey {name} 30')
        time.sleep(0.16)

    def has_text(image, x, y, value, ink=TEXT, bg=BACK):
        return crop(image, x, y, len(value) * 8, 16) == glyph_line(value, ink, bg)

    def frame(name, probe):
        wait(name, lambda: probe(runtime['logical_capture'](art, f'keypanel-{name}.ppm')))

    def keyboard_visible(image):
        return has_text(image, 216, 436, 'Screen keyboard', TITLE)

    def editor_text(label, text):
        frame(label, lambda image: has_text(image, 206, 269, text, TEXT, PANEL)
              and keyboard_visible(image))

    click(32, 754)
    click(100, 492)
    click(300, 492)
    click(500, 726)
    frame('open', keyboard_visible)
    click(277, 566)
    frame('no-target', lambda image: has_text(
        image, 216, 672, 'Select the window that should receive keys.', MUTED))

    click(32, 754)
    click(100, 518)
    click(300, 596)
    frame('editor', lambda image: has_text(image, 204, 234, 'Untitled', TITLE)
          and keyboard_visible(image))
    click(244, 592)                     # Shift
    click(277, 566)                     # A
    click(393, 591)                     # B
    editor_text('shift', 'Ab')
    click(232, 566)                     # Caps
    click(341, 591)                     # C
    click(232, 566)                     # Caps off
    key('d')
    editor_text('caps-and-physical', 'AbCd')
    click(630, 619)                     # E0 Left
    click(321, 542)                     # E
    key('end')
    editor_text('extended', 'AbCed')

    click(770, 408)
    frame('minimized', lambda image: not keyboard_visible(image))
    # Compact task buttons follow the visible windows, not process slots.
    image = runtime['logical_capture'](art, 'keypanel-taskbar.ppm')
    left = window_control['task_label'](image, 'Screen', window_control['INACTIVE'])
    if left is None:
        raise ValueError('missing minimized screen keyboard task button')
    click(left + 28, 754)
    frame('restored', keyboard_visible)
    click(321, 542)
    editor_text('restored-typing', 'AbCede')
    click(816, 408)
    key('f')
    frame('closed', lambda image: not keyboard_visible(image)
          and has_text(image, 206, 269, 'AbCedef', TEXT, PANEL))
    print('PASS: screen keyboard preserves editor focus, sends modifiers and extended keys, and survives minimize/restore')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    args = parser.parse_args()
    try:
        check(args.art_dir.resolve())
    except (OSError, ValueError) as error:
        parser.exit(1, f'FAIL: {error}\n')
