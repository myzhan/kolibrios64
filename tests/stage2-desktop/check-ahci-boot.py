#!/usr/bin/env python3
"""Boot from an AHCI disk whose link needs COMRESET before IDENTIFY."""

import argparse
from pathlib import Path
import runpy
import tempfile


HERE = Path(__file__).resolve().parent
HARDWARE = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
USB = runpy.run_path(str(HERE / 'check-usb-storage.py'))
ROOT = HARDWARE['REPO']


def check(work, bin_dir):
    code = 'drivers/block/ahci-hotplug.inc'
    state = 'drivers/block/ahci-state.inc'
    fixture = HARDWARE['fixture_kernel'](work, bin_dir, [
        (state, 'ahci_scan_failed:   db 0', 'ahci_fixture_reset: db 0\nahci_scan_failed:   db 0'),
        (code, 'ahci_link_status:\n', '''ahci_link_status:
        mov     eax,r11d
        and     eax,0x7ff
        cmp     eax,0x100
        je      .offline                ; first port never becomes ready
        cmp     eax,0x180
        jne     .hardware
        movzx   eax,byte [ahci_fixture_reset]
        and     eax,3
        cmp     eax,3
        je      .hardware               ; boot disk needs a real COMRESET
.offline:
        mov     eax,1
        ret
.hardware:
'''),
        (code, 'ahci_reset_release:\n', '''ahci_reset_release:
        mov     eax,[r11+AHCI_SCTL]
        and     eax,15
        cmp     eax,1                   ; DET was asserted first
        jne     .release
        mov     eax,[r11+AHCI_CMD]
        and     eax,0x11
        cmp     eax,0x10                ; receive FIS, engine stopped
        jne     .release
        mov     eax,r11d
        and     eax,0x7ff
        cmp     eax,0x100
        jne     .boot_port
        or      byte [ahci_fixture_reset],1
        jmp     .release
.boot_port:
        cmp     eax,0x180
        jne     .signature_port
        or      byte [ahci_fixture_reset],2
        jmp     .release
.signature_port:
        cmp     eax,0x280
        jne     .release
        or      byte [ahci_fixture_reset],4
.release:
'''),
        (code, 'ahci_probe_signature:\n', '''ahci_probe_signature:
        mov     eax,r11d
        and     eax,0x7ff
        cmp     eax,0x280
        jne     .hardware
        test    byte [ahci_fixture_reset],4
        jnz     .hardware
        xor     eax,eax                  ; link up, signature lost
        ret
.hardware:
'''),
    ])
    builder = USB['builder']

    def image(name, content, manifest):
        marker = work / f'{name}.txt'
        marker.write_text(content, encoding='ascii')
        manifest['/MARKER.TXT'] = marker
        disk = work / f'{name}.img'
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])
        return f'if=none,id={name},file={disk},format=raw'

    drives = (
        image('stuck', 'The incomplete link must not become a volume.', {}),
        image('system', 'Boot disk reset OK', builder['load_manifest'](ROOT / 'user/desktop-manifest.json')),
        image('second', 'Second signature OK', {}),
    )
    guest = work / 'guest'
    serial = guest / 'serial.log'
    devices = ('ich9-ahci,id=sata', 'ide-hd,bus=sata.0,drive=stuck',
               'ide-hd,bus=sata.1,drive=system', 'ide-hd,bus=sata.3,drive=second')
    with HARDWARE['machine'](guest, fixture, serial=f'file:{serial}', drives=drives, devices=devices):
        HARDWARE['wait_frame'](guest, 'boot', lambda _: serial.exists()
                               and b'K64-FOUNDATION-OK' in serial.read_bytes())
        assert b'K64-AHCI-DISK-OK' in serial.read_bytes()
        wallpaper = (ROOT / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
        offset = 4 * (200 * 1024 + 13)
        HARDWARE['wait_frame'](guest, 'desktop', lambda frame:
                               HARDWARE['crop'](frame, 13, 200, 1, 1)
                               == wallpaper[offset:offset + 3][::-1])
        USB['open_icon'](guest, 854, 160)

        def command(text):
            special = {' ': 'spc', '/': 'slash', '.': 'dot'}
            USB['keys'](guest, *(special.get(char, char) for char in text), 'ret')

        def output(name, label):
            expected = HARDWARE['glyph_line'](label, b'\xe9\xed\xf2', b'\x10\x17\x1f')
            width = len(label) * 8
            HARDWARE['wait_frame'](guest, name, lambda frame: any(
                HARDWARE['crop'](frame, 204, 234 + 16 * row, width, 16) == expected
                for row in range(17)))

        output('shell-prompt', '0:/> ')
        command('cat /marker.txt')
        output('boot-disk-marker', 'Boot disk reset OK')
        command('cat /sd1/1/marker.txt')
        output('second-disk-marker', 'Second signature OK')
    print('PASS: boot after COMRESET, one timed-out port, and a second disk with a lost signature')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-sata-boot.', dir='/tmp') as directory:
        check(Path(directory), args.bin_dir.resolve())
