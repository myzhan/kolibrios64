#!/usr/bin/env python3
"""Boot with bridged VirtIO storage and compare the native PCI report to QEMU."""

import argparse
import json
from pathlib import Path
import re
import runpy
import shutil
import socket
import subprocess
import time
from types import SimpleNamespace

REPO = Path(__file__).resolve().parents[2]
runtime = runpy.run_path(str(Path(__file__).with_name('check-runtime.py')))
fat32 = runpy.run_path(str(Path(__file__).with_name('check-native.py')))['Fat32']
launcher = runtime['runner']
INK = bytes.fromhex('172737')
WHITE = bytes.fromhex('ffffff')
STRIPE = bytes.fromhex('e4e9ee')


def qemu_devices(path):
    with socket.socket(socket.AF_UNIX) as connection:
        connection.settimeout(10)
        connection.connect(str(path))
        with connection.makefile('rwb') as stream:
            hello = json.loads(stream.readline())
            if 'QMP' not in hello:
                raise ValueError(f'unexpected QMP greeting: {hello}')

            def command(name):
                stream.write(json.dumps({'execute': name}).encode() + b'\n')
                stream.flush()
                for line in stream:
                    message = json.loads(line)
                    if 'error' in message:
                        raise ValueError(f'{name}: {message["error"]}')
                    if 'return' in message:
                        return message['return']
                raise ValueError(f'no QMP reply for {name}')

            command('qmp_capabilities')
            result = command('query-pci')

    def walk(devices):
        for device in devices:
            ids = device['id']
            key = (device['bus'], device['slot'], device['function'])
            yield key, (ids['vendor'], ids['device'])
            if 'pci_bridge' in device:
                yield from walk(device['pci_bridge'].get('devices', ()))

    return dict(walk(device for bus in result for device in bus['devices']))


def check_desktop(art, disk, expected):
    monitor = runtime['monitor']

    def wait(label, probe):
        until = time.monotonic() + 20
        while time.monotonic() < until:
            if probe():
                return
            time.sleep(0.12)
        raise ValueError(f'missing {label}')

    pointer = [517, 387]

    def click(x, y):
        while pointer != [x, y]:
            dx = min(127, max(-127, x - pointer[0]))
            dy = min(127, max(-127, y - pointer[1]))
            monitor(art, f'mouse_move {dx} {dy}')
            pointer[0] += dx
            pointer[1] += dy
            time.sleep(0.06)
        for state in (1, 0):
            monitor(art, f'mouse_button {state}')
            time.sleep(0.16)

    def keys(*names):
        for name in names:
            if 'invalid parameter' in monitor(art, f'sendkey {name} 30').lower():
                raise ValueError(f'QEMU rejected {name}')
            time.sleep(0.13)

    def text(name, x, y, value, ink=INK, background=WHITE):
        glyphs = runtime['glyph_line'](value, ink, background)

        def probe():
            frame = runtime['logical_capture'](art, f'pci-{name}.ppm')
            return runtime['crop'](frame, x, y, len(value) * 8, 16) == glyphs

        wait(name, probe)

    click(32, 754)
    click(100, 699)
    text('run', 214, 252, 'Open a program', bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
    keys(*'pcidev', 'ret')
    text('enumerator', 336, 356, 'PCI Device Enumerator')
    text('count', 424, 376, str(len(expected)))
    keys('end')
    buses = sorted(expected)
    if len(buses) <= 13:
        raise ValueError('fixture does not exercise scrolling')
    bus, dev, func = buses[-1]
    vendor, device = expected[buses[-1]]
    row = f'{bus:02X}:{dev:02X}.{func:X}  {vendor:04X}:{device:04X}'
    background = STRIPE if (len(buses) - 1) % 2 else WHITE
    text('last-row', 336, 344 + 74 + 12 * 17, row, background=background)
    keys('f5')
    text('rescan', 336, 344 + 74, '00:00.0')
    keys('f2')
    text('saved', 336, 644, 'Saved /PCI.TXT')
    keys('f2')
    text('saved-again', 336, 644, 'Saved /PCI.TXT')

    report = fat32(disk.read_bytes()).read('/PCI.TXT').decode('ascii').splitlines()
    if report[:2] != ['PCI Device Enumerator',
                     'B:D.F    VEN:DEV    RV CL SC PI IRQ Vendor / class']:
        raise ValueError(f'invalid PCI report header: {report[:2]}')
    actual = {}
    for line in report[2:]:
        m = re.fullmatch(r'([0-9A-F]{2}):([0-9A-F]{2})\.([0-7])  '
                         r'([0-9A-F]{4}):([0-9A-F]{4})  '
                         r'(?:[0-9A-F]{2} ){4}(?:[0-9A-F]{2}|--)  .+', line)
        if not m:
            raise ValueError(f'malformed report line: {line!r}')
        bus, slot, function, vendor, device = (int(value, 16) for value in m.groups())
        bdf = (bus, slot, function)
        if bdf in actual:
            raise ValueError(f'duplicate function in report: {bdf}')
        actual[bdf] = (vendor, device)
    if actual != expected or list(actual) != sorted(actual):
        raise ValueError(f'PCI report differs from QEMU\nexpected {expected}\nactual {actual}')
    keys('f3')
    text('resources', 336, 376, 'Rows:')
    keys('end', 'f5', 'f2')
    text('resource-saved', 336, 644, 'Saved /PCIRES.TXT')
    resources = fat32(disk.read_bytes()).read('/PCIRES.TXT').decode('ascii').splitlines()
    assert resources[0] == 'PCI resources'
    functions = [line[:18] for line in resources[2:] if '  CMD ' in line]
    assert functions == [line[:18] for line in report[2:]], functions
    assert any('  buses ' in line for line in resources)
    parents = {row[:7] for row in resources if '  buses ' in row}
    downstream = [row for row in resources if '  CMD ' in row and not row.startswith('00:')]
    assert downstream and all(any(f' via {bdf}' in row for bdf in parents) for row in downstream)
    assert any('  Window ' in line for line in resources)
    assert any('  BAR' in line for line in resources)
    assert any('  Cap @' in line and 'Vendor length ' in line for line in resources)
    assert any('  Cap @' in line and 'MSI-X ' in line for line in resources)
    keys('f3')
    text('device-view', 336, 376, 'Devices:')
    keys('esc')
    click(32, 754)
    click(100, 699)
    text('run-acpi', 214, 252, 'Open a program', bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
    keys(*'acpinfo', 'ret')
    text('acpi-heading', 336, 356, 'ACPI firmware and interrupt controllers')
    text('acpi-root', 416, 418, 'RSDP')
    keys('end','f5','f2')
    text('acpi-saved', 336, 644, 'Saved /ACPI.LOG')
    logs = fat32(disk.read_bytes()).read('/ACPI.LOG').decode('ascii').splitlines()
    assert logs[0]=='ACPI firmware and interrupt controllers'
    entries = [s[10:] for s in logs[2:]]
    assert entries[0].startswith('RSDP') and entries[1].startswith(('RSDT','XSDT')), entries
    for prefix in ('FACP ', 'APIC ', 'MADT ', 'I/O APIC ', 'IRQ override '):
        assert any(row.startswith(prefix) for row in entries), entries
    assert any(row.startswith(('Local APIC  CPU ', 'x2APIC  UID ')) and row.endswith('enabled')
               for row in entries), entries
    assert not any(row.startswith(('Invalid','Report truncated')) for row in entries), entries
    print('PASS: ACPI firmware tables, interrupt controllers and /ACPI.LOG')
    print(f'PASS: {len(actual)} PCI functions, bridged block boot, multifunction gap, scrolling and FAT32 report')


def check(art, bin_dir):
    art.mkdir(parents=True, exist_ok=True)
    disk = art / 'disk.img'
    shutil.copy2(REPO / 'build/fs-v1/disk-desktop.img', disk)
    esp = launcher['make_esp'](str(art), str(bin_dir))
    args = SimpleNamespace(qemu='qemu-system-x86_64', mem=128, cpu='qemu64,+popcnt',
                           disk=str(disk), desktop=True, display='none')
    argv = launcher['qemu_argv'](args, str(art), esp)
    index = argv.index('virtio-blk-pci-transitional,drive=blk0')
    argv[index - 1:index + 1] = [
        '-device', 'pci-bridge,id=pcitest,chassis_nr=1,addr=0x08',
        '-device', 'virtio-blk-pci-transitional,drive=blk0,bus=pcitest,addr=0x01',
    ]
    qmp = art / 'qmp.sock'
    argv.extend(['-qmp', f'unix:{qmp},server=on,wait=off',
                 '-device', 'virtio-rng-pci,bus=pcitest,addr=0x02.0,multifunction=on',
                 '-device', 'virtio-rng-pci,bus=pcitest,addr=0x02.3'])
    for slot in range(3, 13):
        argv.extend(['-device', f'virtio-rng-pci,bus=pcitest,addr={slot:#x}'])

    with (art / 'qemu.log').open('w') as log:
        proc = subprocess.Popen(argv, cwd=art, stdout=log, stderr=subprocess.STDOUT)
        try:
            serial = art / 'serial.log'
            until = time.monotonic() + 45
            while time.monotonic() < until:
                if proc.poll() is not None:
                    raise ValueError('QEMU exited during boot')
                if serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text():
                    ppm = runtime['capture'](art, name='pci-scanout.ppm')
                    if runtime['parse_ppm'](ppm)[:2] == (2048, 1536):
                        break
                time.sleep(0.15)
            else:
                raise ValueError('desktop did not boot with the block drive behind a PCI bridge')

            expected = qemu_devices(qmp)
            if not any(bus and slot == 2 and func == 3 for bus, slot, func in expected):
                raise ValueError(f'bridged multifunction fixture was not enumerated by firmware: {expected}')
            check_desktop(art, disk, expected)
        finally:
            if proc.poll() is None:
                proc.terminate()
            proc.wait(timeout=15)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    parser.add_argument('--bin-dir', required=True, type=Path)
    args = parser.parse_args()
    check(args.art_dir.resolve(), args.bin_dir.resolve())
