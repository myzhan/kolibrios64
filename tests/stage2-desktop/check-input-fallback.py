#!/usr/bin/env python3
"""Check desktop input status and navigation with zero or one USB HID device."""

import argparse
from contextlib import contextmanager
from pathlib import Path
import runpy
import time

REPO = Path(__file__).resolve().parents[2]
hardware = runpy.run_path(str(Path(__file__).with_name('check-hardware-boot.py')))
crop = hardware['crop']
HOST = 'qemu-xhci,id=xhci'
KEYBOARD = 'usb-kbd,id=kbd,bus=xhci.0,port=1'
MOUSE = 'usb-mouse,id=mouse,bus=xhci.0,port=2'
NO_INPUT = 'Keyboard and mouse unavailable'
NO_MOUSE = 'Mouse unavailable: Alt+arrows move, Alt+Enter clicks'
NO_KEYBOARD = 'Keyboard unavailable'


@contextmanager
def boot(case, bin_dir, devices):
    serial = case / 'serial.log'
    ramdisk = REPO / 'build/fs-v1/disk-desktop.img'
    with hardware['machine'](case, bin_dir, ramdisk, machine='pc,i8042=off',
                             devices=devices, serial=f'file:{serial}'):
        hardware['wait_frame'](case, 'desktop', lambda _: serial.is_file() and
                               b'K64-FOUNDATION-OK' in serial.read_bytes())
        messages = serial.read_text().splitlines()
        if 'K64-INPUT-OK' not in messages:
            raise ValueError('input initialization failed')
        if ('K64-USB-HID-OK' in messages) != (KEYBOARD in devices or MOUSE in devices):
            raise ValueError(f'unexpected USB HID state for {devices}')
        yield


def change(case, command):
    response = hardware['monitor'](case, command)
    if 'Error:' in response:
        raise ValueError(response)


def expect_banner(case, label):
    font = (REPO / 'kernel/desktop/assets/classic-font.raw').read_bytes()
    expected = b''.join(
        b'\xff\xff\xff' if column < 5 and font[ord(char) * 9 + row] & (1 << column)
        else bytes.fromhex('36455b')
        for row in range(9) for char in label for column in range(6)
    )
    hardware['wait_frame'](
        case, 'input-status',
        lambda frame: crop(frame, 334, 15, len(label) * 6, 9) == expected,
    )


def expect_start(case):
    hardware['wait_frame'](
        case, 'start-menu',
        lambda frame: crop(frame, 197, 734, 1, 1) == bytes.fromhex('ddd7cf'),
    )


def check(art, bin_dir):
    missing = art / 'off'
    with boot(missing, bin_dir, ()):
        expect_banner(missing, NO_INPUT)
    print('PASS: the desktop starts without any input controller')

    keyboard = art / 'kbd'
    with boot(keyboard, bin_dir, (HOST, KEYBOARD)):
        expect_banner(keyboard, NO_MOUSE)
        change(keyboard, 'device_del kbd')
        expect_banner(keyboard, NO_INPUT)
        change(keyboard, 'device_add ' + KEYBOARD.replace('id=kbd', 'id=replug'))
        expect_banner(keyboard, NO_MOUSE)
        # Move from the initial cursor at (517, 387) to the Start button.
        for key in ['left'] * 30 + ['down'] * 23 + ['ret']:
            hardware['monitor'](keyboard, f'sendkey alt-{key} 30')
            time.sleep(0.07)
        expect_start(keyboard)
    print('PASS: a reattached USB keyboard opens Start with no pointer attached')

    mouse = art / 'mouse'
    with boot(mouse, bin_dir, (HOST, MOUSE)):
        expect_banner(mouse, NO_KEYBOARD)
        change(mouse, 'device_del mouse')
        expect_banner(mouse, NO_INPUT)
        change(mouse, 'device_add ' + MOUSE.replace('id=mouse', 'id=replug'))
        expect_banner(mouse, NO_KEYBOARD)
        for dx, dy in [(-120, 92)] * 4:
            hardware['monitor'](mouse, f'mouse_move {dx} {dy}')
            time.sleep(0.07)
        for state in (1, 0):
            hardware['monitor'](mouse, f'mouse_button {state}')
            time.sleep(0.07)
        expect_start(mouse)
    print('PASS: a reattached USB mouse opens Start without a keyboard')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    parser.add_argument('--bin-dir', required=True, type=Path)
    options = parser.parse_args()
    check(options.art_dir.resolve(), options.bin_dir.resolve())
