#!/usr/bin/env python3
"""Check Palitra's native controls and the pixels of all four desktop fills."""

import argparse
from pathlib import Path
import runpy
import struct
import time

runtime = runpy.run_path(str(Path(__file__).with_name('check-runtime.py')))
monitor = runtime['monitor']
glyph_line = runtime['glyph_line']
SOURCE = Path(__file__).resolve().parents[2]
fat32 = runpy.run_path(str(SOURCE / 'tests/stage2-fs/fat32_model.py'))
RED = bytes.fromhex('ff0000')
BLUE = bytes.fromhex('0000ff')
GREEN = bytes.fromhex('00ff00')
WHITE = bytes.fromhex('ffffff')
BLACK = bytes(3)


def opaque_shortcut():
    overlay = (SOURCE / 'kernel/desktop/assets/classic-overlay.runs').read_bytes()
    start, length = struct.unpack_from('<II', overlay)
    for index in range(length):
        blue, green, red, alpha = overlay[8 + index * 4:12 + index * 4]
        if alpha == 255:
            y, x = divmod(start + index, 1024)
            return x, y, bytes((red, green, blue))
    raise ValueError('the first shortcut span has no opaque pixel')


def check(art, read_only=False):
    mouse_x, mouse_y = 517, 387

    def wait(label, probe):
        deadline = time.monotonic() + 20
        while time.monotonic() < deadline:
            if probe():
                return
            time.sleep(0.10)
        raise ValueError(f'missing expected output in {label}')

    def shot(label):
        _, _, rgb = runtime['parse_ppm'](runtime['logical_capture'](art, f'palitra-{label}.ppm'))
        return rgb

    def pixel(image, x, y):
        start = (y * 1024 + x) * 3
        return image[start:start + 3]

    def frame(label, probe):
        wait(label, lambda: probe(shot(label)))

    def move(x, y):
        nonlocal mouse_x, mouse_y
        while (mouse_x, mouse_y) != (x, y):
            dx = min(127, max(-127, x - mouse_x))
            dy = min(127, max(-127, y - mouse_y))
            monitor(art, f'mouse_move {dx} {dy}')
            time.sleep(0.045)
            mouse_x += dx
            mouse_y += dy

    def click(x, y, button=1):
        move(x, y)
        monitor(art, f'mouse_button {button}')
        time.sleep(0.12)
        monitor(art, 'mouse_button 0')
        time.sleep(0.12)

    def run(arguments):
        click(32, 754)
        click(100, 699)
        for char in 'palitra ' + arguments:
            key = char.lower() if char != ' ' else 'spc'
            monitor(art, f'sendkey {key} 25')
            time.sleep(0.075)
        monitor(art, 'sendkey ret 30')
        time.sleep(0.15)

    def hex_value(image, text):
        expected = glyph_line(text, BLACK, WHITE)
        visible = b''.join(pixel(image, x, y)
                           for y in range(236, 252) for x in range(292, 356))
        return visible == expected

    serial = art / 'serial.log'
    wait('boot', lambda: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
    wait('scanout', lambda: runtime['parse_ppm'](
        runtime['capture'](art, name='palitra-scanout.ppm'))[:2] == (2048, 1536))

    baseline = shot('initial')
    icon_x, icon_y, icon_pixel = opaque_shortcut()
    tray_pixel = pixel(baseline, 65, 744)
    sampled = pixel(baseline, 850, 500)

    if read_only:
        run('N 00FF0000 000000FF')
        frame('readonly-window', lambda image: hex_value(image, '00FF0000'))
        click(410, 458)
        error = glyph_line('Fill/save', bytes.fromhex('922222'), bytes.fromhex('ddd7cf'))
        frame('readonly-fill', lambda image: pixel(image, 0, 0) == RED
              and pixel(image, 1023, 0) == BLUE and b''.join(pixel(image, x, y)
              for y in range(481, 497) for x in range(258, 330)) == error)
        print('PASS: failed read-only save leaves the live backdrop applied and reports an error')
        return

    click(32, 754)
    click(100, 410)
    click(300, 698)
    frame('menu-launch', lambda image: hex_value(image, '00000000'))
    click(384, 242)
    move(720, 300)
    frame('palette-cell', lambda image: hex_value(image, '00FFFFBF'))
    click(600, 236)
    click(384, 242)
    move(720, 300)
    frame('next-scheme', lambda image: hex_value(image, '00FFFFDF'))
    click(397, 231, button=2)
    move(720, 300)
    frame('secondary', lambda image: pixel(image, 282, 250) == bytes.fromhex('ffdeff'))
    click(344, 307)
    move(720, 300)
    frame('alpha-slider', lambda image: hex_value(image, 'BFFFFFDF'))
    click(270, 235)
    move(720, 300)
    frame('swapped', lambda image: hex_value(image, '00FFDEFF'))
    for index, color in enumerate(('fefefe', 'fffefe', 'fefffe', 'fefeff', 'ffffbf'), 2):
        click(600, 236)
        click(384, 242)
        move(720, 300)
        frame(f'scheme-{index % 6}', lambda image: hex_value(image, '00' + color.upper()))
    click(600, 271)
    move(850, 500)
    frame('picker', lambda image: pixel(image, 476, 324) == sampled)
    click(850, 500)
    move(720, 300)
    frame('picked', lambda image: hex_value(image, '00' + sampled.hex().upper()))
    print('PASS: six-scheme palette, both color slots, RGBA slider, swap and cursor-free picker')

    click(616, 201)
    run('D')
    title = glyph_line('Hidden', WHITE, bytes.fromhex('34465a'))
    frame('dialog-title', lambda image: b''.join(pixel(image, x, y)
          for y in range(194, 210) for x in range(258, 306)) == title
          and hex_value(image, '00000000'))
    click(616, 201)
    run('N 00FF0000 000000FF')
    frame('normal-arguments', lambda image: hex_value(image, '00FF0000')
          and pixel(image, 282, 250) == BLUE)

    def chrome_intact(image):
        return pixel(image, icon_x, icon_y) == icon_pixel and pixel(image, 65, 744) == tray_pixel

    click(410, 458)
    frame('gradient', lambda image: chrome_intact(image)
          and pixel(image, 0, 0) == RED and pixel(image, 1023, 0) == BLUE
          and pixel(image, 512, 0) == bytes.fromhex('7f007f'))

    click(410, 489)
    frame('checkers', lambda image: chrome_intact(image)
          and [pixel(image, x, y) for x, y in ((0, 0), (8, 0), (0, 8), (8, 8))]
          == [RED, BLUE, BLUE, RED])

    def noisy(image, channel):
        row = [pixel(image, x, 0) for x in range(32)]
        if len(set(row)) < 5 or not chrome_intact(image):
            return False
        for x, rgb in enumerate(row):
            delta = rgb[(channel + 1) % 3]
            if delta not in (*range(9), *range(249, 256)):
                return False
            expected = [delta] * 3
            expected[channel] = (delta + 255) % 256
            if rgb != bytes(expected) or pixel(image, x + 256, 0) != rgb:
                return False
        return True

    click(500, 458)
    frame('noise', lambda image: noisy(image, 0))
    click(500, 489)
    frame('silk', lambda image: chrome_intact(image) and
          [pixel(image, x, 0) for x in (0, 64, 127, 256)]
          == [RED, bytes.fromhex('7f007f'), bytes.fromhex('0100fd'), RED])
    print('PASS: gradient, checkers, noise and silk replace the wallpaper while preserving shortcuts and taskbar')

    click(616, 201)
    run('H 0000FF00 00FFFFFF')
    frame('hidden-gradient', lambda image: chrome_intact(image)
          and pixel(image, 0, 0) == GREEN and pixel(image, 1023, 0) == WHITE
          and pixel(image, 250, 190) != bytes.fromhex('34465a'))
    run('B 0000FF00')
    frame('hidden-noise', lambda image: noisy(image, 1)
          and pixel(image, 250, 190) != bytes.fromhex('34465a'))
    print('PASS: normal, dialog, hidden gradient, and hidden noise command-line modes')


def check_boot_background(art, disk, reference):
    if disk is None:
        base = (SOURCE / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
        expected = bytes(channel for x in range(64)
                         for channel in base[x * 4:x * 4 + 3][::-1])
    else:
        volume = fat32['Fat32'](disk.read_bytes())
        data = volume.read('/K64BG.BIN')
        magic, width, height, mode = struct.unpack_from('<4sHHI', data)
        if (magic, width, height, mode, len(data)) != (b'KBG1', 256, 256, 1, 12 + 256 * 256 * 4):
            raise ValueError('unexpected persisted noise tile on FAT32')
        expected = bytes(channel for x in range(64)
                         for channel in data[12 + x * 4:15 + x * 4][::-1])
        if reference:
            width, height, live = runtime['parse_ppm'](reference.read_bytes())
            if (width, height) != (2048, 1536):
                raise ValueError('unexpected scanout size in the pre-reboot capture')
            if expected != b''.join(live[x * 6:x * 6 + 3] for x in range(64)):
                raise ValueError('persisted noise differs from the pre-reboot display')
    icon_x, icon_y, icon_pixel = opaque_shortcut()
    serial = art / 'serial.log'
    label = 'fallback' if disk is None else 'restored'
    deadline = time.monotonic() + 25
    while time.monotonic() < deadline:
        if serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text():
            try:
                image = runtime['logical_capture'](art, f'palitra-{label}.ppm')
            except ValueError:
                time.sleep(0.15)
                continue
            position = (icon_y * 1024 + icon_x) * 3
            _, _, pixels = runtime['parse_ppm'](image)
            if (pixels[:len(expected)] == expected
                    and pixels[position:position + 3] == icon_pixel):
                print(f'PASS: boot {label} matches expected pixels and retains desktop icons')
                return
        time.sleep(0.15)
    raise ValueError(f'boot background did not match the expected {label} pixels')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument('--restored-disk', type=Path)
    mode.add_argument('--fallback', action='store_true')
    mode.add_argument('--read-only-save', action='store_true')
    parser.add_argument('--reference-frame', type=Path,
                        help='compare the restored tile to the pre-reboot QEMU scanout')
    args = parser.parse_args()
    try:
        if args.restored_disk or args.fallback:
            check_boot_background(args.art_dir.resolve(), args.restored_disk, args.reference_frame)
        else:
            check(args.art_dir.resolve(), args.read_only_save)
    except (OSError, ValueError, fat32['Fat32Error']) as error:
        parser.exit(1, f'FAIL: {error}\n')
