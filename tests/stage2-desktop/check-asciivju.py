#!/usr/bin/env python3
"""Launch the original ASCII View entry and check native CP866 rendering."""
import argparse
from pathlib import Path
import runpy

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
ROOT = h['ROOT']
FONT_DIR = ROOT / 'user/charsets/fonts'
CLIENT_X = 200
CLIENT_Y = 248
PAPER = b'\xaa\xaa\xaa'
CELL = b'\xff\xff\xff'
BUTTON = b'\xcc\xcc\xcc'
FOCUS = b'\x00\x80\xff'
INK = b'\x00\x00\x00'


def large_index(value):
    if value == 20:
        return 0xb6
    if 0xb0 <= value < 0xe0 or value >= 0xf8:
        return ord('_')
    return ord(bytes([value]).decode('cp866'))


def check(art):
    d = h['Desktop'](art)
    small = (FONT_DIR / 'cp866-6x9.raw').read_bytes()
    large = (FONT_DIR / 'Unicode-8x16.raw').read_bytes()

    def pixels(frame, x, y, width, height):
        x += CLIENT_X
        y += CLIENT_Y
        return b''.join(frame[(row * 1024 + x) * 3:(row * 1024 + x + width) * 3]
                        for row in range(y, y + height))

    def label(frame, x, text, background=PAPER):
        expected = b''.join(
            INK if small[code * 9 + row] & (1 << col) else background
            for row in range(9) for code in text.encode('ascii') for col in range(6))
        return pixels(frame, x, 282, len(text) * 6, 9) == expected

    def glyph(frame, value, big):
        col, row = value % 16, (value % 128) // 16
        width, height = (8, 16) if big else (6, 9)
        font = large if big else small
        index = large_index(value) if big else value
        expected = b''.join(
            INK if font[index * height + line] & (1 << bit) else CELL
            for line in range(height) for bit in range(width))
        return pixels(frame, 11 + col * 34, 9 + row * 34, width, height) == expected

    def selection(value, big=False):
        col, row = value % 16, (value % 128) // 16

        def shown(frame):
            return (pixels(frame, 2 + 34 * col, 2 + 34 * row, 1, 1) == FOCUS
                    and label(frame, 339, f'{value:03}')
                    and label(frame, 508, f'{value:02X}')
                    and glyph(frame, value, big))
        return shown

    d.click(237, 94)
    d.click(237, 94)
    d.wait('APP+ prompt', lambda f: h['pixels'](f, [(257, 344), (257, 381)]) ==
           ((181, 215, 241), (216, 216, 216)))
    d.key('tab')
    d.key('ret')
    icons = ROOT / 'user/syspanel'
    index = (icons / 'games.inc').read_text().split('icon_offsets:\n')[1].splitlines()
    offset = int(index[46].split()[1]) * 4096
    tile = (icons / 'gameicons.bgrx').read_bytes()[offset:offset + 4096]
    zsea = b''.join(tile[i:i + 3][::-1] for i in range(0, len(tile), 4))
    d.wait('APP+ panel', lambda f: pixels(f, 162 - CLIENT_X, 282 - CLIENT_Y, 32, 32) == zsea)
    # FTP Client and CD Tray follow ASCII View in the stock catalog.
    d.key('end')
    d.key('left')
    d.key('left')
    d.key('ret')
    d.move(810, 565)
    d.wait('ASCII View in APP+', lambda f: selection(0)(f) and glyph(f, 65, False)
           and label(f, 10, '000-127', BUTTON) and label(f, 130, 'Font1 6x9', BUTTON))
    d.key('left')
    d.key('up')
    d.wait('left and up wrap inside page', selection(127))
    d.key('down')
    d.key('right')
    d.wait('down and right wrap inside page', selection(0))
    d.key('tab')
    d.wait('upper CP866 page', lambda f: selection(128)(f) and label(f, 10, '128-255', BUTTON))
    d.click(CLIENT_X + 112, CLIENT_Y + 80)
    d.click(CLIENT_X + 132, CLIENT_Y + 79)
    d.move(810, 565)
    d.wait('mouse selection ignores grid gap', selection(0xa3))
    d.click(CLIENT_X + 170, CLIENT_Y + 284)
    d.move(810, 565)
    d.wait('large CP866 glyph', lambda f: selection(0xa3, True)(f)
           and label(f, 130, 'Font2 8x14', BUTTON))
    d.click(CLIENT_X + 20, CLIENT_Y + 284)
    d.move(810, 565)
    d.wait('mouse page toggle preserves cell and font', selection(0x23, True))
    d.key('tab')
    d.click(CLIENT_X + 12, CLIENT_Y + 114)
    d.move(810, 565)
    d.wait('large font substitutes for box drawing', selection(0xb0, True))
    d.key('esc')
    d.wait('close ASCII View', lambda f: not selection(0xb0, True)(f))
    print('PASS: APP+ ASCII View, both CP866 fonts and pages, key wrapping, mouse selection and code readouts')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('artifact_dir', type=Path)
    check(parser.parse_args().artifact_dir.resolve())
