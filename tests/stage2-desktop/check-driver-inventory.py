#!/usr/bin/env python3
"""Check native driver counts and USB hotplug through Shell lsmod."""
import argparse
import os
from pathlib import Path
import runpy
import shutil
import socket
import tempfile

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
QMP = runpy.run_path(str(HERE / 'check-hot-angles.py'))['qmp']
FG = bytes.fromhex('e9edf2')
BG = bytes.fromhex('10171f')


def listed(frame, value):
    expected = HW['glyph_line'](value, FG, BG)
    return any(HW['crop'](frame, 204, 234 + 16*row, 8*len(value), 16) == expected
               for row in range(17))


def record(name, category, count=1):
    return f'{name:33}{category:12}{count}'


def check(base, bin_dir):
    guest = base / 'guest'
    serial = guest / 'serial.log'
    source = ROOT / 'build/fs-v1/disk-desktop.img'
    drives = []
    acpi = runpy.run_path(str(HERE / 'check-battery.py'))
    adapter = acpi['device'](b'AC00', b'\x08_HID\x0dACPI0003\0'+acpi['method'](b'_PSR', b'\x01'))
    slots = b''.join(acpi['battery'](i, acpi['items'](2, 8000, 21000, 11000)) for i in range(2))
    # Advertise a private EC, but keep these two batteries constant so
    # inventory discovery never issues a command to the virtual ports.
    ec = acpi['ec_fixture'](child_device=False)
    table = acpi['ssdt'](base/'DRVBATT.aml', ec+adapter+slots)
    os.environ['QEMU_AUDIO_DRV'] = 'none'
    devices = ['AC97', 'virtio-vga,xres=2048,yres=1536', 'qemu-xhci,id=xhci', 'e1000',
               'qemu-xhci,id=secondary', 'usb-hub,bus=secondary.0,port=1']
    for index in range(2):
        disk = base / f'data{index}.img'
        shutil.copyfile(source, disk)
        drives.append(f'if=none,id=v{index},format=raw,file={disk}')
        devices.append(f'virtio-blk-pci,drive=v{index}')
    with HW['machine'](guest, bin_dir, source, serial=f'file:{serial}', qmp=True,
                       cpus=2, memory=256, vga='none', drives=drives, devices=devices, acpi_tables=[table]):
        HW['wait_frame'](guest, 'desktop', lambda _: serial.exists() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        ui = DESKTOP(guest)
        # PCM probes hardware on the first mixer or playback request.
        mixer = runpy.run_path(str(HERE / 'check-mixer.py'))
        mixer['run_command'](ui, 'infinity_mixer')
        mixer['meters'](ui, 31, 31)
        ui.key('esc')
        ui.click(854, 160)
        ui.click(854, 160)
        HW['wait_frame'](guest, 'terminal', lambda frame: listed(frame, '0:/> '))

        def snapshot(label, connected):
            for command in ('clear', 'lsmod'):
                for char in command:
                    ui.key(char)
                ui.key('ret')
            expected = [record('VirtIO GPU', 'Display'), record('Boot RAM disk', 'Storage'),
                        record('VirtIO block', 'Storage', 2), record('Intel 8254x Ethernet', 'Network'),
                        record('PCI xHCI', 'USB', 2), record('USB hub', 'USB'),
                        record('AC97 PCM', 'Audio'), record('ACPI power', 'Platform'),
                        record('ACPI EC', 'Platform'), record('ACPI battery', 'Platform', 2), record('ACPI adapter', 'Platform')]
            HW['wait_frame'](guest, label, lambda frame:
                             all(listed(frame, entry) for entry in expected)
                             and listed(frame, record('FTDI UART', 'Serial')) == connected
                             and not listed(frame, 'Intel HDA')
                             and not listed(frame, 'Serial mouse')
                             and not listed(frame, 'UEFI GOP'))

        snapshot('cold-driver-snapshot', False)
        with socket.socket(socket.AF_UNIX) as connection:
            connection.settimeout(10)
            connection.connect(str(guest / 'qmp.sock'))
            with connection.makefile('rwb') as stream:
                stream.readline()
                QMP(stream, 'qmp_capabilities')
                QMP(stream, 'chardev-add', id='uart', backend={'type': 'null', 'data': {}})
                QMP(stream, 'device_add', driver='usb-serial', id='ftdi', bus='xhci.0',
                    chardev='uart', **{'always-plugged': True})
                HW['wait_frame'](guest, 'ftdi-enumerated',
                                 lambda _: 'vid=0403 pid=6001' in serial.read_text())
                snapshot('driver-added', True)
                QMP(stream, 'device_del', id='ftdi')
                snapshot('driver-removed', False)
    print('PASS: lsmod reports bound drivers, ACPI slots, PCM, multiple block devices and FT232 hotplug')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-drivers.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
