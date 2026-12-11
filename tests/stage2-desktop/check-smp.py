#!/usr/bin/env python3
"""Boot the regular desktop kernel with multiple x86-64 CPUs."""
import argparse
from pathlib import Path
import re
import runpy

HW = runpy.run_path(str(Path(__file__).with_name('check-hardware-boot.py')))
Desktop = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))['Desktop']
ROOT = HW['REPO']


def check(art, bin_dir, cpus, machine, x2apic):
    serial = art / 'serial.log'
    disk = ROOT / 'build/fs-v1/disk-desktop.img'
    with HW['machine'](art, bin_dir, disk, machine=machine, memory=256,
                       serial=f'file:{serial}', cpus=cpus, x2apic=x2apic):
        HW['wait_frame'](art, 'desktop-boot',
                         lambda _: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
        log = serial.read_text()
        match = re.search(r'K64-SMP online=(0x[0-9a-f]+) discovered=(0x[0-9a-f]+)', log, re.I)
        if not match or tuple(int(value, 16) for value in match.groups()) != (cpus, cpus):
            raise ValueError(f'expected {cpus} online CPUs on {machine}\n{log}')
        if cpus > 1 and 'K64-SMP-TLB-OK' not in log.splitlines():
            raise ValueError(f'APs did not confirm remapped kernel pages on {machine}\n{log}')
        if cpus > 1 and 'K64-SMP-USER-OK' not in log.splitlines():
            raise ValueError(f'APs did not finish their concurrent user-mode probes on {machine}\n{log}')
        ui = Desktop(art)
        ui.click(32, 754)
        ui.click(100, 699)
        for key in (*'cpuid', 'ret'):
            ui.key(key)
        label = 'Online OS processors'
        pixels = HW['glyph_line'](label, bytes.fromhex('585858'), bytes.fromhex('f0f0f0'))
        count = str(cpus)
        value = HW['glyph_line'](count, bytes.fromhex('161616'), bytes.fromhex('f0f0f0'))

        def shows_online_count(frame):
            for x, y in ((192, 224), (320, 344)):
                if HW['crop'](frame, x + 22, y + 268, len(label) * 8, 16) != pixels:
                    continue
                return HW['crop'](frame, x + 204, y + 268, len(count) * 8, 16) == value
            return False

        HW['wait_frame'](art, 'cpuid-online', shows_online_count)
        if cpus > 1 and 'K64-SMP-APP-OK' not in serial.read_text().splitlines():
            raise ValueError('the ordinary CPUID application did not execute on an AP')
    print(f'PASS: {machine}, all {cpus} logical CPUs entered the 64-bit kernel')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--cpus', type=int, default=4, metavar='CPUS')
    parser.add_argument('--machine', default='q35', choices=('pc', 'q35'))
    parser.add_argument('--x2apic', action='store_true', help='require x2APIC from QEMU')
    args = parser.parse_args()
    if args.cpus < 1:
        parser.error('--cpus must be positive')
    check(args.art.resolve(), args.bin_dir.resolve(), args.cpus, args.machine, args.x2apic)
