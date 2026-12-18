#!/usr/bin/env python3
"""Boot from an AHCI disk whose link needs COMRESET before IDENTIFY."""

import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HARDWARE = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
USB = runpy.run_path(str(HERE / 'check-usb-storage.py'))
ROOT = HARDWARE['REPO']


def check(work, bin_dir):
    runpy.run_path(str(HERE / 'check-serial.py'))['check_serial_fixture'](
        work / 'wake', 'ahci-wake-model.asm',
        'AHCI Partial and Slumber wake, pending ICC, engine ownership and bounded timeout')
    code = 'drivers/block/ahci-hotplug.inc'
    state = 'drivers/block/ahci-state.inc'
    ahci = 'drivers/block/ahci.inc'
    model = (HERE / 'ahci-handoff-model.inc').read_text()
    batch = (HERE / 'ahci-prdt-probe.inc').read_text()

    # Give both waits just one fallback iteration on IDENTIFY and force
    # one busy sample. Only a calibrated deadline can reach the next poll.
    def timed_wait(label, seconds, retry):
        return (ahci, f'\n.{label}:\n', f'''
        cmp     bl,0xec
        jne     .{label}
        mov     r8d,1
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        mov     rdx,r10
        sub     rdx,rax
        mov     rax,[ata_poll_hz]
        imul    rax,rax,{seconds}
        cmp     rdx,rax
        ja      .error
        shr     rax,1
        cmp     rdx,rax
        jbe     .error
        jmp     .{retry}
.{label}:
''')

    fixture = HARDWARE['fixture_kernel'](work, bin_dir, [
        (state, 'ahci_scan_cursor:   dd 0', """ahci_scan_cursor:   dd 0
ahci_fixture_calls dd 0
ahci_fixture_multi dd 0
ahci_fixture_batch db 0
ahci_fixture_data: rb 137*512"""),
        ('drivers/block/ahci-prdt.inc', '        call    pmm_alloc_page', """        cmp     byte [ahci_fixture_batch],1
        je      .done
        call    pmm_alloc_page"""),
        (ahci, 'ahci_medium:\n', batch + '\nahci_medium:\n'),
        (ahci, '        mov     dword [r15 + AHCI_DMA_COMMANDS], eax', """        mov     dword [r15 + AHCI_DMA_COMMANDS], eax
        cmp     byte [ahci_fixture_batch],0
        je      .fixture_done
        test    r13d,r13d
        jz      .fixture_done           ; exclude FLUSH CACHE
        inc     dword [ahci_fixture_calls]
        cmp     eax,2 shl 16
        jb      .fixture_done
        inc     dword [ahci_fixture_multi]
.fixture_done:"""),
        timed_wait('idle', 1, 'busy'),
        timed_wait('command_wait', 5, 'slot_busy'),
        (ahci, '        ata_poll_continue .command_wait', '.slot_busy:\n        ata_poll_continue .command_wait'),
        (ahci, '        movzx   esi, ax', '''        ; Leave a real ABAR assigned with MSE and bus mastering disabled.
        movzx   edx,ax
        and     edx,not 6
        call    pci_cfg_write
        call    pci_cfg_read
        test    al,6
        jnz     .scan
        movzx   esi,ax'''),
        (ahci, '        call    ahci_handoff\n', '''        lea     ecx,[rbx+4]
        call    pci_cfg_read
        and     eax,6
        cmp     eax,2                  ; MMIO decoded, DMA still disabled
        jne     .unmap
        call    ahci_fixture_handoff
        jc      .unmap
        call    ahci_handoff
'''),
        (ahci, 'ahci_controller_tick:\n', model + '''\nahci_controller_tick:
        lea     rax,[ahci_fixture_abar]
        cmp     rdi,rax
        je      ahci_fixture_tick
ahci_real_tick:
'''),
        (state, 'ahci_scan_failed:   db 0', 'ahci_fixture_abar rb 64\nahci_fixture_reset: db 0\nahci_scan_failed:   db 0'),
        (code, '        mov     [ata_legacy_index],ecx', '''        mov     [ata_legacy_index],ecx
        ; Exercise a real QEMU task-file error before reading the partition.
        ; Bypass the software range check for a single READ DMA beyond EOF.
        mov     rcx,[ata_capacity]
        mov     eax,0xc8
        mov     r8d,1
        xor     r9d,r9d
        call    ahci_issue
        cmp     eax,BLK_EIO
        jne     .invalid
        cmp     byte [r12+AHCI_DEVICE_LIVE],1
        jne     .invalid
        mov     r11,[r12+AHCI_DEVICE_PORT]
        mov     eax,[r11+AHCI_CMD]
        and     eax,0x11
        cmp     eax,0x11
        jne     .invalid
        test    dword [r11+AHCI_IS],AHCI_BUSY_ERROR
        jnz     .invalid
        call    ahci_fixture_prdt
        test    eax,eax
        jnz     .invalid
        lea     rsi,[.recovered]
        call    com1_puts
        jmp     .ready
.recovered db 'K64-AHCI-READ-ERROR-OK',13,10,0
.ready:'''),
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
        disk.write_bytes(builder['build_image'](manifest=manifest)[0] + b'KPRD' + bytes(137 * 512 - 4))
        return f'if=none,id={name},file={disk},format=raw'

    drives = (
        image('stuck', 'The incomplete link must not become a volume.', {}),
        image('system', 'Boot disk reset OK', fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')),
        image('second', 'Second signature OK', {}),
    )
    guest = work / 'guest'
    serial = guest / 'serial.log'
    devices = ('ich9-ahci,id=sata', 'ide-hd,bus=sata.0,drive=stuck',
               'ide-hd,bus=sata.1,drive=system', 'ide-hd,bus=sata.3,drive=second')
    with HARDWARE['machine'](guest, fixture, serial=f'file:{serial}', drives=drives, devices=devices):
        HARDWARE['wait_frame'](guest, 'boot', lambda _: serial.exists()
                               and b'K64-FOUNDATION-OK' in serial.read_bytes())
        assert b'K64-AHCI-HANDOFF-OK' in serial.read_bytes()
        assert b'K64-AHCI-DISK-OK' in serial.read_bytes()
        assert serial.read_bytes().count(b'K64-AHCI-READ-ERROR-OK') >= 2
        assert serial.read_bytes().count(b'K64-AHCI-PRDT-OK') >= 2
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
    expected = b''.join(((0x31415926 + n * 0x1789ab) & 0xffffffff).to_bytes(4, 'little')
                        for n in range(137 * 128))
    for name in ('system', 'second'):
        with (work / f'{name}.img').open('rb') as disk:
            disk.seek(-len(expected), 2)
            assert disk.read() == expected, f'{name}: bad scatter/gather write'
    print('PASS: 137-sector PRDT reads and writes with allocation fallback, PCI memory enable, BIOS handoff and HBA reset deadlines, calibrated idle and command waits, recovery after rejected READ DMA, boot after COMRESET, one timed-out port, and a second disk with a lost signature')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-sata-boot.', dir='/tmp') as directory:
        check(Path(directory), args.bin_dir.resolve())
