#!/usr/bin/env python3
"""Verify HDD Info with a real VirtIO serial and original-format ATA dumps."""

import argparse
from pathlib import Path
import runpy
import struct
import subprocess
import shutil
import time
from types import SimpleNamespace

REPO = Path(__file__).resolve().parents[2]
runtime = runpy.run_path(str(Path(__file__).with_name('check-runtime.py')))
launcher = runtime['runner']
volumes = runpy.run_path(str(Path(__file__).with_name('check-volumes.py')))
builder = volumes['builder']
SERIAL = 'K64HDD0123456789ABCD'
CAPACITY = 0x123456789
INK = bytes.fromhex('142537')
WHITE = bytes.fromhex('ffffff')


def word_swap(data):
    return b''.join(bytes(data[index:index + 2][::-1]) for index in range(0, len(data), 2))


def fixture(art):
    identify = bytearray(512)
    struct.pack_into('<H', identify, 0, 0x0040)
    struct.pack_into('<H', identify, 82 * 2, 1)
    struct.pack_into('<H', identify, 83 * 2, 0x4400)
    struct.pack_into('<Q', identify, 100 * 2, CAPACITY)
    for word, value, length in ((10, b'ATA-TEST-SERIAL', 20), (23, b'FW1', 8),
                                (27, b'Fixture ATA Device', 40)):
        identify[word * 2:word * 2 + length] = word_swap(value.ljust(length))
    identify[510] = 0xa5
    identify[511] = -sum(identify) & 255

    data, thresholds = bytearray(512), bytearray(512)
    struct.pack_into('<H', data, 0, 16)
    struct.pack_into('<H', thresholds, 0, 16)
    struct.pack_into('<BHBB', data, 2, 5, 3, 100, 95)
    data[7:13] = bytes.fromhex('ab8967452301')
    thresholds[26:28] = bytes((5, 36))
    data[511] = -sum(data) & 255
    thresholds[511] = -sum(thresholds) & 255
    payloads = {'IDENT.NFO': word_swap(identify),
                'HEALTH.SMT': word_swap(data + thresholds)}
    broken = bytearray(payloads['HEALTH.SMT'])
    broken[20] ^= 1
    payloads['BAD.SMT'] = broken
    manifest = builder['load_manifest'](REPO / 'user/desktop-manifest.json')
    for name, payload in payloads.items():
        host_path = art / name
        host_path.write_bytes(payload)
        manifest[f'/{name}'] = str(host_path)

    starts = volumes['PARTITION_STARTS']
    sizes = volumes['PARTITION_SIZES']
    image = bytearray((starts[-1] + sizes[-1] * 2048) * 512)
    image[510:512] = b'\x55\xaa'
    for index, (start, size, files) in enumerate(zip(starts, sizes, (manifest, {}))):
        volume, geometry = builder['build_image'](size, files)
        struct.pack_into('<B3xB3xII', image, 446 + index * 16,
                         0x80 if index == 0 else 0, 0x0c, start, geometry['total_sectors'])
        image[start * 512:(start + geometry['total_sectors']) * 512] = volume
    disk = art / 'disk.img'
    disk.write_bytes(image)
    return disk, payloads, len(image) // 512


def check_desktop(art, disk, payloads, sectors):
    monitor = runtime['monitor']
    pointer = [517, 387]

    def wait(label, probe):
        deadline = time.monotonic() + 20
        while time.monotonic() < deadline:
            if probe():
                return
            time.sleep(0.15)
        raise ValueError(f'missing {label}')

    def text(label, x, y, value, ink=INK, background=WHITE):
        glyphs = runtime['glyph_line'](value, ink, background)

        def probe():
            frame = runtime['logical_capture'](art, f'hdd-{label}.ppm')
            return runtime['crop'](frame, x, y, len(value) * 8, 16) == glyphs

        wait(label, probe)

    def move(x, y):
        while pointer != [x, y]:
            dx = min(127, max(-127, x - pointer[0]))
            dy = min(127, max(-127, y - pointer[1]))
            monitor(art, f'mouse_move {dx} {dy}')
            pointer[0] += dx
            pointer[1] += dy
            time.sleep(0.06)
    def click(x, y):
        move(x, y)
        for state in (1, 0):
            monitor(art, f'mouse_button {state}')
            time.sleep(0.16)

    def keys(*names):
        for name in names:
            if 'invalid parameter' in monitor(art, f'sendkey {name} 30').lower():
                raise ValueError(f'QEMU rejected {name}')
            time.sleep(0.13)

    def path(function, filename):
        keys(function)
        keys('slash', *filename.split('.')[0], 'dot', *filename.split('.')[1], 'ret')

    log = art / 'serial.log'
    wait('boot', lambda: log.is_file() and 'K64-FOUNDATION-OK' in log.read_text())
    wait('scanout', lambda: runtime['parse_ppm'](
        runtime['capture'](art, name='hdd-scanout.ppm'))[:2] == (2048, 1536))
    click(32, 754)
    click(100, 623)
    text('panel', 424, 229, 'KolibriOS System Panel', bytes.fromhex('121212'), bytes.fromhex('dce0e7'))
    keys('pgdn')
    text('diagnostics', 202, 419, 'Diagnostics', bytes.fromhex('121212'), bytes.fromhex('f0f0f0'))
    click(570, 459)
    move(975, 560)
    text('heading', 336, 352, 'HDD Info')
    text('serial', 552, 434, SERIAL)
    text('capacity', 552, 454, str(sectors))
    text('sector-size', 552, 474, '512')
    text('volume-0', 400, 557, str(volumes['PARTITION_STARTS'][0]))
    text('volume-1', 400, 573, str(volumes['PARTITION_STARTS'][1]))

    path('f3', 'ident.nfo')
    text('ata-model', 552, 418, 'Fixture ATA Device')
    text('ata-capacity', 552, 490, str(CAPACITY))
    path('f2', 'copy.nfo')
    text('ata-saved', 336, 623, 'Dump saved.')
    path('f4', 'health.smt')
    text('smart-current', 376, 430, '100')
    text('smart-worst', 440, 430, '95')
    text('smart-threshold', 488, 430, '36')
    text('smart-raw', 528, 430, '0123456789AB')
    path('f4', 'bad.smt')
    text('bad-checksum', 336, 623, 'Could not load the dump. Check its length and checksum.')
    text('retained-smart', 528, 430, '0123456789AB')
    path('f2', 'copy.smt')
    text('smart-saved', 336, 623, 'Dump saved.')
    keys('1', 'f5')
    text('refreshed', 552, 434, SERIAL)

    prefix, partitions = volumes['read_partitions'](disk)
    fs = volumes['Fat32'](partitions[0])
    for file, original in (('/COPY.NFO', 'IDENT.NFO'), ('/COPY.SMT', 'HEALTH.SMT')):
        if fs.read(file) != payloads[original]:
            raise ValueError(f'{file} did not retain the original file bytes')
    if prefix[510:512] != b'\x55\xaa':
        raise ValueError('MBR signature changed during report writes')
    print('PASS: device serial and capacity, two MBR volumes, ATA and SMART read/save, checksum rejection')


def check(art, bin_dir):
    art.mkdir(parents=True, exist_ok=True)
    disk, payloads, sectors = fixture(art)
    esp = launcher['make_esp'](str(art), str(bin_dir))
    args = SimpleNamespace(qemu='qemu-system-x86_64', mem=128, cpu='qemu64,+popcnt',
                           disk=str(disk), desktop=True, display='none')
    argv = launcher['qemu_argv'](args, str(art), esp)
    index = argv.index('virtio-blk-pci-transitional,drive=blk0')
    argv[index] += f',serial={SERIAL}'
    with (art / 'qemu.log').open('w') as log:
        proc = subprocess.Popen(argv, cwd=art, stdout=log, stderr=subprocess.STDOUT)
        try:
            check_desktop(art, disk, payloads, sectors)
        finally:
            if proc.poll() is None:
                proc.terminate()
            proc.wait(timeout=15)


def check_live(art, bin_dir, reject_sata_change=False):
    here = Path(__file__).with_name
    hw = runpy.run_path(str(here('check-hardware-boot.py')))
    desktop = runpy.run_path(str(here('demo-session.py')))
    art.mkdir(parents=True, exist_ok=True)
    source = REPO/'build/fs-v1/disk-desktop.img'
    disks = (art/'sata.img', art/'ide.img')
    for disk in disks:
        shutil.copyfile(source, disk)
    drives = tuple(f'if=none,id=data{i},format=raw,file={disk}' for i, disk in enumerate(disks))
    devices = ('ich9-ahci,id=sata', 'ide-hd,bus=sata.0,drive=data0,model=SMART-SATA',
               'ide-hd,bus=ide.0,unit=1,drive=data1,model=SMART-IDE')
    serial = art/'serial.log'
    if reject_sata_change:
        feature = '        mov     ecx,r12d\n        xor     r8d,r8d'
        # Ask the actual AHCI device to reject a SMART feature while the
        # normal UI and syscall both request a valid setting change.
        bin_dir = hw['fixture_kernel'](art/'fixture', bin_dir, [
            ('drivers/block/ata-smart.inc', feature, '''        mov     ecx,r12d
        cmp     ecx,ATA_SMART_DISABLE
        jne     .fixture_feature
        mov     ecx,0xff
.fixture_feature:
        xor     r8d,r8d'''),
        ])

    with hw['machine'](art, bin_dir, source, memory=256, serial=f'file:{serial}', devices=devices, drives=drives):
        hw['wait_frame'](art, 'boot', lambda _: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
        d = desktop['Desktop'](art)
        d.click(32, 754)
        d.click(100, 699)
        for key in (*'hddinfo', 'ret'):
            d.key(key)

        def text(label, x, y, value):
            hw['text'](art, label, x, y, value, '142537', 'ffffff')

        def save(volume, name, extension):
            for key in ('f2', str(volume), 'shift-semicolon', 'slash', *name, 'dot', *extension, 'ret'):
                d.key(key)
            text(f'{name}-{extension}-saved', 336, 623, 'Dump saved.')

        text('ram-disk', 552, 414, 'Firmware RAM disk (volatile)')
        for volume, (prefix, transport) in enumerate((('sata','SATA (AHCI DMA)'), ('ide','PCI IDE (ATA DMA)')), 1):
            d.key('f6')
            text(f'{prefix}-transport', 552, 414, transport)
            d.key('2')
            text(f'{prefix}-identify', 552, 418, 'SMART-'+prefix.upper())
            save(volume, prefix, 'nfo')
            d.key('3')
            text(f'{prefix}-health', 704, 411, 'SMART health: passed')
            text(f'{prefix}-attributes', 336, 430, '1')
            save(volume, prefix, 'smt')
            d.key('f7')
            text(f'{prefix}-confirm', 336, 623, 'Disable SMART on this disk?')
            d.key('esc')
            d.key('f5')
            text(f'{prefix}-canceled', 704, 411, 'SMART health: passed')
            d.key('f7')
            d.key('ret')
            if prefix == 'sata' and reject_sata_change:
                text('sata-command-rejected', 336, 623, 'The disk rejected the SMART change.')
                d.key('f5')
                text('sata-still-enabled', 704, 411, 'SMART health: passed')
                save(volume, 'retry', 'smt')
                break
            text(f'{prefix}-disabled', 704, 411, 'SMART disabled')
            d.key('f7')
            text(f'{prefix}-enable-confirm', 336, 623, 'Enable SMART on this disk?')
            d.key('ret')
            text(f'{prefix}-enabled', 704, 411, 'SMART health: passed')
            d.key('1')

    for prefix, disk in zip(('sata',) if reject_sata_change else ('sata','ide'), disks):
        volume = volumes['Fat32'](disk.read_bytes())
        identify = word_swap(volume.read(f'/{prefix.upper()}.NFO'))
        assert len(identify) == 512
        assert word_swap(identify[54:94]).rstrip() == ('SMART-'+prefix.upper()).encode()
        smart = word_swap(volume.read(f'/{prefix.upper()}.SMT'))
        assert len(smart) == 1024 and not (sum(smart[:512]) % 256 or sum(smart[512:]) % 256)
        assert smart[2] == 1 and smart[514] == 1
        if reject_sata_change:
            assert volume.read('/RETRY.SMT') == volume.read('/SATA.SMT')
            print('PASS: a rejected AHCI SMART command leaves health queries and FAT32 writes usable')
            return
    print('PASS: live AHCI and PCI IDE IDENTIFY, SMART health and capture, canceled and confirmed controls')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    parser.add_argument('--bin-dir', required=True, type=Path)
    parser.add_argument('--live', action='store_true', help='exercise actual IDE and AHCI SMART commands')
    parser.add_argument('--reject-sata-change', action='store_true', help='inject an AHCI SMART command rejection')
    options = parser.parse_args()
    if options.reject_sata_change and not options.live:
        parser.error('--reject-sata-change requires --live')
    if options.live:
        check_live(options.art_dir.resolve(), options.bin_dir.resolve(), options.reject_sata_change)
    else:
        check(options.art_dir.resolve(), options.bin_dir.resolve())
