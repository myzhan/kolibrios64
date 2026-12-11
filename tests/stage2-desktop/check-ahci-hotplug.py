#!/usr/bin/env python3
"""Exercise SATA link loss and reinsertion with QEMU ICH9 command and DMA engines."""

import argparse
import os
from pathlib import Path
import runpy
import subprocess


HERE = Path(__file__).resolve().parent
USB = runpy.run_path(str(HERE / 'check-usb-storage.py'))
HARDWARE = USB['hardware']
REPO = USB['REPO']


def check(art, bin_dir):
    # ich9-ahci's IDE buses reject device_add/device_del. Inject port 1's
    # DET state via a CMOS scratch byte while keeping the real MMIO and DMA.
    fixture = HARDWARE['fixture_kernel'](art, bin_dir, [
        ('drivers/block/ahci-hotplug.inc', 'ahci_link_status:\n',
         '''ahci_link_status:
        mov     eax,r11d
        and     eax,0x7ff
        cmp     eax,0x180
        jne     .hardware
        pushfq
        cli
        mov     al,0x5f
        out     0x70,al
        in      al,0x71
        popfq
        cmp     al,0xa1
        jne     .hardware
        xor     eax,eax
        ret
.hardware:
'''),
        ('drivers/block/ahci.inc', '.queued_count:\n',
         '''.queued_count:
        ; One read on port 1 receives an out-of-range LBA. The emulated
        ; SATA disk reports the command failure over the real FIS path.
        cmp     bl,AHCI_READ_FPDMA
        jne     .fixture_ncq_ready
        mov     eax,r11d
        and     eax,0x7ff
        cmp     eax,0x180
        jne     .fixture_ncq_ready
        pushfq
        cli
        mov     al,0x5f
        out     0x70,al
        in      al,0x71
        cmp     al,0xa2
        jne     .fixture_ncq_restore
        mov     al,0xa0
        out     0x71,al
        mov     word [r15+AHCI_DMA_TABLE+4],0xffff
        mov     byte [r15+AHCI_DMA_TABLE+6],0xff
        mov     word [r15+AHCI_DMA_TABLE+8],0xffff
        mov     byte [r15+AHCI_DMA_TABLE+10],0xff
.fixture_ncq_restore:
        popfq
.fixture_ncq_ready:
'''),
    ])
    probe = art / 'sataprobe.bin'
    fork = Path(os.environ.get('FASM2_DIR', str(REPO.parent / 'fasm2'))).resolve()
    assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", '-iAHCI_ALIAS_PROBE = 1',
                    str(HERE / 'usb-alias-probe.asm'), str(probe)],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)

    builder = USB['builder']
    desktop = art / 'desktop.img'
    manifest = builder['load_manifest'](REPO / 'user/desktop-manifest.json')
    manifest['/PROGRAMS/SATAPROBE.BIN'] = str(probe)
    desktop.write_bytes(builder['build_image'](manifest=manifest)[0])

    def image(label):
        source = art / 'content.txt'
        source.write_text(label + '\n', encoding='ascii')
        recovered = art / 'recovered.txt'
        recovered.write_text('Reset survived\n', encoding='ascii')
        return builder['build_image'](manifest={
            '/USBTEST.TXT': str(source), '/RECOVERED.TXT': str(recovered),
        })[0]

    disk = art / 'sata.img'
    peer = art / 'peer.img'
    disk.write_bytes(image('Alpha SATA'))
    peer.write_bytes(image('Charlie SATA'))
    replacement = image('Bravo SATA')
    guest = art / 'guest'
    serial = guest / 'serial.log'
    devices = ('ich9-ahci,id=sata',
               'ide-hd,bus=sata.1,drive=primary',
               'ide-hd,bus=sata.3,drive=peer')
    drives = (f'if=none,id=primary,file={disk},format=raw',
              f'if=none,id=peer,file={peer},format=raw')
    monitor = HARDWARE['monitor']
    helpers = runpy.run_path(str(HERE / 'demo-session.py'))
    with HARDWARE['machine'](guest, fixture, desktop, serial=f'file:{serial}',
                             devices=devices, drives=drives, memory=256,
                             trace=('process_ncq_command',)):
        HARDWARE['wait_frame'](guest, 'boot', lambda _: serial.exists()
                               and b'K64-FOUNDATION-OK' in serial.read_bytes())
        monitor(guest, 'o /b 0x70 0x5f')
        monitor(guest, 'o /b 0x71 0xa0')
        ui = helpers['Desktop'](guest)
        pixel = [(990, 24)]
        desktop_bg = (REPO / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
        offset = 4 * (200 * 1024 + 13)
        expected = tuple(desktop_bg[offset:offset + 3][::-1])
        background = ui.wait('desktop', lambda frame: helpers['pixels'](frame, pixel)
                             if helpers['pixels'](frame, [(13, 200)])[0] == expected else None)
        USB['open_icon'](guest, 854, 160)

        def command(text):
            special = {' ': 'spc', '/': 'slash', '.': 'dot', '>': 'shift-dot',
                       '-': 'minus', ':': 'shift-semicolon'}
            USB['keys'](guest, *(special.get(char, char) for char in text), 'ret')

        def line(name, label):
            expected = HARDWARE['glyph_line'](label, b'\xe9\xed\xf2', b'\x10\x17\x1f')
            width = len(label) * 8
            HARDWARE['wait_frame'](guest, name, lambda frame: any(
                HARDWARE['crop'](frame, 204, 234 + 16 * row, width, 16) == expected
                for row in range(17)))

        line('console', '0:/> ')
        command('cat /sd0/1/usbtest.txt')
        line('original-content', 'Alpha SATA')
        command('run /programs/sataprobe.bin card')
        ui.wait('probe opened both disks', lambda frame: helpers['pixels'](frame, pixel) != background)
        monitor(guest, 'o /b 0x70 0x5f')
        monitor(guest, 'o /b 0x71 0xa1')
        line('stale-handle-rejected-and-peer-held', 'Exit status: 0')
        command('cat /sd0/1/usbtest.txt')
        line('port-withdrawn', 'Operation failed.')
        with disk.open('r+b') as media:
            media.write(replacement)
        monitor(guest, 'o /b 0x70 0x5f')
        monitor(guest, 'o /b 0x71 0xa0')
        command('cat /sd0/1/usbtest.txt')
        line('port-restored-with-new-medium', 'Bravo SATA')
        command('echo write-check > /sd0/1/write.txt')
        command('cat 1:/write.txt')
        line('replacement-writes-visible-at-original-volume', 'write-check')
        command('cat /sd1/1/usbtest.txt')
        line('peer-still-published', 'Charlie SATA')

        monitor(guest, 'o /b 0x70 0x5f')
        monitor(guest, 'o /b 0x71 0xa2')
        command('cat /sd0/1/write.txt')
        log = guest / 'qemu.log'
        HARDWARE['wait_frame'](guest, 'ncq-failure', lambda _: '281474976710655' in log.read_text())
        command('cat /sd0/1/recovered.txt')
        line('ncq-comreset-restored-data', 'Reset survived')

    assert USB['volumes']['Fat32'](disk.read_bytes()).read('/WRITE.TXT') == b'write-check\n\r'
    print('PASS: AHCI DET loss, stale handles, NCQ error recovery, stable sdN and FAT32 writes')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    parser.add_argument('--bin-dir', type=Path, default=REPO / 'build/fasm2')
    args = parser.parse_args()
    check(args.art.resolve(), args.bin_dir.resolve())
