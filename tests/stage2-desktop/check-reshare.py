#!/usr/bin/env python3
"""Check the native Shared resources menu, tabs and background publisher."""
import argparse
from pathlib import Path
import runpy
import zlib

DESKTOP = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
CLIENT_X, CLIENT_Y = 128, 104
ICON_TOP = 48


def check(art):
    ui = DESKTOP['Desktop'](art)
    assets = DESKTOP['ROOT'] / 'user/reshare/assets'

    def open_viewer():
        ui.click(32, 754)
        ui.click(100, 466)
        ui.click(300, 649)
        ui.move(970, 700)

    def pixels(label, points, expected):
        ui.wait(label, lambda frame: DESKTOP['pixels'](frame, points) == expected)

    def icon_pixels(width, background):
        source = zlib.decompress((assets / f'icons{width}.bgra.z').read_bytes())
        points, colors = [], []
        for i in range(width * width):
            b, g, r, a = source[4 * i:4 * i + 4]
            if background and (r, g, b, a) == (255, 255, 255, 255):
                r, g, b = 221, 215, 207
            elif background and (r, g, b, a) == (202, 203, 214, 255):
                r, g, b = 197, 189, 185
            if 0 < a < 255:
                continue
            points.append((CLIENT_X + (48 - width) // 2 + i % width, CLIENT_Y + ICON_TOP + i // width))
            colors.append((r, g, b) if a else (24, 37, 50))
        assert len(set(colors)) > 1
        return points, tuple(colors)

    open_viewer()
    pixels('ICONS32 opens and renders the shared sheet', *icon_pixels(32, False))
    ui.key('tab')
    pixels('Tab shows native ICONS18', *icon_pixels(18, False))
    ui.key('tab')
    pixels('ICONS18W uses the native work colors', *icon_pixels(18, True))
    ui.click(CLIENT_X + 3 * 192 + 70, CLIENT_Y + 18)
    ui.move(970, 700)
    checkbox = (assets / 'checkbox.bgr').read_bytes()
    points = [(CLIENT_X + (768 - 13) // 2 + i % 13, CLIENT_Y + 270 + i // 13)
              for i in range(13 * 13)]
    expected = tuple(tuple(checkbox[i:i + 3][::-1]) for i in range(0, len(checkbox), 3))
    pixels('mouse selects the 24-bit shared checkbox', points, expected)
    ui.key('esc')

    open_viewer()
    pixels('shared resources remain available after the viewer closes', *icon_pixels(32, False))
    print('PASS: Shared resources menu and four data tabs, with reuse after closing the viewer')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('artifact_dir', type=Path)
    check(parser.parse_args().artifact_dir)
