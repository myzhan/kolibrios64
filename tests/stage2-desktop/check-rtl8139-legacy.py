#!/usr/bin/env python3
"""Run OEM RTL8139 PCI binding and wake paths against QEMU's legacy DMA."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import runpy
import tempfile


HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
DRIVER = 'drivers/net/rtl8139.inc'


def check(work, bin_dir, pci_id, old_chip):
    network = runpy.run_path(str(HERE / 'check-network.py'))
    network['NIC_NAMES']['rtl8139'] = 'Realtek RTL8139'
    expected = 0x10 if old_chip else 0x08
    edits = [
        ('drivers/net/ethernet.inc', '        mov     ebx, r8d\n        cmp     eax, 0x10008086',
         f'''        mov     ebx, r8d
        cmp     eax,0x813910ec
        jne     @f
        mov     eax,{pci_id:#010x}
@@:
        cmp     eax, 0x10008086'''),
        (DRIVER, '        nic_port 0x52\n        in      al,dx',
         '        nic_port 0x52\n        mov     al,0x13'),
        (DRIVER, '.store:\n        out     dx,al', f'''.store:
        cmp     al,{expected:#04x}
        sete    byte [rtl_fixture_woke]
        out     dx,al'''),
        (DRIVER, '        call    rtl8139_wake\n',
         '        call    rtl8139_wake\n        cmp     byte [rtl_fixture_woke],1\n        jne     .fail\n'),
        (DRIVER, 'rtl8139_oem_ids:', 'rtl_fixture_woke db 0\nrtl8139_oem_ids:'),
    ]
    if old_chip:
        edits.append((DRIVER, '        in      eax,dx\n        and     eax,0x7cc00000',
                      '        mov     eax,0x40000000\n        and     eax,0x7cc00000'))
    else:
        edits.append((DRIVER, '        nic_port 0x5a\n        in      al,dx',
                      '        nic_port 0x5a\n        mov     al,0x0c'))

    def peer_check(peer, art):
        network['check_link'](peer, art, False, False, False, nic='rtl8139', link_toggle=True)

    fixture = HW['fixture_kernel'](work, bin_dir, edits)
    network['check'](work / 'guest', fixture, nic='rtl8139', peer_check=peer_check)
    print(f'PASS: RTL8139 OEM {pci_id & 0xffff:04x}:{pci_id >> 16:04x}, legacy DMA and carrier')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', required=True, type=Path)
    opts = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-8139-', dir='/tmp') as directory:
        root = Path(directory)
        with ThreadPoolExecutor(max_workers=2) as workers:
            cases = [workers.submit(check, root / f'{pci_id:08x}', opts.bin_dir.resolve(), pci_id, old)
                     for pci_id, old in ((0x813810ec, True), (0x13001186, False))]
            for case in cases:
                case.result()
