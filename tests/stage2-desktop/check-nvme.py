#!/usr/bin/env python3
"""Boot, save, cold-read and check real PCI NVMe queue traffic on scratch disks."""
import argparse
import binascii
from pathlib import Path
import runpy
import struct
import tempfile
import time
from uuid import UUID

HERE = Path(__file__).resolve().parent
USB = runpy.run_path(str(HERE / 'check-usb-storage.py'))
HW = USB['hardware']
ROOT = HW['REPO']
Fat32 = USB['volumes']['Fat32']
TRACE = ('pci_nvme_get_log', 'pci_nvme_create_sq', 'pci_nvme_create_cq', 'pci_nvme_read',
         'pci_nvme_write', 'pci_nvme_flush_ns')


def make_disk(disk, payload, block):
    # Test 64-bit sector arithmetic with a sparse disk above 2 TiB.
    start = 2048 if block == 512 else (1 << 29) + 256
    length = len(payload) // block
    assert length * block == len(payload)
    mbr = bytearray(512)
    mbr[510:] = b'\x55\xaa'
    with disk.open('wb') as f:
        if block == 512:
            struct.pack_into('<B3xB3xII', mbr, 446, 0, 12, start, length)
        else:
            last = start + length + 256
            struct.pack_into('<B3xB3xII', mbr, 446, 0, 0xee, 1, last)
            entries = bytearray(16384)
            guid = UUID('ebd0a0a2-b9e5-4433-87c0-68b6b72699c7').bytes_le
            struct.pack_into('<16s16sQQQ', entries, 0, guid, UUID(int=7).bytes_le,
                             start, start + length - 1, 0)
            for local, peer, table in ((1, last, 2), (last, 1, last - 4)):
                header = bytearray(block)
                struct.pack_into('<8sIIIIQQQQ16sQIII', header, 0, b'EFI PART', 0x10000,
                                 92, 0, 0, local, peer, 6, last - 5, UUID(int=13).bytes_le,
                                 table, 128, 128, binascii.crc32(entries))
                struct.pack_into('<I', header, 16, binascii.crc32(header[:92]))
                f.seek(local * block)
                f.write(header)
                f.seek(table * block)
                f.write(entries)
        f.seek(0)
        f.write(mbr)
        f.seek(start * block - block)
        f.write(b'G' * block)
        f.write(payload)
        f.write(b'Z' * block)
    return start * block


def devices(disks):
    drives, devices = [], []
    for i, (host, nsid, disk, block) in enumerate(disks):
        if not any(d.startswith('nvme,id=' + host + ',') for d in devices):
            devices.append(f'nvme,id={host},serial=NEC8-{host},max_ioqpairs=1')
        drives.append(f'if=none,id=drive{i},format=raw,file={disk}')
        devices.append(f'nvme-ns,bus={host},nsid={nsid},drive=drive{i},'
                       f'logical_block_size={block},physical_block_size={block}')
    return dict(devices=devices, drives=drives)


def boot(art, serial, primary):
    end = time.monotonic() + 55
    while time.monotonic() < end:
        log = serial.read_text(errors='replace') if serial.exists() else ''
        if 'K64-FOUNDATION-OK' in log:
            if primary:
                assert 'K64-NVME-DISK-OK' in log, log
            return
        if 'foundation:' in log and 'failed' in log:
            break
        time.sleep(.1)
    raise AssertionError(log[-950:] + (art/'qemu.log').read_text()[-700:])


def filename(art, shortcut, medium):
    USB['keys'](art, shortcut, 'slash', *'nvme', str(medium), 'slash', '1',
                'slash', *'record', 'dot', *'txt', 'ret')


def check_health(art, size):
    desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop'](art)
    desktop.click(32, 754)
    desktop.click(100, 699)
    USB['keys'](art, *'hddinfo', 'ret')

    def text(tag, x, y, value):
        HW['text'](art, tag, x, y, value, '142537', 'ffffff')

    text('transport', 552, 414, 'PCI Express NVMe')
    text('serial', 552, 434, 'NEC8-n0')
    text('depth', 552, 494, '16')
    USB['keys'](art, '3')
    text('nsid', 552, 414, '9')
    text('lba', 552, 434, str(size))
    text('health', 336, 458, 'NVMe controller health')
    text('warning', 552, 478, '0')
    text('media-errors', 552, 598, '0')
    USB['keys'](art, 'esc')
    desktop.move(517, 387)
    time.sleep(.3)


def check(work, bin_dir):
    source = ROOT / 'build/fs-v1/disk-desktop.img'
    payload = source.read_bytes()
    disks = [('n0', 1, work/'first.raw', 512), ('n0', 9, work/'second.raw', 4096),
             ('n1', 3, work/'third.raw', 512)]
    offsets = [make_disk(disk, payload, size) for _, _, disk, size in disks]
    blank = work / 'empty.raw'
    with blank.open('wb') as f:
        f.truncate(8 << 20)
    # Skip a blank namespace when selecting the root. The next NSID is sparse.
    for i in (0, 1):
        art = work / f'root{i}'
        serial = art/'serial.log'
        host, ns, disk, size = disks[i]
        layout = [(host, 1, blank, 512), (host, 9, disk, size)]
        with HW['machine'](art, bin_dir, memory=256, serial=f'file:{serial}',
                           trace=TRACE, **devices(layout)):
            boot(art, serial, True)
            check_health(art, size)
            USB['open_tinypad'](art)
            USB['keys'](art, *f'persist{i}')
            filename(art, 'f2', 0)
            USB['status'](art, 'saved', 'Saved.')
        trace = (art/'qemu.log').read_text()
        # Exclude OVMF's own reads and queue configuration.
        start = next(line for line in trace.splitlines()
                     if line.startswith('pci_nvme_create_cq') and 'qsize=15,' in line)
        trace = trace[trace.index(start):]
        for event in TRACE:
            assert event in trace, (event, trace[-500:])
        assert trace.count('pci_nvme_read') > 32
        assert trace.rfind('pci_nvme_flush_ns') > trace.rfind('pci_nvme_write')
        print(f'PASS boot past empty namespace, {size}-byte LBAs, health log, queue wraps, write and flush')
    art = work/'external'
    serial = art/'serial.log'
    with HW['machine'](art, bin_dir, source, memory=256, cpus=4, serial=f'file:{serial}',
                       trace=TRACE, **devices(disks)):
        boot(art, serial, False)
        USB['open_tinypad'](art)
        for i in (0, 1):
            filename(art, 'f3', i)
            USB['contents'](art, f'cold{i}', f'persist{i}')
        filename(art, 'f4', 2)
        USB['status'](art, 'saved', 'Saved.')
    for i, (_, _, disk, block) in enumerate(disks):
        with disk.open('rb') as f:
            f.seek(offsets[i] - block)
            assert f.read(block) == b'G' * block
            raw = f.read(len(payload))
            assert f.read(block) == b'Z' * block
        assert raw[:512] == payload[:512]
        assert Fat32(raw, long_names=True).read('/RECORD.TXT').rstrip(b'\r\n') == (
            b'persist0' if not i else b'persist1')
    assert not any(blank.read_bytes())
    print('PASS cold read, sparse NSIDs, two NVMe controllers, GPT above 2 TiB and FAT32 isolation')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--work', type=Path)
    args = parser.parse_args()
    if args.work:
        args.work.mkdir(parents=True, exist_ok=True)
        check(args.work.resolve(), args.bin_dir.resolve())
    else:
        with tempfile.TemporaryDirectory(prefix='k64-nvme.', dir='/tmp') as tmp:
            check(Path(tmp), args.bin_dir.resolve())
