#!/usr/bin/env python3
"""Check device isolation across three PCI VirtIO block disks."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
USB = runpy.run_path(str(HERE / 'check-usb-storage.py'))
HW = USB['hardware']
ROOT = HW['REPO']
BUILDER = USB['builder']
FAT32 = USB['volumes']['Fat32']
SENTINEL = b'VirtIO read-only disk'
SERIALS = ('VIRTIO-FIRST', 'VIRTIO-READONLY', 'VIRTIO-LAST')
QUEUES = (64, 128, 256)


def check(bin_dir, external, transport):
    source = ROOT / 'build/fs-v1/disk-desktop.img'
    with tempfile.TemporaryDirectory(prefix='k64-vdisks-') as folder:
        work = Path(folder)
        art = work / 'vm'
        serial = art / 'serial.log'
        disks = [work / f'data{i}.raw' for i in range(3)]
        marker = work / 'ro.txt'
        marker.write_bytes(SENTINEL)
        manifest = BUILDER['load_manifest'](ROOT / 'user/desktop-manifest.json')
        manifest['/RO.TXT'] = marker
        readonly = BUILDER['build_image'](manifest=manifest)[0]
        image = source.read_bytes()
        drives = []
        devices = []
        uses_mmio = [transport == 'modern' or (transport == 'mixed' and i != 0) for i in range(3)]

        def model(modern):
            return 'virtio-blk-pci-' + ('non-transitional' if modern else 'transitional')
        for i, disk in enumerate(disks):
            disk.write_bytes(readonly if i == 1 else image)
            # Size is reported from the hardware, not from the volume BPB.
            with disk.open('r+b') as handle:
                handle.truncate(disk.stat().st_size + i * 1024 * 1024)
            drives.append(f'if=none,id=v{i},format=raw,readonly={"on" if i == 1 else "off"},file={disk}')
            slot = 9 + i
            devices.append(f'{model(uses_mmio[i])},addr={slot:#x},drive=v{i},'
                           f'serial={SERIALS[i]},queue-size={QUEUES[i]}')
        blank = work / 'blank.raw'
        with blank.open('wb') as handle:
            handle.truncate(4 * 1024 * 1024)
        drives.append(f'if=none,id=blank,format=raw,file={blank}')
        # A probed disk with no filesystem must not consume the next disk's DMA slot.
        devices.insert(0, f'{model(transport != "legacy")},addr=0x8,drive=blank,serial=IGNORE-ME')
        volume_base = int(not external)
        first, middle, last = (str(volume_base + i) for i in range(3))
        keys = USB['keys']

        def file_keys(shortcut, volume, name):
            keys(art, shortcut, volume, 'shift-semicolon', 'slash', *name, 'dot', *'txt', 'ret')

        machine = 'q35' if transport == 'modern' else 'pc'
        # Keep the implicit QEMU ATAPI tray out of this VirtIO device list.
        with HW['machine'](art, bin_dir, None if external else source, machine=machine,
                           memory=256, serial=f'file:{serial}', drives=drives, devices=devices,
                           nodefaults=True):
            HW['wait_frame'](art, 'boot',
                             lambda _: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
            USB['open_tinypad'](art)
            keys(art, 'a')
            file_keys('f4', first, 'multi')
            USB['status'](art, 'save-first', 'Saved.')
            keys(art, 'c')
            file_keys('f4', last, 'multi')
            USB['status'](art, 'save-last', 'Saved.')
            file_keys('f3', first, 'multi')
            USB['contents'](art, 'read-first', 'a')
            file_keys('f3', last, 'multi')
            USB['contents'](art, 'read-last', 'ac')
            file_keys('f3', middle, 'ro')
            USB['contents'](art, 'read-only', SENTINEL.decode('ascii'))
            keys(art, 'end', 'x', 'f2')
            USB['status'](art, 'write-denied', 'Could not save.')
            keys(art, 'esc', 'ret')

            ui = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop'](art)
            ui.cursor = [34, 92]
            ui.click(32, 754)
            ui.click(100, 699)
            keys(art, *'hddinfo', 'ret')

            def hdd(label, y, value):
                HW['text'](art, label, 552, y, value, '142537', 'ffffff')

            if not external:
                hdd('boot-transport', 414, 'Firmware RAM disk (volatile)')
                keys(art, 'f6')
            for i, identity in enumerate(SERIALS):
                hdd(f'transport-{i}', 414, 'VirtIO block (PCI MMIO)' if uses_mmio[i] else 'VirtIO block (PCI)')
                hdd(f'serial-{i}', 434, identity)
                hdd(f'capacity-{i}', 454, str(disks[i].stat().st_size // 512))
                hdd(f'queue-{i}', 494, str(QUEUES[i]))
                hdd(f'access-{i}', 514, 'Read only' if i == 1 else 'Read / write')
                keys(art, 'f6')
            if external:
                hdd('cycle-to-boot', 434, SERIALS[0])
            else:
                hdd('cycle-to-boot', 414, 'Firmware RAM disk (volatile)')

        for i, expected in ((0, b'a'), (2, b'ac')):
            actual = FAT32(disks[i].read_bytes()).read('/MULTI.TXT').rstrip(b'\r\n')
            assert actual == expected, (i, actual)
        assert disks[1].read_bytes() == readonly + bytes(1024 * 1024)
        boot = 'external VirtIO boot' if external else 'firmware RAM disk boot'
        print(f'PASS: {boot}, {transport} VirtIO disks, skipped blank disk, isolated queues, writes and read-only access')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    parser.add_argument('--external', action='store_true', help='boot from the first VirtIO disk')
    parser.add_argument('--transport', choices=('legacy', 'modern', 'mixed'), default='legacy')
    args = parser.parse_args()
    check(args.bin_dir.resolve(), args.external, args.transport)
