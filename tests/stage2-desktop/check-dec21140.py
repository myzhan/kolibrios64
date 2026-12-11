#!/usr/bin/env python3
"""Check DEC 21140 and 21143 media configuration and DMA in QEMU."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
hardware = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
DRIVER = 'drivers/net/dec21x4x.inc'
MEDIA = 'drivers/net/tulip-media.inc'
NWAY = 'drivers/net/tulip-nway.inc'


def check(work, bin_dir, mii, csr15, fixed, description):
    network = runpy.run_path(str(HERE / 'check-network.py'))
    model = (HERE / 'dec21140-model.inc').read_text() + (HERE / 'tulip-srom-model.inc').read_text()
    fixture_flags = (f'TULIP_FIXTURE_MII = {int(mii)}\nTULIP_FIXTURE_CSR15 = {int(csr15)}\n'
                     f'TULIP_FIXTURE_FIXED = {fixed}\n')
    edits = [
        ('drivers/net/ethernet-data.inc', 'tulip_srom_header: rb 26', '''tulip_srom_header: rb 26
fixture_gpio_step: db 0
fixture_mdio_step: db 0
fixture_mdio_command: dd 0
fixture_bmcr: dw 0x0c00
fixture_advert: dw 0
fixture_nway_cycles: db 0
fixture_nway_samples: db 0
fixture_nway_fault: db 0
fixture_nway_ready: db 0
tulip_fixture_command: dd 0
tulip_fixture_clock: db 0'''),
        (DRIVER, 'tulip_srom_read:\n', fixture_flags + model +
         '''\ntulip_srom_read:
        mov     dword [tulip_fixture_command],0
        mov     byte [tulip_fixture_clock],0
'''),
        (DRIVER, 'tulip_srom_clock:\n        out',
         'tulip_srom_clock:\n        jmp     tulip_fixture_clock_bit\n        out'),
        (MEDIA, 'tulip_gpio_write:\n        nic_port',
         'tulip_gpio_write:\n        jmp     dc21140_fixture_gpio\n        nic_port'),
        (DRIVER, '        mov     eax, value\n        out     dx, eax',
         '''        mov     eax, value
        if csr = 15
                call    dc21140_fixture_gpio
        end if
        out     dx, eax'''),
        (MEDIA, 'tulip_mdio_preamble:\n', '''tulip_mdio_preamble:
        mov     byte [fixture_mdio_step],0
        mov     dword [fixture_mdio_command],0
'''),
        (MEDIA, 'tulip_mdio_clock:\n        out',
         'tulip_mdio_clock:\n        jmp     dc21140_fixture_clock\n        out'),
        (MEDIA, '.up:\n        xor     ecx,ecx', '''.up:
        tulip_read 6
        and     eax,TULIP_FULL_DUPLEX or TULIP_TX_AT_10
        cmp     eax,TULIP_FULL_DUPLEX
        jne     .down
        xor     ecx,ecx'''),
    ]
    if fixed == 4:
        edits.extend([
            (NWAY, 'tulip_nway_trigger:\n', 'tulip_nway_trigger:\n        call    tulip_fixture_nway_start\n'),
            (NWAY, '        tulip_read 12\n', '        call    tulip_fixture_nway_status\n'),
            (DRIVER, '        tulip_read 12\n        xor     al,[tulip_link_invert]',
             '        call    tulip_fixture_nway_link\n        xor     al,[tulip_link_invert]'),
            (DRIVER, '        mov     ebx, TULIP_RX_COUNT\n.next:',
             '''        cmp     byte [fixture_nway_ready],1
        jne     .done
        mov     ebx, TULIP_RX_COUNT
.next:'''),
        ])
    elif fixed:
        edits.append((DRIVER, '.start_rx:\n', '''.start_rx:
        call    tulip_fixture_fixed_registers
        jnc     .fixture_rx
        tulip_write 0,1
        jmp     .fail
.fixture_rx:
'''))
    if not csr15:
        edits.append((DRIVER, '        tulip_read 12\n        xor     al,[tulip_link_invert]',
                      '''        xor     eax,eax
        cmp     byte [fixture_gpio_step],2
        sete    al
        shl     eax,2
        xor     al,[tulip_link_invert]'''))
        edits.append(('drivers/net/ethernet.inc', '.other_vendor:\n        cmp     ax,0x10b7',
                      '''.other_vendor:
        cmp     eax,0x00191011
        jne     .fixture_other
        mov     eax,0x00091011
.fixture_other:
        cmp     ax,0x10b7'''))
        network['NIC_NAMES']['tulip'] = 'DEC 21140 Tulip'
    image = hardware['fixture_kernel'](work / 'fixture', bin_dir, edits)
    network['check'](work / 'guest', image, nic='tulip')
    print(f'PASS: {description}, descriptor DMA and IPv4')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-dc21140.', dir='/tmp') as directory:
        work = Path(directory)
        with ThreadPoolExecutor(max_workers=2) as workers:
            cases = [
                ('compact', False, False, 0, 'DEC 21140 fixed 100BASE-TX and CSR12 sense'),
                ('csr12', True, False, 0, 'DEC 21140 CSR12, second PHY and autonegotiation'),
                ('csr15', True, True, 0, 'DEC 21143 CSR15, second PHY and autonegotiation'),
                ('sia', False, True, 1, 'DEC 21143 fixed 10BASE-T with SIA overrides'),
                ('sym', False, True, 2, 'DEC 21143 board reset and active-low SYM sense'),
                ('bnc', False, True, 3, 'DEC 21143 fixed BNC with SIA defaults'),
                ('nway', False, True, 4, 'DEC 21143 NWay 100-full, legacy 10-half and forced 100-half'),
            ]
            runs = [workers.submit(check, work / name, args.bin_dir.resolve(), *case)
                    for name, *case in cases]
            for run in runs:
                run.result()
