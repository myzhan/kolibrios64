#!/usr/bin/env python3
"""Exercise read-only and persistent FAT32 writes on a USB BOT disk."""

import argparse
from contextlib import contextmanager
from pathlib import Path
import runpy
import struct
import time

REPO = Path(__file__).resolve().parents[2]
hardware = runpy.run_path(str(Path(__file__).with_name('check-hardware-boot.py')))
volumes = runpy.run_path(str(Path(__file__).with_name('check-volumes.py')))
builder = volumes['builder']
SENTINEL = 'USB disk read through BOT'
UPDATED = SENTINEL + 'X'
DEVICES = (
    'qemu-xhci,id=xhci',
    'usb-kbd,bus=xhci.0,port=1',
    'usb-mouse,bus=xhci.0,port=2',
    'usb-storage,id=botdrive,bus=xhci.0,port=3,drive=usbdata',
)


def keys(art, *names):
    for key in names:
        hardware['monitor'](art, f'sendkey {key} 40')
        time.sleep(0.10)


@contextmanager
def boot(art, bin_dir, disk, *, readonly=False):
    serial = art / 'serial.log'
    access = 'on' if readonly else 'off'
    drives = (f'if=none,id=usbdata,format=raw,cache=writeback,readonly={access},file={disk}',)
    with hardware['machine'](art, bin_dir, machine='pc,i8042=off',
                             serial=f'file:{serial}', devices=DEVICES, drives=drives):
        def ready(_frame):
            return serial.exists() and b'K64-FOUNDATION-OK' in serial.read_bytes()

        hardware['wait_frame'](art, 'boot', ready)
        messages = serial.read_text().splitlines()
        for marker in ('K64-USB-HID-OK', 'K64-USB-DISK-OK', 'K64-FS-OK'):
            if marker not in messages:
                raise ValueError(f'missing {marker}')
        yield


def open_tinypad(art):
    monitor = hardware['monitor']
    x, y = 517, 387
    while (x, y) != (34, 92):
        dx = min(100, max(-100, 34 - x))
        dy = min(100, max(-100, 92 - y))
        monitor(art, f'mouse_move {dx} {dy}')
        x += dx
        y += dy
        time.sleep(0.09)
    for state in (1, 0, 1, 0):
        monitor(art, f'mouse_button {state}')
        time.sleep(0.10)
    hardware['text'](art, 'tinypad', 204, 234, 'Untitled', 'ade8f4', '182532')


def filename(art, shortcut, basename):
    keys(art, shortcut, 'slash', *basename, 'dot', *'txt', 'ret')


def contents(art, name, value):
    hardware['text'](art, name, 206, 269, value, 'e9edf2', '263b4c', rows=14)


def status(art, name, value):
    hardware['text'](art, name, 204, 499, value, 'ade8f4', '182532')


def check_reset_recovery(art, bin_dir, disk, volume):
    entry = volume.resolve('/USBTEST.TXT')
    lba = volume.cluster_off(entry.cluster) // 512
    wire_lba = int.from_bytes(lba.to_bytes(4, 'big'), 'little')
    command = '        cmp     dword [usb_bot_csw], USB_BOT_CSW_SIG'
    fixture = hardware['fixture_kernel'](art, bin_dir, [
        ('drivers/usb/xhci-data.inc', 'usb_bot_csw:      db 13 dup 0',
         'usb_test_bad_csw: db 0\nusb_bot_csw:      db 13 dup 0'),
        ('drivers/usb/mass-storage-bot.inc', command, f'''
        cmp     byte [usb_bot_cbw + USB_BOT_CDB], SCSI_READ10
        jne     .check_signature
        cmp     dword [usb_bot_cbw + USB_BOT_CDB + 2], {wire_lba}
        jne     .check_signature
        cmp     byte [usb_test_bad_csw], 0
        jne     .check_signature
        mov     byte [usb_test_bad_csw], 1
        mov     dword [usb_bot_csw], 0
.check_signature:
{command}'''),
    ])
    qemu = art / 'qemu'
    with boot(qemu, fixture, disk, readonly=True):
        open_tinypad(qemu)
        filename(qemu, 'f3', 'usbtest')
        status(qemu, 'bad-csw-rejected', 'Could not open')
        filename(qemu, 'f3', 'usbtest')
        contents(qemu, 'next-read-recovers', SENTINEL)
    print('PASS: malformed CSW fails that read and BOT reset restores the next read')


def check(art, bin_dir, fault_recovery=False):
    art.mkdir(parents=True, exist_ok=True)
    data = art / 'USBTEST.TXT'
    data.write_text(SENTINEL + '\n', encoding='ascii')
    manifest = builder['load_manifest'](REPO / 'user/desktop-manifest.json')
    manifest['/USBTEST.TXT'] = str(data)
    # Exercise an external FAT larger than the diagnostic cache.
    raw_image, geometry = builder['build_image'](size_mib=70, manifest=manifest)
    image = bytearray(raw_image)
    root = geometry['root_start']
    entries = range(root, root + geometry['root_sectors'] * 512, 32)
    sentinel = next(offset for offset in entries if image[offset:offset + 11] == b'USBTEST TXT')
    # The builder protects bundled files. Exercise the medium's write policy
    # with a regular writable application file.
    image[sentinel + 11] &= ~builder['ATTR_READ_ONLY']

    # Put the file above cluster 65535 so both halves of the directory
    # cluster number and a distant FAT sector are exercised by real I/O.
    high_cluster = 0x10001
    low_cluster = struct.unpack_from('<H', image, sentinel + 26)[0]
    cluster_bytes = geometry['cluster_bytes']
    old_data = geometry['data_start'] + (low_cluster - 2) * cluster_bytes
    new_data = geometry['data_start'] + (high_cluster - 2) * cluster_bytes
    image[new_data:new_data + cluster_bytes] = image[old_data:old_data + cluster_bytes]
    image[old_data:old_data + cluster_bytes] = bytes(cluster_bytes)
    struct.pack_into('<H', image, sentinel + 20, high_cluster >> 16)
    struct.pack_into('<H', image, sentinel + 26, high_cluster & 0xffff)
    for mirror in range(builder['NUM_FATS']):
        fat = geometry['fat_start'] + mirror * geometry['spf'] * 512
        struct.pack_into('<I', image, fat + low_cluster * 4, 0)
        struct.pack_into('<I', image, fat + high_cluster * 4, builder['FAT32_EOC'])

    volume = volumes['Fat32'](image)
    free = sum(volume.fat_entry(cluster) == 0 for cluster in range(2, volume.clusters + 2))
    info_sector, backup_boot = struct.unpack_from('<HH', image, 48)
    info_offsets = [info_sector * 512, (backup_boot + info_sector) * 512]
    for offset in info_offsets:
        struct.pack_into('<II', image, offset + 488, free, low_cluster)

    disk = art / 'readonly.img'
    disk.write_bytes(image)
    if fault_recovery:
        check_reset_recovery(art, bin_dir, disk, volume)
        return
    ro = art / 'ro'
    with boot(ro, bin_dir, disk, readonly=True):
        open_tinypad(ro)
        filename(ro, 'f3', 'usbtest')
        contents(ro, 'file-from-usb', SENTINEL)
        keys(ro, 'f2')
        status(ro, 'write-denied', 'Could not save.')
        hardware['monitor'](ro, 'device_del botdrive')
        time.sleep(0.2)
        filename(ro, 'f3', 'usbtest')
        status(ro, 'media-gone', 'Could not open')
    if disk.read_bytes() != bytes(image):
        raise ValueError('the read-only USB source image changed')
    print('PASS: a read-only USB disk rejects saves and detects removal')

    disk = art / 'writable.img'
    disk.write_bytes(image)
    first = art / 'rw'
    with boot(first, bin_dir, disk):
        open_tinypad(first)
        filename(first, 'f3', 'usbtest')
        contents(first, 'before-write', SENTINEL)
        keys(first, 'end', 'shift-x')
        contents(first, 'before-save', UPDATED)
        keys(first, 'f2')
        status(first, 'saved', 'Saved.')
        filename(first, 'f4', 'usbcopy')
        status(first, 'saved-copy', 'Saved.')
    written = disk.read_bytes()
    if written == image:
        raise ValueError('a successful save left the writable USB image unchanged')
    for offset in info_offsets:
        expected = bytearray(image[offset:offset + 512])
        struct.pack_into('<II', expected, 488, 0xffffffff, 0xffffffff)
        if written[offset:offset + 512] != expected:
            raise ValueError('FAT allocation left stale FSInfo hints or modified unrelated bytes')

    reboot = art / 'next'
    with boot(reboot, bin_dir, disk):
        open_tinypad(reboot)
        filename(reboot, 'f3', 'usbtest')
        contents(reboot, 'overwrite-persisted', UPDATED)
        filename(reboot, 'f3', 'usbcopy')
        contents(reboot, 'new-file-persisted', UPDATED)
    print('PASS: a cold boot reopens both the updated file and its new copy')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    parser.add_argument('--bin-dir', required=True, type=Path)
    parser.add_argument('--fault-recovery', action='store_true',
                        help='inject one invalid USB BOT status in an isolated kernel')
    options = parser.parse_args()
    check(options.art_dir.resolve(), options.bin_dir.resolve(), options.fault_recovery)
