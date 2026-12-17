#!/usr/bin/env python3
"""Check Macronix SROM, register quirks and link modes on QEMU Tulip DMA."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import runpy
import shutil
import tempfile

HERE = Path(__file__).resolve().parent
DIRECT = runpy.run_path(str(HERE / 'check-tulip-direct.py'))
HW = DIRECT['HW']
DRIVER = 'drivers/net/dec21x4x.inc'
MEDIA = 'drivers/net/tulip-media.inc'
MX = 'drivers/net/tulip-macronix.inc'


def check(work, bin_dir, desktop, *, revision, mx15):
    external = revision < 0x10 and not mx15
    pci = 0x053110d9 if mx15 else 0x051210d9
    name = 'Macronix MX98715' if mx15 else 'Macronix MX98713/A'
    network = runpy.run_path(str(HERE / 'check-network.py'))
    network['NIC_NAMES']['tulip'] = name

    board = (HERE / 'dec21140-model.inc').read_text()
    board = board.replace('db 0x52,0x54,0,0x12,0x34,0x56', 'db 0x52,0x54,0,0x12,0x34,0x22', 1)
    board = board.replace('end if\n.end:\n\ndc21140_fixture_gpio:', '''end if
        db 0x70-($-tulip_fixture_srom) dup 0
        dw 0x90
        db 0x90-($-tulip_fixture_srom) dup 0
        db 0x52,0x54,0,0x12,0x34,0x56
.end:

dc21140_fixture_gpio:''', 1)
    model = (f'TULIP_FIXTURE_MII = {int(external)}\n'
             'TULIP_FIXTURE_CSR15 = 0\nTULIP_FIXTURE_FIXED = 0\n'
             + board + (HERE / 'tulip-srom-model.inc').read_text()
             + (HERE / 'tulip-macronix-model.inc').read_text())
    csr16 = 0x0f371234 if external else 0x0b3c1234
    edits = [
        ('drivers/net/ethernet.inc', '        cmp     eax, 0x00191011',
         f'''        cmp     eax,0x00191011
        jne     @f
        mov     eax,{pci:#010x}
@@:
        cmp     eax, 0x00191011'''),
        ('drivers/net/ethernet-data.inc', 'tulip_srom_header: rb 26', '''tulip_srom_header: rb 26
fixture_gpio_step: db 0
fixture_mdio_step: db 0
fixture_mdio_command: dd 0
fixture_bmcr: dw 0x0c00
fixture_advert: dw 0
fixture_mx_csr16: dd 0
fixture_mx_csr20: dd 0
fixture_mx_cycles: db 0
fixture_mx_ready: db 0
fixture_mx_fault: db 0
tulip_fixture_command: dd 0
tulip_fixture_clock: db 0'''),
        (DRIVER, 'tulip_srom_read:\n', model + '''\ntulip_srom_read:
        mov     dword [tulip_fixture_command],0
        mov     byte [tulip_fixture_clock],0
'''),
        (DRIVER, 'tulip_srom_clock:\n        out',
         'tulip_srom_clock:\n        jmp     tulip_fixture_clock_bit\n        out'),
        (MX, '        call    pci_cfg_read\n        cmp     al,0x10',
         f'        mov     eax,{revision}\n        cmp     al,0x10'),
        (MX, '        nic_port 0x80\n        in      ax,dx', '        mov     ax,0x1234'),
        (MX, '        nic_port 0xa0\n        in      ax,dx', '        mov     ax,0x0040'),
        (MX, '        out     dx,eax\n        cmp     r14d,NET_CARD_MX98715',
         '        mov     [fixture_mx_csr16],eax\n        cmp     r14d,NET_CARD_MX98715'),
        (MX, '        out     dx,eax\n.out:',
         '        mov     [fixture_mx_csr20],eax\n.out:'),
        (DRIVER, '        mov     ebx, TULIP_RX_COUNT\n.next:',
         f'''        cmp     dword [fixture_mx_csr16],{csr16:#x}
        jne     .done
        cmp     dword [fixture_mx_csr20],{0x11040 if mx15 else 0:#x}
        jne     .done
        cmp     byte [fixture_mx_ready],1
        jne     .done
        cmp     byte [fixture_mx_fault],0
        jne     .done
        mov     ebx, TULIP_RX_COUNT
.next:'''),
    ]
    if external:
        edits.extend([
            (MEDIA, 'tulip_gpio_write:\n        nic_port',
             'tulip_gpio_write:\n        jmp     dc21140_fixture_gpio\n        nic_port'),
            (MEDIA, 'tulip_mdio_preamble:\n', '''tulip_mdio_preamble:
        tulip_read 6
        test    eax,TULIP_MX_PORTSEL
        jz      @f
        mov     byte [fixture_mx_fault],1
@@:
        mov     byte [fixture_mdio_step],0
        mov     dword [fixture_mdio_command],0
'''),
            (MEDIA, 'tulip_mdio_clock:\n        out',
             'tulip_mdio_clock:\n        jmp     dc21140_fixture_clock\n        out'),
            (MEDIA, '.up:\n        xor     ecx,ecx', '''.up:
        call    tulip_fixture_mx_mii_ready
        xor     ecx,ecx'''),
        ])
    else:
        edits.extend([
            (MX, 'tulip_mx_trigger:\n', 'tulip_mx_trigger:\n        call    tulip_fixture_mx_trigger\n'),
            (MX, '        tulip_read 12\n        mov     ebx,eax',
             '        call    tulip_fixture_mx_status\n        mov     ebx,eax'),
        ])
    fixture = HW['fixture_kernel'](work, bin_dir, edits)
    guest = work / 'guest'
    guest.mkdir()
    disk = guest / 'disk.img'
    shutil.copyfile(desktop, disk)
    network['check'](guest, fixture, nic='tulip', existing_disk=disk)
    medium = 'external MII' if external else 'internal NWay and 10BASE-T fallback'
    print(f'PASS: {name}, SROM station pointer, {medium}, descriptor DMA')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-tulip-mx-', dir='/tmp') as directory:
        work = Path(directory)
        desktop = DIRECT['make_desktop'](work)
        with ThreadPoolExecutor(max_workers=2) as workers:
            cases = [workers.submit(check, work / case, args.bin_dir.resolve(), desktop,
                                    revision=revision, mx15=mx15)
                     for case, revision, mx15 in (('mx13', 0xf, False), ('mx13a', 0x10, False),
                                                  ('mx15', 0x25, True))]
            for case in cases:
                case.result()
