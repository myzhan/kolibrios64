#!/usr/bin/env python3
"""Check auxiliary distribution discovery and alias lifetime on USB media."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import re
import runpy
import tempfile
import time


HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
USB = runpy.run_path(str(HERE / 'check-usb-storage.py'))
ROOT = HW['REPO']
BUILDER = USB['builder']


def check_guest(art, bin_dir, original, replacement=None):
    desktop = ROOT / 'build/fs-v1/disk-desktop.img'
    serial = art / 'serial.log'
    drives = (f'if=none,id=addon,format=raw,file={original},readonly=on',)
    devices = ('qemu-xhci,id=xhci',)
    if replacement is not None:
        drives += (f'if=none,id=replacement,format=raw,file={replacement},readonly=on',)
        devices += ('usb-storage,id=addon,bus=xhci.0,port=3,drive=addon',)

    with HW['machine'](art, bin_dir, desktop, serial=f'file:{serial}',
                       drives=drives, devices=devices):
        HW['wait_frame'](art, 'ready', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())

        def change(command):
            response = HW['monitor'](art, command)
            if 'error' in response.lower():
                raise ValueError(response)

        if replacement is None:
            change('device_add usb-storage,id=late,bus=xhci.0,port=3,drive=addon')
            time.sleep(5.2)
        USB['open_icon'](art, 854, 160)

        def command(text):
            special = {' ': 'spc', '/': 'slash', '.': 'dot', '-': 'minus',
                       ':': 'shift-semicolon'}
            USB['keys'](art, *(special.get(char, char) for char in text), 'ret')

        def line(label):
            expected = HW['glyph_line'](label, b'\xe9\xed\xf2', b'\x10\x17\x1f')
            name = re.sub(r'[^a-z0-9]+', '-', label.lower()).strip('-')
            HW['wait_frame'](art, name, lambda frame: any(
                HW['crop'](frame, 204, 234 + 16*row, len(label)*8, 16) == expected
                for row in range(17)))

        def query(text, expected):
            command('clear')
            command(text)
            line(expected)

        line('0:/> ')
        query('cat /k/probe.txt', 'Marked distribution')
        if replacement is None:
            print('PASS: boot retry finds a late USB distribution')
            return
        query('cat /kolibrios/probe.txt', 'Marked distribution')
        query('run /k/searchap.bin -d0', 'Exit status: 0')
        query('cd /k', 'k:/> ')
        query('cat probe.txt', 'Marked distribution')
        query('cd 0:/', '0:/> ')
        change('device_del addon')
        query('cat /k/probe.txt', 'Operation failed.')
        change('device_add usb-storage,id=next,bus=xhci.0,port=3,drive=replacement')
        query('cat 1:/kolibrios/probe.txt', 'Replacement volume')
        query('cat /kolibrios/probe.txt', 'Operation failed.')
        query('run /programs/searchap.bin -d0', 'Exit status: 1')
        query('run /programs/searchap.bin /usbhd0/1/kolibrios', 'Exit status: 0')
        query('cat /k/probe.txt', 'Replacement volume')
    print('PASS: startup aliases, USB detach and slot reuse, marker rejection and explicit device path')


def check(art, bin_dir):
    tag = art / 'kolibri.lbl'
    tag.write_bytes(b'KolibriOS\r\n')
    first = art / 'first.txt'
    first.write_bytes(b'Marked distribution\n')
    second = art / 'second.txt'
    second.write_bytes(b'Replacement volume\n')
    original = art / 'marked.img'
    original.write_bytes(BUILDER['build_image'](manifest={
        '/KOLIBRIOS/RES/SYSTEM/KOLIBRI.LBL': tag,
        '/KOLIBRIOS/PROBE.TXT': first,
        '/KOLIBRIOS/SEARCHAP.BIN': ROOT / 'build/user-searchap/searchap.bin',
    })[0])
    replacement = art / 'unmarked.img'
    replacement.write_bytes(BUILDER['build_image'](manifest={
        '/KOLIBRIOS/RES/SYSTEM/KOLIBRI.LBL/NOTMARK.TXT': tag,
        '/KOLIBRIOS/PROBE.TXT': second,
    })[0])
    with ThreadPoolExecutor(max_workers=2) as pool:
        startup = pool.submit(check_guest, art / 'startup', bin_dir, original, replacement)
        late = pool.submit(check_guest, art / 'late', bin_dir, original)
        startup.result()
        late.result()


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-searchap.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
