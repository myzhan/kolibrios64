#!/usr/bin/env python3
"""Exercise Color Table on a running native desktop with the default skin."""
import argparse
from pathlib import Path
import runpy

ui = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
font = (ui['ROOT'] / 'kernel/desktop/assets/classic-font.raw').read_bytes()


def check(work):
    guest = ui['Desktop'](work)
    guest.click(32, 754)
    guest.click(100, 699)
    for key in 'personal':
        guest.key(key)
    guest.key('ret')

    def label(value, x, y, bg=0xddd7cf, fg=0):
        points = [(200+x+n*6+i, 224+y+j) for n in range(len(value)) for j in range(9) for i in range(6)]
        colors = tuple(tuple((fg if i<5 and font[ord(c)*9+j] & (1 << i) else bg).to_bytes(3, 'big'))
                       for c in value for j in range(9) for i in range(6))
        guest.wait(value, lambda frame: ui['pixels'](frame, points) == colors, timeout=8)

    def title(value):
        label(value, 133 - 3*len(value), 13, 0xf2efec)

    title('WINDOW')
    label('Body:', 16, 218)
    label('#00DDD7CF', 164, 218)
    guest.click(249, 241)
    title('BUTTON')
    label('Face (Activate):', 16, 98)
    label('#007887A6', 164, 98)
    guest.key('right')
    title('ELEMENT')
    label('Select:', 16, 218)
    guest.key('right')
    title('SUPPORT')
    label('3D Light:', 16, 218)
    label('#00F2EFEC', 164, 218)
    guest.click(352, 444)
    guest.move(510, 510)
    label('#00F2EFEC', 164, 218, 0x7887a6, 0xfefefe)
    guest.key('right')
    title('WINDOW')
    guest.click(220, 241)
    title('SUPPORT')
    guest.key('left')
    title('ELEMENT')
    guest.key('esc')
    guest.click(32, 754)
    guest.click(100, 699)
    for key in 'clipview':
        guest.key(key)
    guest.key('ret')
    runtime = ui['runtime']
    expected = runtime['glyph_line']('#00F2EFEC', bytes.fromhex('e9edf2'), bytes.fromhex('182532'))
    # Run may start the viewer in either the primary or cascaded slot.
    starts = [3 * (y * 1024 + x) for x, y in ((424, 278), (552, 398))]
    width = 9 * 8 * 3
    guest.wait('verbatim DTP value in Clipboard Viewer', lambda frame: any(all(
        frame[start+y*3072:start+y*3072+width] == expected[y*width:(y+1)*width] for y in range(16))
        for start in starts), timeout=8)
    guest.key('esc')
    print('PASS Color Table: four DTP pages, native colors, row copy, arrow buttons and wraparound')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('guest', type=Path)
    check(parser.parse_args().guest)
