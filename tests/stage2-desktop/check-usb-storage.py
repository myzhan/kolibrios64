#!/usr/bin/env python3
"""Exercise read-only and persistent FAT32 writes on a USB BOT disk."""

import argparse
from contextlib import contextmanager
import os
from pathlib import Path
import re
import runpy
import struct
import subprocess
import time

REPO = Path(__file__).resolve().parents[2]
hardware = runpy.run_path(str(Path(__file__).with_name('check-hardware-boot.py')))
volumes = runpy.run_path(str(Path(__file__).with_name('check-volumes.py')))
builder = volumes['builder']
SENTINEL = 'USB disk read through BOT'
UPDATED = SENTINEL + 'X'
REPLACEMENT = 'Replacement USB disk data'
DEVICES = (
    'qemu-xhci,id=xhci',
    'usb-kbd,bus=xhci.0,port=1',
    'usb-mouse,bus=xhci.0,port=2',
    'usb-storage,id=botdrive,bus=xhci.0,port=3,drive=usbdata',
)
HUB_DEVICES = (
    'qemu-xhci,id=xhci',
    'usb-hub,id=hub,bus=xhci.0,port=1,ports=4,port-power=on',
    'usb-kbd,bus=xhci.0,port=1.1,usb_version=1',
    'usb-hub,id=nested,bus=xhci.0,port=1.2,ports=3,port-power=on',
    'usb-mouse,bus=xhci.0,port=1.2.1,usb_version=1',
    'usb-storage,id=botdrive,bus=xhci.0,port=1.3,drive=usbdata',
)


def keys(art, *names):
    for key in names:
        hardware['monitor'](art, f'sendkey {key} 40')
        time.sleep(0.10)


def require_usb_input(serial):
    messages = serial.read_text().splitlines()
    for marker in ('K64-INPUT-OK', 'K64-USB-HID-OK'):
        if marker not in messages:
            raise ValueError(f'missing {marker} in {serial}')


@contextmanager
def boot(art, bin_dir, disk, *, readonly=False, hub=False, replacement=None):
    serial = art / 'serial.log'
    access = 'on' if readonly else 'off'
    drives = (f'if=none,id=usbdata,format=raw,cache=writeback,readonly={access},file={disk}',)
    if replacement is not None:
        drives += (f'if=none,id=usbnew,format=raw,file={replacement}',)
    with hardware['machine'](art, bin_dir, machine='pc,i8042=off',
                             serial=f'file:{serial}', devices=HUB_DEVICES if hub else DEVICES,
                             drives=drives):
        def ready(_frame):
            return serial.exists() and b'K64-FOUNDATION-OK' in serial.read_bytes()

        hardware['wait_frame'](art, 'boot', ready)
        require_usb_input(serial)
        messages = serial.read_text().splitlines()
        for marker in ('K64-USB-DISK-OK', 'K64-FS-OK'):
            if marker not in messages:
                raise ValueError(f'missing {marker}')
        yield


def open_icon(art, target_x, target_y):
    monitor = hardware['monitor']
    x, y = 517, 387
    while (x, y) != (target_x, target_y):
        dx = min(100, max(-100, target_x - x))
        dy = min(100, max(-100, target_y - y))
        monitor(art, f'mouse_move {dx} {dy}')
        x += dx
        y += dy
        time.sleep(0.09)
    for state in (1, 0, 1, 0):
        monitor(art, f'mouse_button {state}')
        time.sleep(0.10)


def open_tinypad(art):
    open_icon(art, 34, 92)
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
    command = '        cmp     dword [rbp+usb_bot_csw], USB_BOT_CSW_SIG'
    fixture = hardware['fixture_kernel'](art, bin_dir, [
        ('drivers/usb/mass-storage-bot.inc', 'USB_BOT_GET_MAX_LUN = 0x000100000000fea1',
         'USB_BOT_GET_MAX_LUN = 0x000100000000fda1'),  # Unsupported class request stalls EP0.
        ('drivers/usb/xhci-data.inc', 'xhci_tsc_hz:      dq 0',
         'usb_test_bad_csw: db 0\nxhci_tsc_hz:      dq 0'),
        ('drivers/usb/mass-storage-bot.inc', command, f'''
        cmp     byte [rbp+usb_bot_cbw + USB_BOT_CDB], SCSI_READ10
        jne     .check_signature
        cmp     dword [rbp+usb_bot_cbw + USB_BOT_CDB + 2], {wire_lba}
        jne     .check_signature
        cmp     byte [usb_test_bad_csw], 0
        jne     .check_signature
        mov     byte [usb_test_bad_csw], 1
        mov     dword [rbp+usb_bot_csw], 0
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
    print('PASS: EP0 STALL falls back to LUN 0 and BOT reset recovers a malformed CSW')


def check_superspeed(art, bin_dir):
    fixture = hardware['fixture_kernel'](art, bin_dir, [
        ('drivers/usb/xhci-enumeration.inc',
         '        jnz     .read_status           ; SuperSpeed link trained by hardware',
         '''        jz      .test_warm_reset
        cmp     r13d, 4                ; force recovery for the hotplug port only
        jne     .read_status
.test_warm_reset:'''),
        ('drivers/usb/xhci-bulk.inc', '        mov     [r9 + 4], eax',
         '''        cmp     ah, 15               ; QEMU advertises 16 packets per burst
        je      .test_burst_ok
        mov     eax, -1
        input_leave
        ret
.test_burst_ok:
        mov     [r9 + 4], eax'''),
    ])
    desktop = REPO / 'build/fs-v1/disk-desktop.img'
    guest = art / 'guest'
    serial = guest / 'serial.log'
    trace = guest / 'qemu.log'
    data = art / 'USBTEST.TXT'
    data.write_text(REPLACEMENT + '\n', encoding='ascii')
    replacement = art / 'replacement.img'
    replacement.write_bytes(builder['build_image'](manifest={'/USBTEST.TXT': str(data)})[0])
    drives = (f'if=none,id=usbdata,format=raw,file={desktop},snapshot=on',
              f'if=none,id=usbnew,format=raw,file={replacement}')
    devices = ('qemu-xhci,id=xhci,p2=4,p3=4', *DEVICES[1:])

    def configured_disks():
        endpoints = re.findall(r'usb_xhci_ep_enable slotid (\d+), epid ([34])\b',
                               trace.read_text())
        bulk_in = {slot for slot, endpoint in endpoints if endpoint == '3'}
        bulk_out = {slot for slot, endpoint in endpoints if endpoint == '4'}
        return bulk_in & bulk_out

    with hardware['machine'](guest, fixture, machine='pc,i8042=off',
                             serial=f'file:{serial}', devices=devices, drives=drives,
                             trace=('usb_xhci_port_reset', 'usb_xhci_ep_enable')):
        hardware['wait_frame'](guest, 'cold-boot', lambda _: serial.exists()
            and b'K64-FOUNDATION-OK' in serial.read_bytes())
        require_usb_input(serial)
        if 'K64-USB-DISK-OK' not in serial.read_text() or len(configured_disks()) != 1:
            raise ValueError('cold SuperSpeed disk did not configure both bulk endpoints')
        reply = hardware['monitor'](guest, 'device_add usb-storage,id=lateusb,bus=xhci.0,port=4,drive=usbnew')
        if 'Error:' in reply:
            raise ValueError(f'QEMU could not attach the SuperSpeed device: {reply}')
        hardware['wait_frame'](guest, 'hotplug-endpoints', lambda _: len(configured_disks()) == 2)
        open_tinypad(guest)
        keys(guest, 'f3', '1', 'shift-semicolon', 'slash', *'usbtest', 'dot', *'txt', 'ret')
        contents(guest, 'warm-reset-disk-read', REPLACEMENT)
        ss_resets = re.findall(r'usb_xhci_port_reset port ([34]), warm ([01])', trace.read_text())
        if ss_resets != [('4', '1')]:
            raise ValueError(f'expected only the hotplug port to warm-reset, got {ss_resets}')
    print('PASS: SuperSpeed cold attach skips reset, hotplug recovers with Warm Reset, and both BOT endpoints use Max Burst Size 15')


def check_late_media(art, bin_dir, disk):
    # The RAM disk and VirtIO disk occupy media 0 and 1. The first USB
    # insertion must create a third volume without upsetting either.
    desktop = REPO / 'build/fs-v1/disk-desktop.img'
    serial = art / 'serial.log'
    drives = (f'if=none,id=usbnew,format=raw,file={disk}',
              f'if=none,id=secondary,format=raw,file={desktop},snapshot=on')
    devices = (*DEVICES[:3], 'virtio-blk-pci-transitional,drive=secondary')
    with hardware['machine'](art, bin_dir, desktop, machine='pc,i8042=off',
                             serial=f'file:{serial}', devices=devices, drives=drives):
        hardware['wait_frame'](art, 'ramdisk-desktop',
            lambda _: serial.exists() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        require_usb_input(serial)
        reply = hardware['monitor'](art, 'device_add usb-storage,id=lateusb,bus=xhci.0,port=3,drive=usbnew')
        if 'Error:' in reply:
            raise ValueError(f'QEMU could not attach the new root disk: {reply}')
        hardware['wait_frame'](art, 'new-root-disk-enumerated',
            lambda _: b'flags=04' in serial.read_bytes())
        open_tinypad(art)
        path = ('2', 'shift-semicolon', 'slash', *'usbtest', 'dot', *'txt', 'ret')
        keys(art, 'f3', *path)
        contents(art, 'first-usb-mount-beside-virtio', REPLACEMENT)

        ui = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))['Desktop'](art)
        ui.cursor = [34, 92]
        ui.launch_files()
        # Files cascades from Tinypad by 128 pixels horizontally and 120 vertically.
        hardware['text'](art, 'usb-volume-listed', 476, 368, '2:', 'acbccd', '182532')
        ui.click(478, 374)
        ui.move(950, 660)
        hardware['text'](art, 'working-in-usb-volume', 332, 352, '2:/', 'ade8f4', '182532')
        hardware['monitor'](art, 'device_del lateusb')
        hardware['text'](art, 'files-selects-remaining-volume', 332, 352, '0:/', 'ade8f4', '182532')
        hardware['text'](art, 'removed-usb-volume-hidden', 476, 368, '  ', 'acbccd', '182532')
        keys(art, 'esc')
        keys(art, 'f3', *path)
        status(art, 'third-volume-no-longer-readable', 'Could not open')
    print('PASS: late USB disk mounts beside RAM/VirtIO and only its volume is retired')


def check_aliases(art, bin_dir, *, multiple_luns=False, removable=False, dual_hosts=False):
    art.mkdir(parents=True, exist_ok=True)
    probe = art / 'usbprobe.bin'
    fork = Path(os.environ.get('FASM2_DIR', str(REPO.parent / 'fasm2'))).resolve()
    assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    script = Path(__file__).with_name('usb-alias-probe.asm').resolve()
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", str(script), str(probe)],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)

    manifest = builder['load_manifest'](REPO / 'user/desktop-manifest.json')
    desktop = art / 'desktop.img'
    manifest['/PROGRAMS/USBPROBE.BIN'] = str(probe)
    desktop.write_bytes(builder['build_image'](manifest=manifest)[0])

    disk = art / 'original.img'
    replacement = art / 'replacement.img'
    sibling = art / 'sibling.img'
    readonly = art / 'readonly-lun.img'
    disks = [(disk, 'Alpha USB'), (replacement, 'Bravo USB'), (sibling, 'Charlie USB')]
    if multiple_luns:
        disks.append((readonly, 'Delta USB'))
    for target, label in disks:
        fixture = art / 'usbtest.txt'
        fixture.write_text(label + '\n', encoding='ascii')
        target.write_bytes(builder['build_image'](manifest={'/USBTEST.TXT': str(fixture)})[0])

    guest = art / 'guest'
    serial = guest / 'serial.log'
    drives = (f'if=none,id=usbdata,file={disk},format=raw',
              f'if=none,id=usbnew,file={replacement},format=raw',
              f'if=none,id=usbpeer,file={sibling},format=raw')
    if removable:
        drives = (f'if=none,id=usbpeer,file={sibling},format=raw', 'if=none,id=reader')
        devices = (*DEVICES[:3], 'usb-bot,id=botdrive,bus=xhci.0,port=3',
                   'scsi-hd,bus=botdrive.0,lun=0,drive=reader,removable=on',
                   'scsi-hd,bus=botdrive.0,lun=1,drive=usbpeer')
    elif multiple_luns:
        drives += (f'if=none,id=usbro,file={readonly},format=raw,readonly=on',)
        devices = (*DEVICES[:3], 'usb-bot,id=botdrive,bus=xhci.0,port=3',
                   'scsi-hd,bus=botdrive.0,lun=0,drive=usbdata',
                   'scsi-hd,bus=botdrive.0,lun=1,drive=usbpeer',
                   'scsi-hd,bus=botdrive.0,lun=2,drive=usbro')
    elif dual_hosts:
        # Deliberately collide root port numbers and the first SuperSpeed
        # slot on both controllers. A disconnect must not retire the peer.
        devices = (*DEVICES, 'qemu-xhci,id=secondary',
                   'usb-storage,id=peer,bus=secondary.0,port=3,drive=usbpeer')
    else:
        devices = (*DEVICES, 'usb-storage,id=peer,bus=xhci.0,port=4,drive=usbpeer')
    helpers = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
    with hardware['machine'](guest, bin_dir, desktop, machine='pc,i8042=off',
                             serial=f'file:{serial}', drives=drives, devices=devices):
        hardware['wait_frame'](guest, 'ready', lambda _: serial.exists()
                               and b'K64-FOUNDATION-OK' in serial.read_bytes())
        require_usb_input(serial)
        ui = helpers['Desktop'](guest)
        point = [(990, 24)]
        wallpaper = (REPO / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
        offset = 4 * (200 * 1024 + 13)
        expected = tuple(wallpaper[offset:offset + 3][::-1])
        background = ui.wait('desktop', lambda frame: helpers['pixels'](frame, point)
                             if helpers['pixels'](frame, [(13, 200)])[0] == expected else None)
        open_icon(guest, 854, 160)

        def command(text):
            special = {' ': 'spc', '/': 'slash', '.': 'dot', '-': 'minus', '>': 'shift-dot'}
            keys(guest, *(special.get(char, char) for char in text), 'ret')

        def line(name, label, *, query=None):
            expected = hardware['glyph_line'](label, b'\xe9\xed\xf2', b'\x10\x17\x1f')
            if query:
                command(query)
            retry_at = time.monotonic() + 2

            def visible(frame):
                nonlocal retry_at
                for row in range(17):
                    if hardware['crop'](frame, 204, 234 + 16 * row, len(label) * 8, 16) == expected:
                        return True
                if query and time.monotonic() >= retry_at:
                    command(query)
                    retry_at = time.monotonic() + 2
                return False

            hardware['wait_frame'](guest, name, visible)

        def change_medium(action):
            reply = hardware['monitor'](guest, action)
            if 'Error:' in reply:
                raise ValueError(f'QEMU could not change the medium: {reply}')

        line('console', '0:/> ')
        if removable:
            command('cat /usbhd0/1/usbtest.txt')
            line('empty-slot', 'Operation failed.')
            command('cat /usbhd1/1/usbtest.txt')
            line('sibling-with-empty-slot', 'Charlie USB')
            change_medium(f'change reader {disk} raw')
        line('partitions', '1/', query='ls -1 /usbhd0')
        command('echo write-check > /usbhd0/1/write.txt')
        command('cat /usbhd1/1/usbtest.txt')
        line('second-disk-present-at-boot', 'Charlie USB')
        command('echo sibling-check > /usbhd1/1/write.txt')
        if multiple_luns:
            command('cat /usbhd2/1/usbtest.txt')
            line('read-only-lun-present', 'Delta USB')
            command('echo forbidden > /usbhd2/1/write.txt')
            line('read-only-lun-protected', 'Operation failed.')
            command('run /programs/usbprobe.bin luns')
        elif removable:
            command('run /programs/usbprobe.bin card')
        else:
            command('run /programs/usbprobe.bin')
        ui.wait('probe holds both USB descriptors', lambda frame: helpers['pixels'](frame, point) != background)
        change_medium('eject reader' if removable else 'device_del botdrive')
        line('probe-verified-stale-handles', 'Exit status: 0')
        if not multiple_luns:
            command('cat /usbhd1/1/write.txt')
            line('second-disk-survives', 'sibling-check')

        if removable:
            change_medium(f'change reader {replacement} raw')
        elif dual_hosts:
            change_medium('device_add usb-storage,id=replacement,bus=secondary.0,port=4,drive=usbnew')
        else:
            change_medium('device_add usb-storage,id=replacement,bus=xhci.0,port=3,drive=usbnew')
        line('replacement-aliased', 'Bravo USB', query='cat /usbhd0/1/usbtest.txt')
        if dual_hosts:
            command('echo migrated > /usbhd0/1/moved.txt')
            line('replacement-write', 'migrated', query='cat /usbhd0/1/moved.txt')
            change_medium('device_del replacement')
            command('clear')
            line('secondary-peer-live', 'Charlie USB', query='cat /usbhd1/1/usbtest.txt')
        if removable:
            change_medium(f'change reader {disk} raw')
            line('direct-medium-change', 'Alpha USB', query='cat /usbhd0/1/usbtest.txt')

    assert volumes['Fat32'](disk.read_bytes()).read('/WRITE.TXT') == b'write-check\n\r'
    assert volumes['Fat32'](sibling.read_bytes()).read('/WRITE.TXT') == b'sibling-check\n\r'
    if dual_hosts:
        assert volumes['Fat32'](replacement.read_bytes()).read('/MOVED.TXT') == b'migrated\n\r'
        print('PASS: independent BOT writes, live peer handles and usbhd0 migration across xHCI hosts')
    elif removable:
        print('PASS: empty USB reader slot, card insertion, ejection, replacement and live sibling handles')
    elif multiple_luns:
        assert 'WRITE.TXT' not in {entry.name for entry in volumes['Fat32'](readonly.read_bytes()).root()}
        print('PASS: three LUNs on one BOT interface, per-LUN writes and protection, and stale handles')
    else:
        print('PASS: two BOT disks, isolated writes and removal, stale handles and alias reuse')


def check_large(art, bin_dir):
    """Exercise a GPT FAT32 partition entirely above the 32-bit LBA limit."""
    art.mkdir(parents=True, exist_ok=True)
    make_gpt = runpy.run_path(str(Path(__file__).with_name('check-ata.py')))['make_gpt']
    fixture = art / 'usbtest.txt'
    fixture.write_text(SENTINEL + '\n', encoding='ascii')
    manifest = builder['load_manifest'](REPO / 'user/desktop-manifest.json')
    manifest['/USBTEST.TXT'] = str(fixture)
    image = builder['build_image'](manifest=manifest)[0]
    lba = (1 << 32) + 2048
    offset = lba * 512
    disk = art / 'usb-large.raw'
    with disk.open('wb') as output:
        mbr = bytearray(512)
        struct.pack_into('<B3xB3xII', mbr, 446, 0, 0xee, 1, 0xffffffff)
        mbr[510:512] = b'\x55\xaa'
        output.write(mbr)
        output.seek(offset)
        output.write(image)
        make_gpt(output, lba, len(image) // 512)

    first = art / 'first'
    with boot(first, bin_dir, disk):
        open_tinypad(first)
        filename(first, 'f3', 'usbtest')
        contents(first, 'read-above-lba32', SENTINEL)
        keys(first, 'end', 'shift-x')
        contents(first, 'edited', UPDATED)
        keys(first, 'f4', 'slash', *'usbhd0', 'slash', '1', 'slash',
             *'upper', 'dot', *'txt', 'ret')
        status(first, 'written-above-lba32', 'Saved.')

    with disk.open('rb') as source:
        source.seek(offset)
        assert volumes['Fat32'](source.read(len(image))).read('/UPPER.TXT') == (UPDATED + '\n').encode()

    second = art / 'second'
    with boot(second, bin_dir, disk):
        open_tinypad(second)
        filename(second, 'f3', 'upper')
        contents(second, 'high-lba-persisted', UPDATED)
    print('PASS: USB-only GPT boot, read, write and cold reopen above LBA 2^32')


def check(art, bin_dir, fault_recovery=False, hub=False):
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
    if hub:
        guest = art / 'hub'
        replacement = art / 'replacement.img'
        alternate = bytearray(image)
        text = (REPLACEMENT + '\n').encode('ascii')
        alternate[new_data:new_data+len(text)] = text
        struct.pack_into('<I', alternate, sentinel + 28, len(text))
        replacement.write_bytes(alternate)
        with boot(guest, bin_dir, disk, hub=True, replacement=replacement):
            open_tinypad(guest)
            filename(guest, 'f3', 'usbtest')
            contents(guest, 'downstream-read', SENTINEL)
            keys(guest, 'end', 'shift-x')
            contents(guest, 'downstream-edited', UPDATED)
            keys(guest, 'f2')
            status(guest, 'downstream-write', 'Saved.')

            # Keep Tinypad open so a second read probes the previously cached file.
            hardware['monitor'](guest, 'device_del botdrive')
            time.sleep(0.3)
            filename(guest, 'f3', 'usbtest')
            status(guest, 'downstream-disk-gone', 'Could not open')
            contents(guest, 'open-buffer-preserved', UPDATED)
            serial = guest / 'serial.log'

            def wait_for_slot_releases(count):
                hardware['wait_frame'](guest, f'{count}-released-usb-slots',
                    lambda _: serial.read_bytes().count(b'K64-USB-SLOT-RELEASED') >= count)

            wait_for_slot_releases(1)
            # Keep polling for two more EP0 ring turns before removing a hub.
            time.sleep(10)

            # A sibling keyboard on the outer hub survives removal of the nested hub.
            hardware['monitor'](guest, 'device_del nested')
            hardware['wait_frame'](guest, 'downstream-pointer-gone',
                lambda frame: hardware['crop'](frame, 324, 10, 1, 1) == bytes.fromhex('36455b'))
            keys(guest, 'end', 'shift-y')
            contents(guest, 'sibling-keyboard-survives', UPDATED + 'Y')
            wait_for_slot_releases(3)

            reply = hardware['monitor'](guest, 'device_add usb-mouse,id=replug,'
                                       'bus=xhci.0,port=1.4,usb_version=1')
            if 'Error:' in reply:
                raise ValueError(f'QEMU could not attach replacement mouse: {reply}')
            hardware['wait_frame'](guest, 'replacement-pointer-ready',
                lambda frame: hardware['crop'](frame, 324, 10, 1, 1) != bytes.fromhex('36455b'))
            # Only mouse events follow. Open Start with the newly attached pointer.
            for dx, dy in ((-2, 100), *((0, 100),) * 5, (0, 62)):
                hardware['monitor'](guest, f'mouse_move {dx} {dy}')
                time.sleep(0.1)
            for state in (1, 0):
                hardware['monitor'](guest, f'mouse_button {state}')
                time.sleep(0.1)
            hardware['wait_frame'](guest, 'replacement-pointer-opens-start',
                lambda frame: hardware['crop'](frame, 197, 734, 1, 1) == bytes.fromhex('ddd7cf'))
            keys(guest, 'esc')

            reply = hardware['monitor'](guest, 'device_add usb-storage,id=botreplace,'
                                       'bus=xhci.0,port=1.3,drive=usbnew')
            if 'Error:' in reply:
                raise ValueError(f'QEMU could not attach replacement disk: {reply}')
            hardware['wait_frame'](guest, 'replacement-usb-disk-identified',
                lambda _: serial.read_bytes().count(b'flags=04') >= 2)
            time.sleep(0.3)
            filename(guest, 'f3', 'usbtest')
            contents(guest, 'replacement-disk-file', REPLACEMENT)
        stored = volumes['Fat32'](disk.read_bytes()).read('/USBTEST.TXT')
        if stored != (UPDATED + '\n').encode('ascii'):
            raise ValueError(f'Hub device did not persist the write: {stored!r}')
        print('PASS: USB hub removal, slot reclamation, sibling input, and downstream mouse and disk replacement')
        check_late_media(art / 'late-media', bin_dir, replacement)
        return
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
    parser.add_argument('--hub', action='store_true', help='exercise devices behind a USB hub')
    modes = parser.add_mutually_exclusive_group()
    modes.add_argument('--dual-hosts', action='store_true', help='exercise disks on separate xHCI hosts')
    modes.add_argument('--aliases', action='store_true', help='verify USB disk paths across replacement')
    modes.add_argument('--luns', action='store_true', help='exercise multiple LUNs on a single BOT interface')
    modes.add_argument('--removable', action='store_true', help='change media inside a USB BOT reader')
    modes.add_argument('--large', action='store_true', help='exercise USB BOT at LBAs requiring 16-byte CDBs')
    modes.add_argument('--superspeed', action='store_true', help='verify SuperSpeed port reset and endpoint bursts')
    options = parser.parse_args()
    if options.aliases or options.luns or options.removable or options.dual_hosts:
        check_aliases(options.art_dir.resolve(), options.bin_dir.resolve(),
                      multiple_luns=options.luns, removable=options.removable, dual_hosts=options.dual_hosts)
    elif options.superspeed:
        check_superspeed(options.art_dir.resolve(), options.bin_dir.resolve())
    elif options.large:
        check_large(options.art_dir.resolve(), options.bin_dir.resolve())
    else:
        check(options.art_dir.resolve(), options.bin_dir.resolve(), options.fault_recovery, options.hub)
