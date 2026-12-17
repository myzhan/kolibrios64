#!/usr/bin/env python3
"""Exercise RTL8139 four-slot TX using real QEMU DMA with delayed TSD ownership."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
hardware = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
network = runpy.run_path(str(HERE / 'check-network.py'))


def check(bin_dir):
    driver = 'drivers/net/rtl8139.inc'
    model = (HERE / 'rtl8139-tx-model.inc').read_text()
    network['NIC_NAMES']['rtl8139'] = 'Realtek RTL8139'
    edits = [
        # QEMU advertises C+ but also implements the legacy TSD registers.
        ('drivers/net/ethernet.inc', '        jne     .rtl_legacy', '        jmp     .rtl_legacy'),
        (driver, 'rtl8139_init:', model + '\nrtl8139_init:'),
        (driver, '        call    rtl8139_carrier\n        mov     eax, 1',
         '        call    rtl8139_carrier\n        call    rtl_tx_probe'),
        (driver, '        test    eax, RTL_TSD_OWN\n        jz      .skip', '''
        bt      [rtl_test_held], r8d
        jnc     .visible
        and     eax, not RTL_TSD_OWN
.visible:
        bt      [rtl_test_abort], r8d
        jnc     .status
        or      eax, RTL_TSD_ABORT
.status:
        test    eax, RTL_TSD_OWN
        jz      .skip'''),
        (driver, '        out     dx, eax\n.skip:',
         '        out     dx, eax\n        inc     byte [rtl_test_cleared]\n.skip:'),
        ('drivers/net/ethernet-data.inc', 'rtl_tx_pending:   dd 0', '''rtl_tx_pending:   dd 0
rtl_test_held dd 0
rtl_test_abort dd 0
rtl_test_cleared db 0
align 8'''),
    ]

    def verify(peer, art):
        _, frames = network['packet_link'](peer)
        header = b'\xff' * 6 + network['GUEST_MAC'] + b'\x88\xb5'
        packets = [p for p in frames(1) if p.startswith(header)]
        if packets != [header + bytes([i]) * 1500 for i in range(1, 7)]:
            raise ValueError(f'RTL8139 TX probe sent unexpected frames {[p[14:15] for p in packets]}')
        network['check_link'](peer, art, False, False, False, nic='rtl8139', link_toggle=True)

    with tempfile.TemporaryDirectory(prefix='k64-rtl8139-tx-', dir='/tmp') as tmp:
        work = Path(tmp)
        fixture = hardware['fixture_kernel'](work, bin_dir, edits)
        network['check'](work / 'guest', fixture, nic='rtl8139', peer_check=verify)
    print('PASS RTL8139 four DMA slots, backpressure, out-of-order completion, wrap and abort clear')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', required=True, type=Path)
    check(parser.parse_args().bin_dir.resolve())
