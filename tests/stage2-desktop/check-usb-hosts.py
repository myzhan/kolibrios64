#!/usr/bin/env python3
"""Check one shared usbhdN namespace across all four PCI USB host types."""
import argparse
from pathlib import Path
import runpy
import tempfile
import time

BASE = runpy.run_path(str(Path(__file__).with_name('check-ehci.py')))
USB, HW, ROOT = (BASE[k] for k in ('USB', 'HW', 'ROOT'))
HOSTS = ('qemu-xhci', 'usb-ehci', 'piix3-usb-uhci', 'pci-ohci')


def check(art, bin_dir):
    art.mkdir(parents=True, exist_ok=True)
    devices, drives, disks = [], [], []
    marker = art / 'who.txt'
    for i, host in enumerate(HOSTS):
        marker.write_text(f'medium {i} on {host}\n', encoding='ascii')
        disk = art / f'disk{i}.raw'
        disk.write_bytes(USB['builder']['build_image'](manifest={'/WHO.TXT': marker})[0])
        disks.append(disk)
        drives.append(f'if=none,id=disk{i},format=raw,file={disk}')
        devices.extend((f'{host},id=host{i}',
                        f'usb-storage,id=dev{i},bus=host{i}.0,port=1,drive=disk{i}'))
    # Keep all four storage devices on port 1 of their respective hosts.
    devices.extend(('usb-kbd,bus=host0.0,port=2', 'usb-mouse,bus=host0.0,port=3'))
    serial = art / 'serial.log'
    desktop = ROOT / 'build/fs-v1/disk-desktop.img'
    with HW['machine'](art, bin_dir, desktop, machine='pc,i8042=off',
                       serial=f'file:{serial}', devices=devices, drives=drives):
        HW['wait_frame'](art, 'desktop', lambda frame: serial.is_file() and
                         b'K64-FOUNDATION-OK' in serial.read_bytes())
        messages = serial.read_bytes().splitlines()
        for tag in ('INPUT', 'USB-HID', 'XHCI', 'EHCI-BOT', 'UHCI-BOT', 'OHCI-BOT'):
            if f'K64-{tag}-OK'.encode() not in messages:
                raise ValueError(f'missing {tag} in {serial}')
        USB['open_icon'](art, 854, 160)
        BASE['shell_line'](art, 'console', '0:/> ')

        def command(text):
            special = {' ': 'spc', '/': 'slash', '.': 'dot', '>': 'shift-dot'}
            USB['keys'](art, *(special.get(c, c) for c in text), 'ret')

        for i, host in enumerate(HOSTS):
            command(f'cat /usbhd{i}/1/who.txt')
            BASE['shell_line'](art, f'read{i}', f'medium {i} on {host}')
        # Create a hole in the middle of the global unit table.
        response = HW['monitor'](art, 'device_del dev1')
        if 'Error:' in response:
            raise ValueError(response)
        time.sleep(0.6)
        for i in (3, 2, 0):
            command(f'echo survivor{i} > /usbhd{i}/1/test.txt')
            command(f'cat /usbhd{i}/1/test.txt')
            BASE['shell_line'](art, f'write{i}', f'survivor{i}')
    for i, disk in enumerate(disks):
        volume = USB['volumes']['Fat32'](disk.read_bytes())
        if i == 1:
            assert 'TEST.TXT' not in {entry.name for entry in volume.root()}
        else:
            assert volume.read('/TEST.TXT') == f'survivor{i}\n\r'.encode()
    print('PASS: xHCI/EHCI/UHCI/OHCI share disk numbers and preserve independent writes after detach')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--art-dir', type=Path)
    args = parser.parse_args()
    if args.art_dir:
        check(args.art_dir.resolve(), args.bin_dir.resolve())
    else:
        with tempfile.TemporaryDirectory(prefix='k64-usb-hosts.', dir='/tmp') as tmp:
            check(Path(tmp), args.bin_dir.resolve())
