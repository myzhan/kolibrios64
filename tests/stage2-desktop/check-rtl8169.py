#!/usr/bin/env python3
"""Exercise PCI RTL8169 setup with modeled PHY registers and real QEMU C+ DMA."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import runpy
import tempfile


HERE = Path(__file__).resolve().parent
HARDWARE = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
NETWORK = runpy.run_path(str(HERE / 'check-network.py'))
REPO = HARDWARE['REPO']
NETWORK['NIC_NAMES']['rtl8139'] = 'Realtek RTL8169'
VARIANTS = (
    (0x00000000, 0x80090300, 8, None),
    (0x00800000, 0x8006006E, 0x4008, None),
    (0x04000000, 0x801865C7, 0x4008, None),
    (0x10000000, 0x800190D0, 8, None),
    (0x18000000, 0x8014FB54, 8, 0x000FFFFF),
    (0x98000000, 0x800B8480, 8, 0x00FFFFFF),
)


def check(work, bin_dir, signature, phy_write, cplus, queue_timing):
    driver = 'drivers/net/rtl8169.inc'
    phy = 'drivers/net/rtl8169-phy.inc'
    init = '        rtl_reg 0x37\n        mov     al, 0x0c'
    edits = [
        ('drivers/net/ethernet.inc', 'cmp     eax, 0x816910ec', 'cmp     eax, 0x813910ec'),
        (driver, '        rtl_reg 0x40\n        rtl_read eax',
         f'        mov     eax,{signature:#x}'),
        (driver, '        mov     [rtl_desc_poll], bp',
         '        mov     word [rtl_desc_poll],0xd9'),  # QEMU C+ transmit poll
        (driver, '.set_cp:\n        rtl_write ax', f'''.set_cp:
        cmp     ax,{cplus:#x}
        jne     .fail
        mov     ax,3                    ; turn on the actual QEMU C+ DMA
        rtl_write ax'''),
        (phy, '        rtl_reg 0x6c\n        rtl_read al', '        xor     eax,eax'),
        (phy, 'rtl8169_phy_read:\n', '''rtl8169_phy_read:
        mov     eax,0x80000000          ; PHYAR read complete, BMCR reset cleared
        clc
        ret
'''),
        (phy, 'rtl8169_phy_write:\n', f'''rtl8169_test_phy: db 0

rtl8169_phy_write:
        cmp     eax,{phy_write:#x}
        jne     @f
        mov     byte [rtl8169_test_phy],1
@@:
        clc
        ret
'''),
    ]
    if queue_timing is not None:
        edits.extend([
            (driver, '        rtl_reg 0x53\n        rtl_read al', '        mov     al,1'),
            (driver, '        mov     eax,ecx\n        rtl_write eax\n.coalesce:',
             f'        cmp     ecx,{queue_timing:#x}\n        jne     .fail\n.coalesce:'),
        ])
    edits.append((driver, init, '        cmp     byte [rtl8169_test_phy],1\n'
                  '        jne     .fail\n' + init))
    def verify_queue(peer, art):
        _, frames = NETWORK['packet_link'](peer)
        header = b'\xff' * 6 + NETWORK['GUEST_MAC'] + b'\x88\xb5'
        packets = [frame for frame in frames(2) if frame.startswith(header)]
        if packets != [header + bytes([i]) * 1500 for i in range(1, 35)]:
            raise ValueError(f'Unexpected RTL8169 burst: {[frame[14:15] for frame in packets]}')
        NETWORK['check_link'](peer, art, False, False, False, nic='rtl8139')
        print('PASS: RTL8169 32-slot C+ DMA, queue full, partial completion and wrap')

    if signature == 0:
        model = (HERE / 'rtl8169-tx-model.inc').read_text()
        edits.extend([
            (driver, 'rtl_desc_send:', model + '\nrtl_desc_send:'),
            (driver, '.ready:\n        mov     eax, 1', '.ready:\n        call    rtl_desc_test'),
            (driver, '        test    byte [net_tx_ring + rax + 3], 0x80', '''
        bt      [rtl_desc_test_held], r8d
        jc      .owned
        test    byte [net_tx_ring + rax + 3], 0x80'''),
            ('drivers/net/ethernet-data.inc', 'rtl_desc_pending: dd 0',
             'rtl_desc_pending: dd 0\nrtl_desc_test_held dd 0'),
        ])
    fixture = HARDWARE['fixture_kernel'](work, bin_dir, edits)
    NETWORK['check'](work / 'guest', fixture, nic='rtl8139',
                     peer_check=verify_queue if signature == 0 else None)
    print(f'PASS: PCI RTL8169 signature {signature:#010x}, PHY and C+ DMA')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=REPO / 'build/fasm2')
    opts = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-rtl.', dir='/tmp') as directory:
        work = Path(directory)
        with ThreadPoolExecutor(max_workers=3) as workers:
            cases = [workers.submit(check, work / f'{signature:08x}', opts.bin_dir.resolve(),
                                    signature, phy_write, cplus, queue_timing)
                     for signature, phy_write, cplus, queue_timing in VARIANTS]
            for case in cases:
                case.result()
