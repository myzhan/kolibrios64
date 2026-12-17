#!/usr/bin/env python3
"""Drive selection, clipboard transfers and history inspection through QEMU."""

import argparse
from pathlib import Path
import runpy
import time

runtime = runpy.run_path(str(Path(__file__).with_name('check-runtime.py')))
monitor = runtime['monitor']
crop = runtime['crop']
glyph_line = runtime['glyph_line']
BACK = bytes.fromhex('182532')
TEXT = bytes.fromhex('e9edf2')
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
        runtime['capture'](art, name='clipboard-scanout.ppm'))[:2] == (2048, 1536))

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
            time.sleep(0.14)

    def has_text(image, x, y, text, ink=TEXT):
        return crop(image, x, y, 8 * len(text), 16) == glyph_line(text, ink, BACK)

    def frame(name, probe):
        wait(name, lambda: probe(runtime['logical_capture'](art, f'clipboard-{name}.ppm')))

    click(32, 754)
    click(100, 466)
    click(300, 674)
    frame('converter', lambda image: has_text(image, 216, 242, 'Base Converter', TITLE))
    keys('1', '3', 'left', '2', 'ret')
    frame('insertion', lambda image: has_text(image, 288, 302, '123'))
    keys('home', 'shift-right', 'ctrl-c', 'end', 'ctrl-v', 'ret')
    frame('paste', lambda image: has_text(image, 288, 302, '1231'))
    keys('ctrl-a', 'ctrl-x')
    keys('esc')
    frame('converter-closed', lambda image: not has_text(image, 216, 242, 'Base Converter', TITLE))
    print('PASS: caret insertion, selection, copy, paste and cut')

    click(32, 754)
    click(100, 492)
    click(300, 544)
    frame('viewer', lambda image: has_text(image, 216, 238, 'Clipboard Viewer', TITLE)
          and has_text(image, 344, 278, 'UTF-8')
          and has_text(image, 424, 278, '1')
          and has_text(image, 424, 298, '1231'))
    click(455, 302)
    frame('detail-text', lambda image: has_text(image, 216, 291, '1231'))
    keys('tab')
    frame('detail-hex', lambda image: has_text(image, 216, 291, '31 32 33 31'))
    keys('f4')
    frame('open-in-tinypad', lambda image: has_text(image, 332, 619,
                                                    'Clipboard text opened as a new document.', TITLE)
          and crop(image, 334, 389, 4 * 8, 14)
          == glyph_line('1231', TEXT, bytes.fromhex('263b4c'))[:4 * 8 * 14 * 3])
    keys('esc', 'ret')
    frame('return-from-tinypad', lambda image: has_text(image, 216, 291, '31 32 33 31'))
    keys('esc')
    click(247, 505)
    frame('delete-last', lambda image: has_text(image, 424, 278, '1')
          and not has_text(image, 424, 298, '1231'))
    click(384, 505)
    frame('delete-all', lambda image: not has_text(image, 424, 278, '1'))
    # The converter owns focus. The viewer must update without a click.
    click(32, 754)
    click(100, 466)
    click(300, 674)
    keys('7', '8', 'ctrl-a', 'ctrl-c', 'esc')
    frame('external-copy', lambda image: has_text(image, 424, 278, '78'))
    click(384, 505)
    frame('clear-external', lambda image: not has_text(image, 424, 278, '78'))
    keys('esc')
    frame('viewer-closed', lambda image: not has_text(image, 216, 238, 'Clipboard Viewer', TITLE))
    # An old revision must not load an item, even through an explicit Run request.
    click(32, 754)
    click(100, 699)
    command = 'tinypad --clipboard 0 0'
    keys(*({' ': 'spc', '-': 'minus'}.get(ch, ch) for ch in command), 'ret')
    error = 'Clipboard item changed or cannot be opened as text.'
    frame('stale-clipboard', lambda image: has_text(image, 204, 499, error, TITLE)
          or has_text(image, 332, 619, error, TITLE))
    keys('esc')
    print('PASS: clipboard history, text/hex, editor handoff, stale revision rejection and delete actions')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    args = parser.parse_args()
    try:
        check(args.art_dir.resolve())
    except (OSError, ValueError) as error:
        parser.exit(1, f'FAIL: {error}\n')
