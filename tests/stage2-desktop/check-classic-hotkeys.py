#!/usr/bin/env python3
"""Exercise the original global desktop shortcuts and native MouseMul."""

import argparse
from contextlib import contextmanager
import io
import json
from pathlib import Path
import runpy
import shutil
import socket
import tempfile
import time

from PIL import Image


HERE = Path(__file__).resolve().parent
COMMON = runpy.run_path(str(HERE / 'check-hot-angles.py'))
HW, ROOT, Desktop, FAT = (COMMON[key] for key in ('HW', 'ROOT', 'DESKTOP', 'FAT'))
qmp, text = COMMON['qmp'], COMMON['text']
ACTIVE = bytes.fromhex('7484a5')
TAB = bytes.fromhex('475676')
SELECTED = bytes.fromhex('ff8000')


@contextmanager
def keyboard(guest):
    with socket.socket(socket.AF_UNIX) as conn:
        conn.settimeout(10)
        conn.connect(str(guest / 'qmp.sock'))
        with conn.makefile('rwb') as stream:
            if 'QMP' not in json.loads(stream.readline()):
                raise ValueError('missing QMP greeting')
            qmp(stream, 'qmp_capabilities')

            def key(code, down):
                qmp(stream, 'input-send-event', events=[{'type': 'key', 'data': {
                    'down': down, 'key': {'type': 'qcode', 'data': code}}}])

            yield key


def check(art, bin_dir, usb=False):
    disk = art / 'desktop.img'
    shutil.copyfile(ROOT / 'build/fs-v1/disk-desktop.img', disk)
    guest = art / 'guest'
    serial = guest / 'serial.log'
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    devices = ('virtio-blk-pci,drive=desktop',)
    if usb:
        devices += ('qemu-xhci,id=xhci,p2=4,p3=4', 'usb-kbd,bus=xhci.0,port=1,usb_version=1',
                    'usb-mouse,bus=xhci.0,port=2')

    def wait(name, predicate):
        HW['wait_frame'](guest, name, predicate)

    def tasks(frame):
        return [HW['crop'](frame, 79+78*i, 745, 1, 1) for i in range(11)]

    def menu(frame):
        return text(frame, 35, 328, 'Welcome', '101010', 'ddd7cf')

    def saved(frame):
        try:
            png = FAT['Fat32'](disk.read_bytes()).read('/EASY0001.PNG')
        except FAT['Fat32Error']:
            return False
        with Image.open(io.BytesIO(png)) as image:
            return (image.size == (1024, 768) and
                    image.getpixel((500, 300)) == tuple(HW['crop'](frame, 500, 300, 1, 1)))

    with HW['machine'](guest, bin_dir, serial=f'file:{serial}', qmp=True, drives=(drive,),
                       devices=devices, machine='pc,i8042=off' if usb else 'pc'):
        def booted(_):
            log = serial.read_text() if serial.is_file() else ''
            return 'K64-FOUNDATION-OK' in log and (not usb or 'K64-USB-HID-OK' in log)

        wait('boot', booted)
        ui = Desktop(guest)
        ui.key('meta_l')
        wait('super-menu', menu)
        ui.key('esc')
        ui.click(34, 92)
        ui.click(34, 92)
        wait('tinypad', lambda f: text(f, 204, 234, 'Untitled', 'ade8f4', '182532'))
        ui.key('meta_l-r')
        wait('super-run', lambda f: tasks(f).count(ACTIVE) == tasks(f).count(TAB) == 1)
        ui.key('meta_r-r')
        wait('run-reused', lambda f: tasks(f).count(ACTIVE) == tasks(f).count(TAB) == 1)

        # The first two visible windows (TinyPad, Run) occupy adjacent buttons.
        with keyboard(guest) as key:
            key('alt', True)
            key('tab', True)
            key('tab', False)
            wait('switch-highlight', lambda f: tasks(f)[0] == SELECTED and tasks(f)[1] == ACTIVE)
            key('alt', False)
            wait('switch-focus', lambda f: tasks(f)[0] == ACTIVE and SELECTED not in tasks(f))

        ui.key('alt-shift-tab')
        wait('reverse-switch', lambda f: tasks(f)[1] == ACTIVE)
        ui.key('alt-f4')
        wait('close-front', lambda f: tasks(f)[0] == ACTIVE and TAB not in tasks(f))
        ui.key('meta_l-d')
        wait('hide-windows', lambda f: ACTIVE not in tasks(f) and tasks(f)[0] == TAB and not menu(f))
        ui.key('meta_l-d')
        wait('restore-windows', lambda f: tasks(f)[0] == ACTIVE)
        ui.key('meta_l-d')
        wait('hide-again', lambda f: tasks(f)[0] == TAB)
        ui.key('ctrl-alt-f12')
        wait('power-dialog', lambda f: tasks(f).count(ACTIVE) == tasks(f).count(TAB) == 1)
        ui.key('ctrl-alt-f12')
        wait('power-dialog-reused', lambda f: tasks(f).count(TAB) == 1)
        ui.key('alt-f4')
        wait('power-dialog-closed', lambda f: ACTIVE not in tasks(f))
        ui.key('ctrl-print')
        wait('direct-png', saved)

        ui.move(50, 748)
        ui.key('alt-shift-num_lock')
        ui.key('kp_2')
        wait('mousemul-move', lambda f: HW['crop'](f, 50, 749, 2, 1) == b'\0'*6 and
             HW['crop'](f, 50, 748, 2, 1) != b'\0'*6)
        with keyboard(guest) as key:
            key('kp_5', True)
            wait('mousemul-click', menu)
            key('kp_5', False)
            time.sleep(.25)
            key('kp_5', True)
            wait('mousemul-release', lambda f: not menu(f))
            key('kp_5', False)
            ui.key('num_lock')
            key('kp_5', True)
            time.sleep(.25)
            wait('mousemul-disabled', lambda f: not menu(f))
            key('kp_5', False)
    print(f'PASS: {"xHCI" if usb else "PS/2"} global shortcuts, Alt+Tab, Direct PNG and MouseMul')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--usb', action='store_true', help='use xHCI USB boot keyboard and mouse')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-global-keys.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve(), args.usb)
