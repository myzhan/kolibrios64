#!/usr/bin/env python3
"""Drive the native Notify 3 command and inspect the composited cards."""
import argparse
from pathlib import Path
import runpy
import time

helpers = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
classic_font = (helpers['ROOT'] / 'kernel/desktop/assets/classic-font.raw').read_bytes()


def check(art):
    ui = helpers['Desktop'](art)

    def type_command(command):
        keys = {'@': 'shift-2', '_': 'shift-minus', '/': 'slash', ' ': 'spc', '-': 'minus',
                '"': 'shift-apostrophe', "'": 'apostrophe', '\\': 'backslash'}
        for char in command:
            ui.key(keys.get(char, 'shift-' + char.lower() if char.isupper() else char))
        ui.key('ret')

    def launch(command):
        ui.click(32, 754)
        ui.click(100, 699)
        type_command(command)
        ui.move(970, 701)

    def text(frame, value, x, y, ink):
        points = [(x+i*6+col, y+row) for i in range(len(value))
                  for row in range(9) for col in range(5)]
        expected = tuple(ink if classic_font[ord(char)*9+row] & (1 << col) else (34,)*3
                         for char in value for row in range(9) for col in range(5))
        return helpers['pixels'](frame, points) == expected

    corners = [(990, 24), (990, 96), (990, 144)]
    background = ui.wait('desktop behind the notifications',
                         lambda frame: helpers['pixels'](frame, corners))
    launch('/sys/@notify "Title\\nBody" -dtcp40I')
    ui.wait('original path, title, second line and 40 percent fill', lambda frame:
            text(frame, 'Title', 850, 27, (255,)*3) and
            text(frame, 'Body', 850, 39, (208,)*3) and
            helpers['pixels'](frame, [(909, 61), (910, 61)]) == ((170,)*3, (85,)*3))
    ui.click(*corners[0])
    launch("@notify 'Second' -d")
    ui.wait('click ignored and separate card placed below the first', lambda frame:
            text(frame, 'Title', 850, 27, (255,)*3) and text(frame, 'Second', 850, 99, (208,)*3))

    launch("@notify -u 1 '' -p20")
    ui.wait('rejected empty replacement keeps both cards', lambda frame:
            text(frame, 'Title', 850, 27, (255,)*3) and text(frame, 'Second', 850, 99, (208,)*3))

    launch("@notify -u 1 'Updated\\nLine\\nFinal' -dtp80I")
    ui.wait('another process updates text, grows card without overlap and advances progress', lambda frame:
            helpers['pixels'](frame, corners[:1]) == background[:1] and
            text(frame, 'Second', 850, 99, (208,)*3) and
            text(frame, 'Updated', 850, 147, (255,)*3) and
            text(frame, 'Final', 850, 171, (208,)*3) and
            helpers['pixels'](frame, [(969, 193), (970, 193)]) == ((170,)*3, (85,)*3))

    launch('@notify -x 2')
    ui.wait('another process closes selected card only', lambda frame:
            helpers['pixels'](frame, corners[:2]) == background[:2] and
            text(frame, 'Updated', 850, 147, (255,)*3))
    ui.click(*corners[2])
    ui.move(970, 701)
    ui.wait('updated card dismisses on click', lambda frame:
            helpers['pixels'](frame, corners) == background)
    launch('@notify Plain text')
    ui.wait('unquoted notification with no flags', lambda frame: text(frame, 'Plain text', 850, 27, (208,)*3))
    ui.wait('ordinary notification expires', lambda frame:
            helpers['pixels'](frame, corners) == background, timeout=15)

    def terminal_line(frame, value):
        glyphs = helpers['runtime']['glyph_line'](value, bytes.fromhex('e9edf2'), bytes.fromhex('10171f'))
        width = len(value)*8*3
        for line in range(17):
            offset = 3*(1024*(234+16*line)+204)
            if all(frame[offset+y*3072:offset+y*3072+width] == glyphs[y*width:(y+1)*width]
                   for y in range(16)):
                return True
        return False

    ui.click(854, 160)
    ui.click(854, 160)
    ui.wait('Shell prompt', lambda frame: terminal_line(frame, '0:/> '))
    type_command('@notify "Shell notice" -d')
    ui.wait('Shell reports the new handle', lambda frame:
            terminal_line(frame, 'Notification ID: 4') and text(frame, 'Shell notice', 850, 27, (208,)*3))
    type_command('@notify -x 4')
    ui.wait('Shell closes its notification by the reported ID', lambda frame:
            terminal_line(frame, 'Exit status: 0') and helpers['pixels'](frame, corners) == background)
    type_command('@notify "Longer\\nNotice"')
    ui.wait('two-line notice from Shell', lambda frame: text(frame, 'Notice', 850, 39, (208,)*3))
    one_line_deadline = time.monotonic() + 7
    ui.wait('two-line notice outlives the single-line timeout', lambda frame:
            time.monotonic() >= one_line_deadline and text(frame, 'Notice', 850, 39, (208,)*3), timeout=9)
    ui.wait('longer notice still expires', lambda frame:
            helpers['pixels'](frame, corners) == background, timeout=12)
    key_icons = (helpers['ROOT'] / 'kernel/desktop/assets/notify-icons.bgrx').read_bytes()
    marquee = 'Hello, World!!! It is a marquee!    '
    width = len(marquee)*6
    left = 1000-width

    def controller(frame, counts):
        for count in counts:
            if not text(frame, f'Will close after {count} seconds', left, 39, (208,)*3):
                continue
            # The original client changes text five times per second.
            # Every fifth step also toggles the title and advances the icon.
            elapsed = 9-count
            ink = (255,)*3 if elapsed % 2 else (208,)*3
            window = (marquee * 3)[elapsed*5:]
            if not any(text(frame, window[i:i+len(marquee)], left, 27, ink) for i in range(5)):
                return False
            icon_index = (5+elapsed) % 11
            expected = tuple(tuple(key_icons[p:p+3][::-1]) for p in
                             range(icon_index*24*24*4, (icon_index+1)*24*24*4, 4))
            if helpers['pixels'](frame, [(left-36+x, 18+y) for y in range(24) for x in range(24)]) != expected:
                return False
            edge = left+width*count//9
            return helpers['pixels'](frame, [(edge-1, 61), (edge, 61)]) == ((170,)*3, (85,)*3)
        return False

    launch('test_ctrl')
    ui.wait('controller progress and highlighted title', lambda f: controller(f, (8, 6)), timeout=7)
    ui.wait('controller icon wrap and ordinary title', lambda f: controller(f, (3, 1)), timeout=10)
    ui.wait('controller closes its pinned card', lambda f: helpers['pixels'](f, corners) == background,
            timeout=8)
    print('PASS: Notify 3 commands, stacking, timeout and named controller marquee')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    check(parser.parse_args().art)
