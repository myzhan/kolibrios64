#!/usr/bin/env python3
"""Compare the native magnifier with the logical desktop pixels it samples."""

import argparse
from pathlib import Path
import runpy
import time

runtime = runpy.run_path(str(Path(__file__).with_name('check-runtime.py')))
monitor = runtime['monitor']
crop = runtime['crop']
glyph_line = runtime['glyph_line']

ZOOM_X, ZOOM_Y = 352, 278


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
        runtime['capture'](art, name='magnify-scanout.ppm'))[:2] == (2048, 1536))

    mouse_x, mouse_y = 517, 387

    def move(x, y):
        nonlocal mouse_x, mouse_y
        while (mouse_x, mouse_y) != (x, y):
            dx = min(127, max(-127, x - mouse_x))
            dy = min(127, max(-127, y - mouse_y))
            monitor(art, f'mouse_move {dx} {dy}')
            mouse_x += dx
            mouse_y += dy
            time.sleep(0.05)

    def button(state):
        monitor(art, f'mouse_button {state}')
        time.sleep(0.22)

    def click(x, y):
        move(x, y)
        button(1)
        button(0)

    def frame(name, probe):
        wait(name, lambda: probe(runtime['logical_capture'](art, f'magnify-{name}.ppm')))

    heading = glyph_line('Screen magnifier', bytes.fromhex('ade8f4'), bytes.fromhex('182532'))

    def has_window(image):
        return crop(image, 216, 242, 128, 16) == heading

    def matches_zoom(image, origin_x, origin_y, samples):
        colors = [crop(image, origin_x + x, origin_y + y, 1, 1) for x, y in samples]
        return len(set(colors)) >= 2 and all(
            crop(image, ZOOM_X + x * 8, ZOOM_Y + y * 8, 7, 7) == color * 49
            for (x, y), color in zip(samples, colors))

    click(32, 754)
    click(100, 492)
    click(300, 492)
    click(500, 700)
    frame('open', has_window)

    upper = ((20, 17), (25, 23), (33, 22), (18, 28))
    move(4, 8)
    frame('clamp-upper', lambda image: matches_zoom(image, 0, 0, upper))
    button(1)
    move(1015, 699)
    frame('frozen', lambda image: matches_zoom(image, 0, 0, upper))
    button(0)

    right = ((12, 5), (18, 10), (17, 19), (29, 9))
    frame('clamp-right', lambda image: matches_zoom(image, 984, 684, right))
    click(816, 208)
    frame('closed', lambda image: not has_window(image))
    print('PASS: logical readback, 8x pixel grid, edge clamping and mouse-button freeze')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    args = parser.parse_args()
    try:
        check(args.art_dir.resolve())
    except (OSError, ValueError) as error:
        parser.exit(1, f'FAIL: {error}\n')
