#!/usr/bin/env python3
"""Exercise Intel optical and SerDes setup with QEMU's Microwire and DMA."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import runpy
import tempfile


HERE = Path(__file__).resolve().parent
HARDWARE = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ETHERNET = 'drivers/net/ethernet.inc'
INTEL = 'drivers/net/i8254x.inc'
FIBER = 'drivers/net/i8254x-fiber.inc'
NVM = 'drivers/net/i8254x-nvm.inc'


def optical_mdic_fixture(serdes):
    # QEMU's copper model has no paged optical PHY. Each command must
    # agree with the erratum sequence and restore the original page.
    commands = [
        (0x083d0000, 0x0012),
        (0x043d0005, 0),
        (0x083e0000, 0xa155),
        (0x043ea055, 0),
        (0x043d0004, 0),
        (0x083e0000, 0x1034),
        (0x043e1834, 0),
        (0x043d0012, 0),
    ]
    if serdes:
        commands.insert(0, (0x043a0000, 0))  # EEPROM word 6 of QEMU e1000 is zero.
    table = '\n'.join(f'        dd {command:#x}, {result:#x}' for command, result in commands)
    return [
        (INTEL, 'i8254x_mdic:\n',
         f'''fiber_fixture_mdic:
{table}
i8254x_mdic:
        mov     ecx,[fiber_fixture_step]
        cmp     ecx,{len(commands)}
        jae     .fixture_mismatch
        cmp     eax,[fiber_fixture_mdic+rcx*8]
        jne     .fixture_mismatch
        mov     eax,[fiber_fixture_mdic+rcx*8+4]
        inc     dword [fiber_fixture_step]
        clc
        ret
.fixture_mismatch:
        stc
        ret
'''),
        ('drivers/net/ethernet-data.inc', 'intel_rx_dma:     dq 0',
         'intel_rx_dma:     dq 0\nfiber_fixture_step: dd 0'),
        (FIBER, '.pcs:\n', f'''.pcs:
        cmp     dword [fiber_fixture_step],{len(commands)}
        je      .fixture_pcs
        stc
        jmp     .out
.fixture_pcs:
'''),
    ]


def check_variant(work, bin_dir, target, nic, host_id):
    network = runpy.run_path(str(HERE / 'check-network.py'))
    edits = [
        (ETHERNET, '        cmp     eax, 0x10008086',
         f'''        cmp     eax, {host_id:#x}
        jne     .fixture_other
        mov     eax, {target:#x}
.fixture_other:
        cmp     eax, 0x10008086'''),
        (INTEL, '        mov     r12d, eax', f'        mov     r12d, {target:#x}'),
    ]
    if target == 0x10008086:
        # The model uses modern registers. Remap only the aperture offsets
        # and advertise revision 2.0. EEPROM bits and DMA are from QEMU.
        edits.extend([
            (ETHERNET, '        sub     al, 2', '        mov     al, 2\n        sub     al, 2'),
            (INTEL, 'I82542_RX_QUEUE = 0x0110', 'I82542_RX_QUEUE = 0x2800'),
            (INTEL, 'I82542_TX_QUEUE = 0x0420', 'I82542_TX_QUEUE = 0x3800'),
            (FIBER, 'I82542_RAR = 0x0040', 'I82542_RAR = 0x5400'),
            (FIBER, 'I82542_MTA = 0x0200', 'I82542_MTA = 0x5200'),
        ])
    if target >> 16 in (0x1009, 0x1011, 0x1012):
        # QEMU accepts the two register-port writes but doesn't forward
        # them to the MAC. Mirror the reset into the emulated MMIO CTRL.
        marker = '        out     dx, eax\n        clc\n        ret'
        edits.append((FIBER, marker, marker.replace('        clc', '        mov     [rdi], eax\n        clc')))
    if target >> 16 in (0x1027, 0x1028, 0x107a, 0x107b):
        marker = '        mov     [rdi + 4], eax         ; CTRL_DUP'
        edits.append((INTEL, marker, marker + '\n        mov     [rdi], eax'))
        edits.extend(optical_mdic_fixture(target >> 16 in (0x1028, 0x107b)))
    second_port = target >> 16 in (0x1012, 0x107b)
    if second_port:
        marker = '        test    dword [rdi + 8], 4'
        edits.append((NVM, marker, '        mov     eax, [rdi + 8]\n'
                      '        or      eax, 4\n        test    eax, 4'))

    fixture = HARDWARE['fixture_kernel'](work / 'fixture', bin_dir, edits)
    network['NIC_NAMES'][nic] = ('Intel 82542 Fiber' if target == 0x10008086
                                 else 'Intel 8254x 1000BASE-X')

    def peer_check(peer, art):
        check_link = network['check_link']
        if second_port:
            check_link.__globals__['GUEST_MAC'] = bytes.fromhex('525400123457')
        check_link(peer, art, False, False, False, nic=nic, link_toggle=second_port)

    network['check'](work / 'guest', fixture, nic=nic, peer_check=peer_check)
    print(f'PASS Intel PCI {target >> 16:04x} fiber initialization and DMA')


def check(bin_dir):
    cases = [
        (0x10008086, 'e1000', 0x100e8086),
        (0x10018086, 'e1000', 0x100e8086),
        (0x10098086, 'e1000-82544gc', 0x100c8086),
        (0x10118086, 'e1000-82545em', 0x100f8086),
        (0x10128086, 'e1000-82545em', 0x100f8086),
        (0x10278086, 'e1000-82545em', 0x100f8086),
        (0x10288086, 'e1000-82545em', 0x100f8086),
        (0x107a8086, 'e1000-82545em', 0x100f8086),
        (0x107b8086, 'e1000-82545em', 0x100f8086),
    ]
    with tempfile.TemporaryDirectory(prefix='k64-intel.', dir='/tmp') as directory:
        with ThreadPoolExecutor(max_workers=3) as workers:
            jobs = [workers.submit(check_variant, Path(directory) / f'v{i}', bin_dir, *case)
                    for i, case in enumerate(cases)]
            for job in jobs:
                job.result()


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=HARDWARE['REPO'] / 'build/fasm2')
    check(parser.parse_args().bin_dir.resolve())
