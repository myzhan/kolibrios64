#!/usr/bin/env python3
"""Drive the original Graphics menu entry and check Pipet screen sampling."""

import argparse
from pathlib import Path
import runpy
import time

HERE = Path(__file__).resolve().parent
runtime = runpy.run_path(str(HERE / 'check-runtime.py'))
monitor = runtime['monitor']
crop = runtime['crop']
glyph_line = runtime['glyph_line']
MENU = bytes.fromhex('ddd7cf')
HIGHLIGHT = bytes.fromhex('f7f1e9')
ARMED = bytes.fromhex('c1ddff')
YELLOW = bytes.fromhex('fef977')
BLACK = bytes(3)
WHITE = bytes.fromhex('ffffff')


def check(art):
    mouse_x, mouse_y = 517, 387

    def wait(label, probe):
        limit = time.monotonic() + 20
        while time.monotonic() < limit:
            if probe():
                return
            time.sleep(0.10)
        raise ValueError(f'missing expected output in {label}')

    def frame(label, probe):
        wait(label, lambda: probe(runtime['logical_capture'](art, f'pipet-{label}.ppm')))

    def move(x, y):
        nonlocal mouse_x, mouse_y
        while (mouse_x, mouse_y) != (x, y):
            dx = min(127, max(-127, x - mouse_x))
            dy = min(127, max(-127, y - mouse_y))
            monitor(art, f'mouse_move {dx} {dy}')
            time.sleep(0.06)
            mouse_x += dx
            mouse_y += dy

    def click(x, y, hold=0.10):
        move(x, y)
        monitor(art, 'mouse_button 1')
        if hold:
            time.sleep(hold)
        monitor(art, 'mouse_button 0')
        if hold:
            time.sleep(0.10)

    def keys(*names):
        for name in names:
            monitor(art, f'sendkey {name} 30')
            time.sleep(0.12)

    def label(image, x, y, value, fg, bg):
        return crop(image, x, y, len(value) * 8, 16) == glyph_line(value, fg, bg)

    serial = art / 'serial.log'
    wait('boot', lambda: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
    wait('scanout', lambda: runtime['parse_ppm'](
        runtime['capture'](art, name='pipet-scanout.ppm'))[:2] == (2048, 1536))
    click(32, 754)
    click(100, 699)
    keys(*'kruler', 'ret')
    frame('ruler', lambda image: crop(image, 16, 80, 1, 1) == YELLOW
          and crop(image, 15, 80, 1, 1) == BLACK)

    click(32, 754)
    move(85, 410)
    frame('hover-root', lambda image: crop(image, 195, 410, 1, 1) == HIGHLIGHT
          and crop(image, 400, 725, 1, 1) != MENU)
    move(85, 480)
    frame('hover-change', lambda image: crop(image, 195, 410, 1, 1) == MENU
          and crop(image, 195, 480, 1, 1) == HIGHLIGHT)
    keys('up')
    frame('key-selection', lambda image: crop(image, 195, 460, 1, 1) == HIGHLIGHT
          and crop(image, 195, 480, 1, 1) == MENU)
    keys('up', 'up', 'right')
    move(310, 725)
    frame('hover-child', lambda image: crop(image, 195, 410, 1, 1) == HIGHLIGHT
          and crop(image, 392, 725, 1, 1) == HIGHLIGHT)
    keys('left')
    frame('key-back', lambda image: crop(image, 195, 410, 1, 1) == HIGHLIGHT
          and crop(image, 392, 725, 1, 1) != HIGHLIGHT)
    keys('ret', 'up')
    frame('key-wrap', lambda image: crop(image, 392, 725, 1, 1) == HIGHLIGHT)
    keys('ret')
    move(16, 80)
    frame('sample', lambda image: crop(image, 150, 145, 1, 1) == YELLOW
          and crop(image, 246, 179, 1, 1) == BLACK
          and label(image, 134, 172, 'FEF977', BLACK, WHITE)
          and label(image, 114, 204, '254,249,119', BLACK, WHITE))
    print('PASS: mouse highlighting and keyboard navigation reach Pipet, which samples pixels beneath the cursor')

    click(16, 80, hold=0)
    move(402, 180)
    frame('frozen', lambda image: crop(image, 109, 137, 1, 1) == WHITE
          and crop(image, 150, 145, 1, 1) == YELLOW)
    click(132, 212)
    click(246, 179)
    move(402, 180)
    frame('black-cell', lambda image: crop(image, 150, 145, 1, 1) == BLACK
          and label(image, 134, 172, '000000', BLACK, WHITE))
    keys('c')
    edge_frame = runtime['logical_capture'](art, 'pipet-before-edge.ppm')
    edge_color = crop(edge_frame, 3, 3, 1, 1)
    keys('p')
    move(0, 0)
    frame('rearmed-edge', lambda image: crop(image, 109, 137, 1, 1) == ARMED
          and crop(image, 150, 145, 1, 1) == edge_color)
    click(309, 111)
    click(40, 80)
    keys('esc')

    click(32, 754)
    click(100, 492)
    click(300, 544)
    clipboard_text = bytes.fromhex('e9edf2')
    clipboard_panel = bytes.fromhex('182532')
    frame('clipboard', lambda image:
          label(image, 424, 278, '254,249,119', clipboard_text, clipboard_panel)
          and label(image, 424, 298, '000000', clipboard_text, clipboard_panel))
    print('PASS: quick-click freeze, cell selection, edge clamping, and RGB/hex clipboard transfer')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    args = parser.parse_args()
    try:
        check(args.art_dir.resolve())
    except (OSError, ValueError) as error:
        parser.exit(1, f'FAIL: {error}\n')
