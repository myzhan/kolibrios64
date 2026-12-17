#!/usr/bin/env python3
"""Check the classic desktop, real launcher paths, and native text editing."""

import argparse
from pathlib import Path
import runpy
import struct
import time
import zlib

REPO = Path(__file__).resolve().parents[2]
runtime = runpy.run_path(str(REPO / 'tests/stage2-desktop/check-runtime.py'))
native = runpy.run_path(str(REPO / 'tests/stage2-desktop/check-native.py'))
monitor = runtime['monitor']
crop = runtime['crop']
BACK = b'\x18\x25\x32'
TEXT = b'\xe9\xed\xf2'
TITLE = b'\xad\xe8\xf4'
PANEL = b'\x26\x3b\x4c'
SELECTED = b'\x36\x56\x72'


def check_stock_runs(asset):
    assets = REPO / 'kernel/desktop/assets'
    frame = bytearray((assets / 'wallpaper.bgrx').read_bytes())
    runs = (assets / 'classic-stock.runs').read_bytes()
    stride = 1024 * 4
    offset = 0
    while offset + 4 <= len(runs):
        count, y = struct.unpack_from('<HH', runs, offset)
        offset += 4
        if not count:
            if y or offset != len(runs):
                raise ValueError('invalid stock span terminator')
            break
        if offset + 4 + count * 4 > len(runs):
            raise ValueError('truncated stock span')
        x, = struct.unpack_from('<I', runs, offset)
        offset += 4
        if y >= 740 or x % 4 or x + count * 4 > stride:
            raise ValueError('stock span outside desktop')
        pos = y * stride + x
        frame[pos:pos + count * 4] = runs[offset:offset + count * 4]
        offset += count * 4
    else:
        raise ValueError('missing stock span terminator')
    frame[740 * stride:] = asset[740 * stride:]
    if frame != asset:
        raise ValueError('reconstructed desktop differs from stock frame')


def check(art, disk):
    asset = (REPO / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    check_stock_runs(asset)
    # The display reaches its final resolution before the first desktop repaint.
    deadline = time.monotonic() + 30
    while True:
        try:
            frame = runtime['logical_capture'](art, 'classic-boot.ppm')
            for x, y in ((10, 200), (460, 300), (855, 30), (28, 34), (16, 747), (400, 752)):
                i = (1024 * y + x) * 4
                if crop(frame, x, y, 1, 1) != asset[i:i+3][::-1]:
                    raise ValueError(f'classic desktop asset differs at {x},{y}')
            break
        except (OSError, ValueError):
            if time.monotonic() >= deadline:
                raise
            time.sleep(.2)
    # Reference CRCs of original icon.ini entries composited on T_Home.png.
    for x,y,crc in ((906,614,0x88d8606e),(974,682,0xe2e55dfb),(906,682,0xc7cb0ab8),
                    (974,614,0x0b17ec56),(838,682,0xc445ff56),(974,546,0x6d3a95de),
                    (18,614,0x8a1a4e52),(18,682,0xfc3bb3bd),(86,682,0x359bb94b),
                    (86,614,0xebfaf372),(906,546,0xe457bec5),(154,682,0x6a7ec791),
                    (154,614,0xd047064b),(838,614,0x315eed7b)):
        if zlib.crc32(crop(frame,x,y,32,32)) != crc:
            raise ValueError(f'original game icon differs at {x},{y}')
    print('PASS: boot wallpaper, desktop icons and bottom taskbar match the classic assets')

    mouse_x, mouse_y = 517, 387

    def move(x, y):
        nonlocal mouse_x, mouse_y
        while (mouse_x, mouse_y) != (x, y):
            dx = min(127, max(-127, x - mouse_x))
            dy = min(127, max(-127, y - mouse_y))
            monitor(art, f'mouse_move {dx} {dy}')
            mouse_x += dx
            mouse_y += dy
            time.sleep(.06)

    def click(x, y, delay=.16):
        move(x, y)
        for state in (1, 0):
            monitor(art, f'mouse_button {state}')
            time.sleep(delay)

    def keys(*names):
        for name in names:
            monitor(art, f'sendkey {name} 30')
            time.sleep(.14)

    def text_at(name, x, y, text, fg=TITLE, bg=BACK, height=16):
        expected = runtime['glyph_line'](text, fg, bg)[:len(text) * 8 * height * 3]
        deadline = time.monotonic() + 10
        while time.monotonic() < deadline:
            frame = runtime['logical_capture'](art, f'classic-{name}.ppm')
            if crop(frame, x, y, len(text) * 8, height) == expected:
                return
            time.sleep(.15)
        raise ValueError(f'{name}: text {text!r} did not show at {x},{y}')

    click(32, 754)
    runtime['logical_capture'](art, 'classic-menu.ppm')
    click(100, 699)                    # Run
    text_at('run', 214, 252, 'Open a program')
    keys(*'missing', 'ret')
    text_at('run-error', 214, 370, 'Could not open or start this program.')
    keys('f1', 'left')
    text_at('run-error-after-unused-keys', 214, 370, 'Could not open or start this program.')
    keys('end')
    keys(*(['backspace'] * 7), *'calendar', 'ret')
    text_at('calendar', 344, 362, 'February')
    keys('esc')

    click(34, 92, .10)
    click(34, 92, .10)
    text_at('tinypad', 204, 234, 'Untitled')
    keys('a', 'b', 'c', 'ret', 'd', 'e', 'f', 'left', 'x')
    text_at('tinypad-edited', 206, 285, 'dexf', TEXT, PANEL, height=14)
    keys('f2', *'note', 'dot', *'txt', 'ret')
    text_at('tinypad-saved', 204, 499, 'Saved.')
    volume = native['Fat32'](disk.read_bytes())
    if volume.read('/NOTE.TXT') != b'abc\ndexf':
        raise ValueError('Tinypad did not persist the edited text')
    keys('esc')
    click(34, 92, .10)
    click(34, 92, .10)
    text_at('tinypad-reopened', 204, 234, 'Untitled')
    keys('f3', *'note', 'dot', *'txt', 'ret')
    text_at('tinypad-loaded', 206, 285, 'dexf', TEXT, PANEL)
    print('PASS: menu Run, launch error, application start, Tinypad shortcut, edit, save and reopen')

    keys('ctrl-home', 'shift-end', 'ctrl-c', 'ctrl-end', 'ret', 'ctrl-v')
    text_at('paste', 206, 301, 'abc', TEXT, PANEL, height=14)
    keys('ctrl-home', 'ctrl-f', 'shift-a', 'shift-b', 'shift-c', 'ret')
    text_at('find-first', 206, 269, 'abc', TEXT, SELECTED, height=14)
    keys('f5')
    text_at('find-next', 206, 301, 'abc', TEXT, SELECTED, height=14)
    keys('f5')
    text_at('find-wrap', 206, 269, 'abc', TEXT, SELECTED, height=14)
    keys('ctrl-h', *'abc', 'ret', 'z', 'ret')
    text_at('replace-next', 206, 301, 'z', TEXT, PANEL, height=14)

    # Reverse drag over the last two characters of the second line.
    move(238, 286)
    monitor(art, 'mouse_button 1')
    time.sleep(.16)
    move(222, 286)
    time.sleep(.16)
    monitor(art, 'mouse_button 0')
    time.sleep(.16)
    move(880, 550)
    text_at('mouse-selection', 222, 285, 'xf', TEXT, SELECTED, height=14)
    keys('ctrl-x')
    text_at('cut', 206, 285, 'de ', TEXT, PANEL, height=14)
    keys('ctrl-v', 'ctrl-s')
    text_at('cut-paste-saved', 204, 499, 'Saved.')
    assert native['Fat32'](disk.read_bytes()).read('/NOTE.TXT') == b'abc\ndexf\nz'

    # Cut and restore a selection spanning several clipboard pages.
    keys('ctrl-o', 'slash', *'example', 'dot', *'asm', 'ret', 'ctrl-a', 'ctrl-x')
    text_at('large-cut', 222, 285, '        ', TEXT, PANEL, height=14)
    keys('ctrl-v')
    keys('f4', 'slash', *'kept', 'dot', *'asm', 'ret')
    text_at('large-paste-save', 204, 499, 'Saved.')
    volume = native['Fat32'](disk.read_bytes())
    original = volume.read('/EXAMPLE.ASM').replace(b'\r\n', b'\n').replace(b'\r', b'\n')
    assert len(original) > 4096 and volume.read('/KEPT.ASM') == original
    print('PASS: Tinypad keyboard/mouse selection, cut and paste, case-insensitive search, wrap, replace and multi-page cut/paste')

    keys('esc')
    click(238, 160, .10)
    click(238, 160, .10)
    launcher = runpy.run_path(str(Path(__file__).with_name('check-netsurf-launcher.py')))
    deadline = time.monotonic()+10
    while time.monotonic() < deadline:
        image = runtime['logical_capture'](art, 'classic-netsurf.ppm')
        if launcher['notice'](runtime['parse_ppm'](image)[2], launcher['MISSING']):
            break
        time.sleep(.1)
    else:
        raise ValueError('NetSurf launcher did not report the missing native package')
    print('PASS: NetSurf launcher reports a missing native package')


if __name__ == '__main__':
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('art_dir', type=Path)
    ap.add_argument('disk', type=Path)
    opts = ap.parse_args()
    try:
        check(opts.art_dir.resolve(), opts.disk.resolve())
    except (OSError, ValueError, native['Fat32Error']) as error:
        ap.exit(1, f'FAIL: {error}\n')
