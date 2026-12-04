#!/usr/bin/env python3
"""Exercise xHCI enumeration, Boot HID input and PS/2 coexistence."""

import argparse
from pathlib import Path
import runpy
import time

REPO = Path(__file__).resolve().parents[2]
hardware = runpy.run_path(str(Path(__file__).with_name('check-hardware-boot.py')))
DEVICES = (
    'qemu-xhci,id=xhci,p2=4,p3=4',
    'usb-kbd,bus=xhci.0,port=1,usb_version=1',
    'usb-mouse,id=hidmouse,bus=xhci.0,port=2',
    'usb-tablet,bus=xhci.0,port=3',
    'usb-uas,bus=xhci.0,port=4',
)
USB_RECORDS = [
    'K64-USB-DEVICE port=04 vid=46F4 pid=0003 flags=04',
    'K64-USB-DEVICE port=05 vid=0627 pid=0001 flags=01',
    'K64-USB-DEVICE port=06 vid=0627 pid=0001 flags=02',
    'K64-USB-DEVICE port=07 vid=0627 pid=0001 flags=00',
]
RAMDISK = REPO / 'build/fs-v1/disk-desktop.img'


def boot(case, bin_dir, *, ps2, exercise=None):
    serial = case / 'serial.log'
    controller = 'on' if ps2 else 'off'
    classic = (REPO / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    offset = (200 * 1024 + 10) * 4
    with hardware['machine'](case, bin_dir, RAMDISK, machine=f'pc,i8042={controller}',
                             serial=f'file:{serial}', devices=DEVICES):
        def running(frame):
            logs = serial.read_bytes() if serial.exists() else b''
            return (b'K64-FOUNDATION-OK' in logs
                    and hardware['crop'](frame, 10, 200, 1, 1)
                    == classic[offset:offset + 3][::-1])

        hardware['wait_frame'](case, 'desktop', running)
        messages = serial.read_text().splitlines()
        if exercise is not None:
            exercise(case, messages)
        return messages


def expect(messages, input_status, controller_status=None, *, records=()):
    if input_status not in messages:
        raise ValueError(f'missing {input_status}')
    xhci = [message for message in messages if message.startswith('K64-XHCI-')]
    expected = [] if controller_status is None else [controller_status]
    if xhci != expected:
        raise ValueError(f'expected {expected}, got xHCI messages {xhci}')
    enumerated = [message for message in messages if message.startswith('K64-USB-DEVICE ')]
    if enumerated != list(records):
        raise ValueError(f'expected USB records {records}, got {enumerated}')


def exercise_hid(case, messages):
    if 'K64-USB-HID-OK' not in messages:
        raise ValueError('missing USB HID initialization')
    monitor = hardware['monitor']
    x, y = 517, 387
    while (x, y) != (34, 92):
        dx = min(100, max(-100, 34 - x))
        dy = min(100, max(-100, 92 - y))
        monitor(case, f'mouse_move {dx} {dy}')
        x += dx
        y += dy
        time.sleep(0.09)
    for state in (1, 0, 1, 0):
        monitor(case, f'mouse_button {state}')
        time.sleep(0.10)
    text = hardware['text']
    text(case, 'hid-tinypad', 204, 234, 'Untitled', 'ade8f4', '182532')

    # Exercise modifier translation, a cursor key and both hardware ring wraps.
    tail = 'abcdefghijklmnopqrstuvwxyzabcdefghi'
    for key in ('shift-u', 's', 'b', 'left', 'x', 'end', *tail):
        monitor(case, f'sendkey {key} 35')
        time.sleep(0.08)
    text(case, 'hid-text', 206, 269, 'Usxb' + tail, 'e9edf2', '263b4c', rows=14)
    print('PASS: USB mouse opens Tinypad and USB keyboard types across ring wraps')

    for key in ('esc', 'ret'):
        monitor(case, f'sendkey {key} 35')
        time.sleep(0.15)
    monitor(case, 'device_del hidmouse')
    crop = hardware['crop']
    wait_frame = hardware['wait_frame']
    wait_frame(case, 'hid-mouse-removed',
               lambda frame: crop(frame, 324, 10, 1, 1) == bytes.fromhex('36455b'))
    # Start at (34, 92) after closing Tinypad, then click Start with the keyboard.
    for key in ['down'] * 41 + ['ret']:
        monitor(case, f'sendkey alt-{key} 30')
        time.sleep(0.07)
    wait_frame(case, 'hid-fallback-menu',
               lambda frame: crop(frame, 197, 734, 1, 1) == bytes.fromhex('ddd7cf'))
    print('PASS: unplugging the USB mouse activates keyboard pointer controls')


def check(art, bin_dir):
    messages = boot(art / 'xhci', bin_dir, ps2=False, exercise=exercise_hid)
    expect(messages, 'K64-INPUT-DEGRADED', 'K64-XHCI-OK', records=USB_RECORDS)
    print('PASS: xHCI command round-trips and USB 2/3 device descriptor enumeration')

    messages = boot(art / 'ps2', bin_dir, ps2=True)
    expect(messages, 'K64-INPUT-OK', 'K64-XHCI-OK', records=USB_RECORDS)
    if 'K64-USB-HID-OK' in messages:
        raise ValueError('USB claimed duplicate PS/2 input')
    print('PASS: the desktop preserves a live PS/2 input path')

    failure = art / 'err'
    fixture = hardware['fixture_kernel'](failure, bin_dir, [
        ('drivers/platform/pit-calibration.inc', 'mov     [rcx + rdx*8], rax',
         'shr     rax, 1\n        mov     [rcx + rdx*8], rax'),
        ('drivers/usb/xhci.asm', 'XHCI_TRB_NOP shl 10',
         'XHCI_TRB_DISABLE shl 10'),
    ])
    messages = boot(failure, fixture, ps2=False)
    expect(messages, 'K64-INPUT-DEGRADED', 'K64-XHCI-UNAVAILABLE')
    if 'K64-IRQ-OK' not in messages:
        raise ValueError('missing IRQ bring-up with half-rate calibration fixture')
    print('PASS: the IRQ and desktop paths survive a non-nominal rate and xHCI command error')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    parser.add_argument('--bin-dir', required=True, type=Path)
    options = parser.parse_args()
    check(options.art_dir.resolve(), options.bin_dir.resolve())
