#!/usr/bin/env python3
"""Exercise direct and hub-attached USB disks, concurrent connections and persistent writes."""

import argparse
from pathlib import Path
import runpy
import tempfile
import time


USB = runpy.run_path(str(Path(__file__).with_name('check-usb-storage.py')))
HW = USB['hardware']
ROOT = HW['REPO']
MARKER = 'FAT32 read through USB BOT'


def disk_at_zero(art):
    # Two controllers can finish enumeration in either order. Determine
    # identity once, then require stable slots through the unplug cycle.
    lines = {HW['glyph_line'](label,bytes.fromhex('e9edf2'),bytes.fromhex('10171f')):label
             for label in (MARKER, 'USB second drive')}
    def identify(frame):
        for expected,label in lines.items():
            if any(HW['crop'](frame,204,234+16*row,len(label)*8,16)==expected
                   for row in range(17)):
                return label
    return HW['wait_frame'](art,'usb-read',identify)


def shell_line(art, name, label):
    expected = HW['glyph_line'](label, bytes.fromhex('e9edf2'), bytes.fromhex('10171f'))
    HW['wait_frame'](art, name, lambda frame: any(
        HW['crop'](frame, 204, 234 + 16 * row, len(label) * 8, 16) == expected
        for row in range(17)))


def check(art, bin_dir, hotplug=False, uhci=False, ohci=False, pair=False, hub=False,
          slow_write=False):
    art.mkdir(parents=True, exist_ok=True)
    marker = art / 'usbtest.txt'
    marker.write_text(MARKER + '\n', encoding='ascii')
    disk = art / 'original.raw'
    disk.write_bytes(USB['builder']['build_image'](manifest={'/USBTEST.TXT': marker})[0])

    replacement = art / 'replacement.raw'
    marker.write_text('USB replacement medium\n', encoding='ascii')
    replacement.write_bytes(USB['builder']['build_image'](manifest={'/USBTEST.TXT': marker})[0])

    sibling = art / 'sibling.raw'
    marker.write_text('USB second drive\n', encoding='ascii')
    sibling.write_bytes(USB['builder']['build_image'](manifest={'/USBTEST.TXT': marker})[0])

    if hub and hotplug:
        backdisk = art / 'restored.raw'
        marker.write_text('USB restored branch\n', encoding='ascii')
        backdisk.write_bytes(USB['builder']['build_image'](manifest={'/USBTEST.TXT': marker})[0])

    # Boot from RAM. Use separate xHCI ports for input so all root ports
    # on the controllers under test remain available for storage.
    desktop = ROOT / 'build/fs-v1/disk-desktop.img'
    serial = art / 'serial.log'
    controller = 'pci-ohci' if ohci else 'piix3-usb-uhci' if uhci else 'usb-ehci'
    tag = b'K64-OHCI-BOT-OK' if ohci else b'K64-UHCI-BOT-OK' if uhci else b'K64-EHCI-BOT-OK'
    hosts = (controller + ',id=host',)
    peer = f'host.0,port={2 if uhci or ohci else 4}'
    if pair:
        # Both devices get address one on independent buses.
        hosts += (controller + ',id=secondhost',)
        peer = 'secondhost.0,port=1'
    first = '1'
    if hub:
        hosts += ('usb-hub,id=outer,bus=host.0,port=1,ports=3,port-power=on',
                  'usb-hub,id=inner,bus=host.0,port=1.2,ports=2,port-power=on')
        first, peer = '1.1', 'host.0,port=1.2.1'
    devices = (f'usb-storage,id=original,bus=host.0,port={first},drive=usbdata',
               f'usb-storage,id=peer,bus={peer},drive=sibling')
    if hub:
        # A live keyboard on the outer branch must not count as a BOT disk.
        devices += ('usb-kbd,bus=host.0,port=1.3,usb_version=1',)
    # A FAT update writes several sectors. At 350 B/s the second 512-byte
    # write holds the real SCSI status phase beyond the old one-second limit.
    throttle = ',bps_wr=350' if slow_write else ''
    drives = (f'if=none,id=usbdata,format=raw,readonly=on,file={disk}',
              f'if=none,id=nextdisk,format=raw,file={replacement}',
              f'if=none,id=sibling,format=raw,file={sibling}{throttle}')
    if hub and hotplug:
        drives += (f'if=none,id=backdrive,format=raw,file={backdisk}',)
    wallpaper = (ROOT / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    offset = (1024 * 200 + 10) * 4

    def ready(frame):
        return (serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes()
                and HW['crop'](frame, 10, 200, 1, 1) == wallpaper[offset:offset + 3][::-1])

    if hub and hotplug:
        devices = hosts[1:] + devices
        hosts = hosts[:1]
    hosts += ('qemu-xhci,id=hid', 'usb-mouse,bus=hid.0,port=1')
    if not hub:
        # Hub cases type through the single keyboard on the outer hub,
        # including while removing the inner hub and its disk.
        hosts += ('usb-kbd,bus=hid.0,port=2',)
    with HW['machine'](art, bin_dir, desktop, machine='pc,i8042=off',
                       serial=f'file:{serial}', devices=hosts if hotplug else hosts+devices, drives=drives):
        HW['wait_frame'](art, 'desktop', ready)
        messages = serial.read_bytes().splitlines()
        required = (b'K64-INPUT-OK', b'K64-USB-HID-OK', b'K64-FS-OK')
        if not all(marker in messages for marker in required) or (tag in messages) == hotplug:
            raise ValueError(f'unexpected boot state in {serial}')

        def change(command):
            response = HW['monitor'](art, command)
            if 'Error:' in response:
                raise ValueError(response.split('Error:')[-1])

        if hotplug:
            # Make both connect changes visible in the same poll cycle.
            change('stop')
            try:
                for dev in devices:
                    change('device_add ' + dev)
            finally:
                change('cont')
            time.sleep(1.8 if hub else 0.8)
        USB['open_icon'](art, 854, 160)
        shell_line(art, 'console', '0:/> ')
        def command(text):
            special = {' ': 'spc', '/': 'slash', '.': 'dot', '>': 'shift-dot'}
            USB['keys'](art, *(special.get(c, c) for c in text), 'ret')

        def redirect(name, text, protected=False):
            # Synchronous writes can outlast the keyboard report queue. Match
            # this command and its immediate result before typing anything
            # else, so an earlier failed write cannot pass the read-only check.
            colors = bytes.fromhex('e9edf2'), bytes.fromhex('10171f')
            prompt = '0:/> '
            cmd = prompt + text
            result = 'Operation failed.' if protected else prompt
            typed = HW['glyph_line'](cmd, *colors)
            reply = HW['glyph_line'](result, *colors)

            def complete(frame):
                return any(
                    HW['crop'](frame, 204, y, len(cmd)*8, 16) == typed and
                    HW['crop'](frame, 204, y+16, len(result)*8, 16) == reply
                    for y in range(234, 234 + 16*16, 16))

            command(text)
            start = time.monotonic()
            HW['wait_frame'](art, name, complete)
            return time.monotonic() - start

        if pair or hub:
            record = runpy.run_path(str(Path(__file__).with_name('check-driver-inventory.py')))['record']
            command('lsmod')
            host_name = 'UHCI' if uhci else 'OHCI' if ohci else 'EHCI'
            shell_line(art, 'host-count', record('PCI '+host_name, 'USB', 2 if pair else 1))
            shell_line(art, 'storage-count', record('USB mass storage BOT', 'Storage', 2))
            if hub:
                shell_line(art, 'hub-count', record('USB hub', 'USB', 2))
                shell_line(art, 'key-count', record('USB HID keyboard', 'Input'))
            command('clear')

        command('cat /usbhd0/1/usbtest.txt')
        first_label=disk_at_zero(art)
        original,sibling_slot=(0,1) if first_label==MARKER else (1,0)
        command('cat /usbhd1/1/usbtest.txt')
        shell_line(art, 'usb-peer', 'USB second drive' if original==0 else MARKER)
        elapsed = redirect('usb-peer-write', f'echo independent > /usbhd{sibling_slot}/1/peer.txt')
        if slow_write and elapsed <= 1:
            raise ValueError(f'peer write completed without expected delay ({elapsed:.3f}s)')
        redirect('usb-protected', f'echo forbidden > /usbhd{original}/1/write.txt', protected=True)
        for action in ('device_del original',
                       f'device_add usb-storage,id=second,bus=host.0,port={first},drive=nextdisk'):
            change(action)
            time.sleep(1.2 if hub else 0.6)
        command(f'cat /usbhd{original}/1/usbtest.txt')
        shell_line(art, 'usb-replug', 'USB replacement medium')
        command(f'cat /usbhd{sibling_slot}/1/peer.txt')
        shell_line(art, 'usb-survivor', 'independent')
        redirect('usb-replacement-write', f'echo persistent > /usbhd{original}/1/write.txt')
        command(f'cat /usbhd{original}/1/write.txt')
        shell_line(art, 'usb-written', 'persistent')
        if hub and hotplug:
            # Disconnect the intermediate hub while its disk is still
            # present. Only the subtree should disappear, not its sibling.
            command('clear')
            change('device_del inner')
            time.sleep(1)
            redirect('hub-gone', f'echo stale > /usbhd{sibling_slot}/1/absent.txt', protected=True)
            command(f'cat /usbhd{original}/1/write.txt')
            shell_line(art, 'hub-survivor', 'persistent')
            change('device_add usb-hub,id=inner2,bus=host.0,port=1.2,ports=2,port-power=on')
            change('device_add usb-storage,id=peer2,bus=host.0,port=1.2.1,drive=backdrive')
            time.sleep(1.6)
            command(f'cat /usbhd{sibling_slot}/1/usbtest.txt')
            shell_line(art, 'hub-back', 'USB restored branch')
    fat = USB['volumes']['Fat32']
    assert fat(replacement.read_bytes()).read('/WRITE.TXT') == b'persistent\n\r'
    peer = fat(sibling.read_bytes())
    assert peer.read('/PEER.TXT') == b'independent\n\r'
    assert not {'WRITE.TXT', 'ABSENT.TXT'} & {entry.name for entry in peer.root()}
    assert 'PEER.TXT' not in {entry.name for entry in fat(replacement.read_bytes()).root()}
    assert 'WRITE.TXT' not in {entry.name for entry in fat(disk.read_bytes()).root()}
    print(f'PASS: {controller} pair={pair} nested_hubs={hub} dual-port BOT isolation, '
          f'read-only FAT32, replacement and persistent writes, peer write {elapsed:.2f}s')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--art-dir', type=Path)
    parser.add_argument('--hotplug', action='store_true', help='connect both disks after desktop startup')
    parser.add_argument('--slow-write', action='store_true', help='delay UHCI write completion past one second')
    hosts = parser.add_mutually_exclusive_group()
    hosts.add_argument('--ohci', action='store_true', help='use PCI OHCI ports 1 and 2')
    hosts.add_argument('--ohci-pair', action='store_true', help='one disk per OHCI controller')
    hosts.add_argument('--ehci-pair', action='store_true', help='one disk per EHCI controller')
    hosts.add_argument('--uhci-pair', action='store_true', help='one disk per PIIX3 controller')
    hosts.add_argument('--uhci', action='store_true', help='use PIIX3 full-speed ports 1 and 2')
    parser.add_argument('--hub', action='store_true', help='two powered full-speed hubs in series')
    args = parser.parse_args()
    if args.hub and not (args.uhci or args.ohci):
        parser.error('--hub requires --uhci or --ohci')
    if args.slow_write and not (args.uhci or args.uhci_pair):
        parser.error('--slow-write requires --uhci or --uhci-pair')
    options = (args.bin_dir.resolve(), args.hotplug, args.uhci or args.uhci_pair,
               args.ohci or args.ohci_pair, args.uhci_pair or args.ehci_pair or args.ohci_pair,
               args.hub, args.slow_write)
    if args.art_dir:
        check(args.art_dir.resolve(), *options)
    else:
        with tempfile.TemporaryDirectory(prefix='k64-ehci.', dir='/tmp') as work:
            check(Path(work), *options)
