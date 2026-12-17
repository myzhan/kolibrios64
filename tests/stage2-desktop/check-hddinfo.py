#!/usr/bin/env python3
"""Verify HDD Info with a real VirtIO serial and original-format ATA dumps."""

import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import shutil
import time
from types import SimpleNamespace

from fixture_manifest import fixture_manifest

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
    # Include disjoint supported/enabled masks, 4 KiB logical sectors,
    # 8 KiB physical sectors and a capacity beyond the 32-bit range.
    for word, value in {1: 16383, 3: 16, 6: 63, 47: 0x8010, 59: 0x108, 63: 0x207, 64: 3,
                        75: 31, 78: 6, 79: 4, 80: 0x1f0, 82: 0x4021, 83: 0x4400,
                        84: 0x4003, 85: 0x4001, 86: 0x400, 87: 0x4001, 88: 0x203f,
                        94: 0x7f81, 98: 0x5678, 99: 0x1234, 106: 0x7001, 117: 2048,
                        217: 1, 222: 0x1000}.items():
        struct.pack_into('<H', identify, word * 2, value)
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
    for slot, attribute in ((2, 194), (3, 255), (29, 250)):
        struct.pack_into('<BHBB', data, 2+slot*12, attribute, 2, 85, 73)
    thresholds[26:28] = bytes((5, 36))
    data[511] = -sum(data) & 255
    thresholds[511] = -sum(thresholds) & 255
    payloads = {'IDENT.NFO': word_swap(identify),
                'HEALTH.SMT': word_swap(data + thresholds)}
    broken = bytearray(payloads['HEALTH.SMT'])
    broken[20] ^= 1
    payloads['BAD.SMT'] = broken
    files = fixture_manifest(builder, REPO / 'user/desktop-manifest.json')
    manifest = {path: files[path] for path in
                ('/PROGRAMS/SYSPANEL.BIN', '/PROGRAMS/HDDINFO.BIN')}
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
            frame = runtime['logical_capture'](art, 'hdd-current.ppm')
            return runtime['crop'](frame, x, y, len(value) * 8, 16) == glyphs

        wait(label, probe)

    def classic(label, x, y, value):
        font = (REPO / 'kernel/desktop/assets/classic-font.raw').read_bytes()
        expected = b''.join(INK if font[ord(c)*9+j] & (1 << i) else WHITE
                            for j in range(9) for c in value for i in range(6))
        wait(label, lambda: runtime['crop'](runtime['logical_capture'](art, 'hdd-current.ppm'),
                                             x, y, len(value)*6, 9) == expected)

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
    text('diagnostics', 172, 419, 'Diagnostics', bytes.fromhex('121212'), bytes.fromhex('f0f0f0'))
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
    keys('4')
    text('ata-transport', 760, 430, 'Serial')
    text('ata-chs', 760, 448, '16383/16/63')
    text('ata-logical', 760, 520, '4096')
    text('ata-physical', 760, 538, '8192')
    text('ata-mib', 760, 556, str(CAPACITY // 256))
    text('ata-drq', 760, 592, '8')
    keys('pgdn')
    text('ata-queue', 760, 430, '32')
    text('ata-versions', 760, 448, '4,5,6,7,8')
    text('ata-mwdma', 760, 484, '0,1,2')
    text('ata-selected', 760, 502, '1')
    text('ata-udma', 760, 538, '5')
    text('ata-rotation', 760, 574, 'Solid state')
    click(919, 359)
    move(975, 560)
    text('ata-acoustic', 760, 484, '127')
    text('ata-granularity', 760, 574, str(0x12345678))
    keys('end')
    text('ata-ratio', 760, 466, '2')
    text('ata-exponent', 760, 484, '1')
    keys('5')
    classic('cache', 336, 578, 'volatile write cache')
    text('cache-supported', 760, 574, 'Yes')
    text('cache-disabled', 860, 574, 'No')
    keys('right')
    classic('smart-feature', 336, 470, 'SMART feature set')
    text('smart-enabled', 860, 466, 'Yes')
    keys('end')
    text('sata-supported', 760, 448, 'Yes')
    text('sata-disabled', 860, 448, 'No')
    path('f2', 'copy.nfo')
    text('ata-saved', 336, 623, 'Dump saved.')
    keys('6')
    classic('control-identify', 522, 481, '/copy.nfo')
    click(486, 519)
    text('control-load', 336, 617, 'Open original SMART dump', INK, bytes.fromhex('e6ebef'))
    keys('slash', *'health', 'dot', *'smt', 'ret')
    text('smart-current', 376, 430, '100')
    text('smart-worst', 440, 430, '95')
    text('smart-threshold', 488, 430, '36')
    text('smart-raw', 528, 430, '0123456789AB')
    classic('smart-name', 632, 434, 'Reallocated Sector Count')
    classic('smart-temperature', 632, 452, 'Temperature')
    classic('smart-unknown', 632, 470, '?')
    classic('smart-last', 632, 488, 'Read Error Retry Rate')
    path('f4', 'bad.smt')
    text('bad-checksum', 336, 623, 'Could not load the dump. Check its length and checksum.')
    text('retained-smart', 528, 430, '0123456789AB')
    keys('6')
    classic('control-smart-path', 522, 517, '/health.smt')
    classic('control-preserves-identify', 522, 481, '/copy.nfo')
    click(426, 519)
    keys('slash', *'copy', 'dot', *'smt', 'ret')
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
    (art / 'serial.log').unlink(missing_ok=True)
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
    if os.environ.get('K64_TEST_DESKTOP_MANIFEST'):
        source = art/'desktop.img'
        manifest = fixture_manifest(builder, REPO / 'user/desktop-manifest.json')
        source.write_bytes(builder['build_image'](manifest=manifest)[0])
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

    with hw['machine'](art, bin_dir, source, memory=256, serial=f'file:{serial}',
                       devices=devices, drives=drives, trace=('ide_bus_exec_cmd', 'ide_dma_cb')):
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
            d.key('6')
            d.click(620, 429)
            d.move(974, 560)
            text(f'{prefix}-confirm', 336, 623, 'Disable SMART on this disk?')
            d.key('esc')
            d.key('3')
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
