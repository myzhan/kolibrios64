#!/usr/bin/env python3
"""Check desktop startup with a missing controller or one unresponsive device."""

import argparse
from pathlib import Path
import runpy
import time

REPO = Path(__file__).resolve().parents[2]
hardware = runpy.run_path(str(Path(__file__).with_name('check-hardware-boot.py')))
crop = hardware['crop']


def timeout_kernel(case, bin_dir, command, ack):
    exchange = f'mov     r9b, {command}\n        call    {ack}'
    return hardware['fixture_kernel'](case, bin_dir, [
        ('drivers/input/i8042-runtime.inc', exchange, 'mov     eax, INPUT_EIO'),
    ])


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
    ramdisk = REPO / 'build/fs-v1/disk-desktop.img'
    missing = art / 'off'
    with hardware['machine'](missing, bin_dir, ramdisk, machine='pc,i8042=off'):
        expect_banner(missing, 'PS/2 keyboard and mouse unavailable')
    print('PASS: the normal kernel reaches the desktop without an i8042 controller')

    keyboard = art / 'kbd'
    fixture = timeout_kernel(keyboard, bin_dir, 'INPUT_MOUSE_CMD_RESET', 'input_ps2_mouse_ack')
    with hardware['machine'](keyboard, fixture, ramdisk):
        expect_banner(keyboard, 'No PS/2 mouse: Alt+arrows move, Alt+Enter clicks')
        # Move from the initial cursor at (517, 387) to the Start button.
        for key in ['left'] * 30 + ['down'] * 23 + ['ret']:
            hardware['monitor'](keyboard, f'sendkey alt-{key} 30')
            time.sleep(0.07)
        expect_start(keyboard)
    print('PASS: keyboard navigation and click open Start after a mouse timeout')

    mouse = art / 'mouse'
    fixture = timeout_kernel(mouse, bin_dir, 'INPUT_KBD_DISABLE_SCAN', 'input_ps2_keyboard_ack')
    with hardware['machine'](mouse, fixture, ramdisk):
        expect_banner(mouse, 'PS/2 keyboard unavailable')
        for dx, dy in [(-120, 92)] * 4:
            hardware['monitor'](mouse, f'mouse_move {dx} {dy}')
            time.sleep(0.07)
        for state in (1, 0):
            hardware['monitor'](mouse, f'mouse_button {state}')
            time.sleep(0.07)
        expect_start(mouse)
    print('PASS: the mouse opens Start after a keyboard timeout')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    parser.add_argument('--bin-dir', required=True, type=Path)
    options = parser.parse_args()
    check(options.art_dir.resolve(), options.bin_dir.resolve())
