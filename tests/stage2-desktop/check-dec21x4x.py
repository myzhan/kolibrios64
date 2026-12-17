#!/usr/bin/env python3
"""Exercise 21040 and 21041 register paths with QEMU's Tulip DMA engine."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
hardware = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
DRIVER = 'drivers/net/dec21x4x.inc'


def check_variant(work, bin_dir, name, pci_id, prom, wide_srom=False):
    network = runpy.run_path(str(HERE / 'check-network.py'))
    burst = (HERE / 'tulip-tx-model.inc').read_text()
    edits = [
        (DRIVER, 'tulip_init:', burst + '\ntulip_init:'),
        (DRIVER, '.sample_carrier:\n        call    tulip_carrier\n        mov     eax, 1',
         '.sample_carrier:\n        call    tulip_carrier\n        call    tulip_fixture_burst'),
        ('drivers/net/ethernet.inc', '        cmp     eax, 0x00191011',
         f'''        cmp     eax,0x00191011
        jne     .fixture_other
        mov     eax,{pci_id:#x}
.fixture_other:
        cmp     eax, 0x00191011'''),
        (DRIVER, '        tulip_read 12\n        xor     al,[tulip_link_invert]',
         '        xor     eax,eax             ; fixture has carrier on 10BASE-T\n        xor     al,[tulip_link_invert]'),
        (DRIVER, '        tulip_read 9\n        test    eax,0x8000',
         f'        mov     eax,{0x8000 if prom else 0:#x}\n        test    eax,0x8000'),
    ]
    if prom:
        edits.extend([
            (DRIVER, '\n; The 21040 exposes',
             '\ntulip_fixture_prom db 0x52,0x54,0,0x12,0x34,0x56\n\n; The 21040 exposes'),
            (DRIVER, '        tulip_read 9\n        test    eax,eax\n        jns     .store',
             '''        cmp     ecx,100000
        jne     .fixture_byte
        mov     eax,0x80000000        ; one busy read per byte
        jmp     .fixture_status
.fixture_byte:
        mov     eax,6
        sub     eax,r9d
        movzx   eax,byte [tulip_fixture_prom+rax]
.fixture_status:
        test    eax,eax
        jns     .store'''),
        ])
    if wide_srom:
        srom = (HERE / 'dec21x4x-srom.inc').read_text() + (HERE / 'tulip-srom-model.inc').read_text()
        edits.extend([
            (DRIVER, 'tulip_srom_read:\n', srom + '\ntulip_srom_read:\n'
             '        mov     dword [tulip_fixture_command],0\n'
             '        mov     byte [tulip_fixture_clock],0\n'),
            (DRIVER, 'tulip_srom_clock:\n        out',
             'tulip_srom_clock:\n        jmp     tulip_fixture_clock_bit\n        out'),
            ('drivers/net/ethernet-data.inc', 'tulip_srom_header: rb 26',
             'tulip_srom_header: rb 26\ntulip_fixture_command: dd 0\ntulip_fixture_clock: db 0'),
        ])
    image = hardware['fixture_kernel'](work / 'fixture', bin_dir, edits)
    network['NIC_NAMES']['tulip'] = 'DEC 21041 Tulip' if pci_id == 0x00141011 else 'DEC 21040 Tulip'
    def check_peer(peer, art):
        _, frames = network['packet_link'](peer)
        header = b'\xff' * 6 + network['GUEST_MAC'] + b'\x88\xb5'
        sent = [p for p in frames(1) if p.startswith(header)]
        if sent != [header + bytes([i]) * 1500 for i in range(1, 6)]:
            raise ValueError(f'Tulip ring sent unexpected payloads {[p[14:15] for p in sent]}')
        network['check_link'](peer, art, False, False, False, nic='tulip')

    network['check'](work / 'guest', image, nic='tulip', peer_check=check_peer)
    print(f'PASS: {name}, descriptor DMA and IPv4')


def check(bin_dir):
    variants = (('DEC 21040 byte PROM', 0x00021011, True, False),
                ('DEC 21041 six-bit SROM', 0x00141011, False, False),
                ('DEC 21041 compatibility mode', 0x00141011, True, False),
                ('DEC 21041 eight-bit SROM', 0x00141011, False, True))
    with tempfile.TemporaryDirectory(prefix='k64-dec.', dir='/tmp') as tmp:
        with ThreadPoolExecutor(max_workers=2) as workers:
            futures = [workers.submit(check_variant, Path(tmp) / f'v{index}', bin_dir, *variant)
                       for index, variant in enumerate(variants)]
            for future in futures:
                future.result()


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    check(parser.parse_args().bin_dir.resolve())
