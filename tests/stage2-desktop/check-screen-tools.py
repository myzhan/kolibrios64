#!/usr/bin/env python3
"""Exercise compact native windows, KRuler and Mousepos on a FAT32 desktop."""

import argparse
from pathlib import Path
import runpy
import time

HERE = Path(__file__).resolve().parent
hardware = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
runtime = hardware['runtime']
monitor = runtime['monitor']
crop = hardware['crop']
glyph_line = runtime['glyph_line']
YELLOW = bytes.fromhex('fef977')
BLACK = bytes(3)
PANEL = bytes.fromhex('182532')
NUMBER = bytes.fromhex('ade8f4')
CLOSE_BUTTON = bytes.fromhex('d4d4d4')  # inactive Shkvorka, second row


def check(art, bin_dir, disk):
    art.mkdir(parents=True, exist_ok=True)
    serial = art / 'serial.log'
    serial.unlink(missing_ok=True)
    mouse_x, mouse_y = 517, 387

    def send(command):
        reply = monitor(art, command)
        if 'invalid parameter' in reply.lower():
            raise ValueError(reply)
        time.sleep(0.10)

    def move(x, y):
        nonlocal mouse_x, mouse_y
        while (mouse_x, mouse_y) != (x, y):
            dx = min(127, max(-127, x - mouse_x))
            dy = min(127, max(-127, y - mouse_y))
            send(f'mouse_move {dx} {dy}')
            mouse_x += dx
            mouse_y += dy

    def click(x, y):
        move(x, y)
        send('mouse_button 1')
        send('mouse_button 0')

    def launch(name):
        click(32, 754)
        click(100, 699)
        for key in (*name, 'ret'):
            send(f'sendkey {key} 30')

    def wait(name, predicate):
        hardware['wait_frame'](art, name, predicate)

    def ruler(image, x, y):
        return (crop(image, x + 5, y, 1, 31) == BLACK * 31
                and crop(image, x + 5, y + 31, 1, 1) == YELLOW
                and crop(image, x + 10, y, 1, 21) == BLACK * 21
                and crop(image, x + 10, y + 21, 1, 1) == YELLOW
                and crop(image, x + 359, y + 43, 1, 1) == YELLOW
                and crop(image, x + 360, y + 43, 1, 1) != YELLOW)

    def number(image, y, value):
        text = str(value)
        return crop(image, 220, y, (len(text) + 1) * 8, 16) == (
            glyph_line(text + ' ', NUMBER, PANEL))

    def coordinates(image, screen, local):
        return all(number(image, y, value)
                   for y, value in zip((137, 161, 227, 251), (*screen, *local)))

    def color(image, rgb):
        label = '#' + rgb.hex().upper()
        return (crop(image, 113, 299, 16, 16) == rgb * 256
                and crop(image, 137, 299, 56, 16) == glyph_line(label, NUMBER, PANEL))

    def pid(image):
        return next((value for value in range(16) if number(image, 194, value)), None)

    with hardware['machine'](art, bin_dir, disk, serial=f'file:{serial}'):
        limit = time.monotonic() + 30
        while time.monotonic() < limit:
            if serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes():
                break
            time.sleep(0.15)
        else:
            raise ValueError('guest did not reach the desktop')

        launch('mousepos')
        move(700, 180)
        wait('mouse-desktop', lambda image: coordinates(image, (700, 180), (700, 180))
             and pid(image) == 0)
        move(177, 131)
        wait('mouse-self', lambda image: coordinates(image, (177, 131), (77, 31))
             and pid(image) not in (0, None))
        self_pid = pid(hardware['capture'](art, name='mouse-self-pid.ppm'))

        # Moving the sample across the left frame edge must change its
        # owner without moving the cursor. Space resumes live tracking.
        move(100, 131)
        wait('mouse-own-edge', lambda image: coordinates(image, (100, 131), (0, 31))
             and pid(image) == self_pid and not number(image, 275, 0) and color(image, PANEL))
        send('sendkey left 30')
        wait('inspect-desktop', lambda image: coordinates(image, (99, 131), (99, 131))
             and pid(image) == 0 and number(image, 275, 0)
             and color(image, crop(image, 99, 131, 1, 1)))
        move(700, 180)
        send('sendkey right 30')
        wait('inspect-window', lambda image: coordinates(image, (100, 131), (0, 31))
             and pid(image) == self_pid and color(image, PANEL))
        send('sendkey spc 30')
        wait('follow-pointer', lambda image: coordinates(image, (700, 180), (700, 180))
             and pid(image) == 0 and number(image, 275, 0))

        launch('kruler')
        move(248, 103)
        wait('ruler-overlap', lambda image: ruler(image, 10, 64)
             and crop(image, 280, 101, 1, 1) == CLOSE_BUTTON
             and coordinates(image, (248, 103), (148, 3)) and pid(image) == self_pid)
        move(310, 103)
        wait('ruler-owner', lambda image: coordinates(image, (310, 103), (300, 63))
             and pid(image) not in (0, None, self_pid) and color(image, YELLOW))
        print('PASS: native compact apps show the original ruler ticks, remain on top, and report live pointer ownership')

        move(40, 52)
        send('mouse_button 1')
        move(80, 72)
        send('mouse_button 0')
        move(700, 180)
        wait('ruler-moved', lambda image: ruler(image, 50, 84)
             and crop(image, 15, 70, 1, 1) != YELLOW)

        click(374, 70)
        move(700, 180)
        # The 360x44 client fits a 1024x716 work area as 1024x125, centered at y=319.
        # The expanded Mousepos remains above the maximized ruler at x=110.
        wait('ruler-max', lambda image: crop(image, 110, 318, 1, 1) == PANEL
             and crop(image, 450, 318, 1, 1) == BLACK
             and crop(image, 450, 319, 1, 1) == YELLOW
             and crop(image, 450, 443, 1, 1) == YELLOW
             and crop(image, 450, 444, 1, 1) == BLACK)
        click(988, 12)
        move(700, 180)
        wait('ruler-restored', lambda image: ruler(image, 50, 84))
        click(350, 70)
        move(310, 100)
        wait('ruler-minimized', lambda image: coordinates(image, (310, 100), (310, 100))
             and pid(image) == 0 and crop(image, 310, 100, 1, 1) != YELLOW)
        print('PASS: compact ruler drags, maximizes with its aspect ratio, restores, and releases pointer ownership when minimized')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    parser.add_argument('--bin-dir', type=Path, required=True)
    parser.add_argument('--disk', type=Path, required=True)
    args = parser.parse_args()
    try:
        check(args.art_dir.resolve(), args.bin_dir.resolve(), args.disk.resolve())
    except (OSError, ValueError) as error:
        parser.exit(1, f'FAIL: {error}\n')
