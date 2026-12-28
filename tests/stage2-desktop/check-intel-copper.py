#!/usr/bin/env python3
"""Check original Intel copper variants with a QEMU e1000 back end."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import runpy
import tempfile


HERE = Path(__file__).resolve().parent
HARDWARE = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ETHERNET = 'drivers/net/ethernet.inc'
INTEL = 'drivers/net/i8254x.inc'
NVM = 'drivers/net/i8254x-nvm.inc'
FIBER = 'drivers/net/i8254x-fiber.inc'
GPIO_MDIO = 'drivers/net/i82543-mdio.inc'
IGP = 'drivers/net/i82541-igp.inc'
IGP_MODELS = (0x1013, 0x1076)
FIFO_MODELS = (0x1019, 0x1075)
ID_VARIANTS = (0x100a, 0x105b, 0x1107, 0x1112)
EARLY_PCIX_VARIANTS = (0x1107, 0x1112)
FIFO = 'drivers/net/i82547.inc'


def check_variant(work, bin_dir, model, target, shadow, second_port):
    network = runpy.run_path(str(HERE / 'check-network.py'))
    pcix = target in EARLY_PCIX_VARIANTS
    nic = 'e1000-82544gc' if pcix else 'e1000'
    emulated_id = 0x100c if pcix else 0x100e
    # Substitute only the legacy device ID, after the PCH probes.
    match = '        mov     ecx, eax\n        call    i8254x_match_fiber'
    edits = [
        (ETHERNET, match, f'''        cmp     eax, {emulated_id:#x}
        jne     .fixture_intel_other
        mov     eax, {target:#x}
.fixture_intel_other:
{match}'''),
        (INTEL, '        mov     r12d, eax', f'        mov     r12d, {(target << 16) | 0x8086:#x}'),
    ]
    gpio_mdio = target == 0x1004
    igp = target in IGP_MODELS + FIFO_MODELS
    early_fifo = target == 0x1019
    if gpio_mdio:
        marker = '        mov     r9d, [rdi]\n        mov     eax, r15d'
        edits.append((GPIO_MDIO, marker, marker.replace('mov     r9d, [rdi]', 'call    fixture_mdio_sample')))
        marker = 'I82543_MDC_OUT = 1 shl 25\n'
        edits.append((GPIO_MDIO, marker, marker + '\n' + (HERE / 'intel-gpio-mdio-fixture.inc').read_text()))
    elif shadow:
        # QEMU's emulated MAC only handles reset through MMIO CTRL.
        marker = '        mov     [rdi + 4], eax         ; CTRL_DUP'
        edits.append((INTEL, marker, marker + '\n        mov     [rdi], eax'))
    elif target not in FIFO_MODELS:
        marker = '        out     dx, eax\n        clc\n        ret'
        edits.append((FIBER, marker, marker.replace('        clc', '        mov     [rdi], eax\n        clc')))
    if igp:
        marker = 'i8254x_mdic:\n'
        edits.append((INTEL, marker, marker + '        jmp     fixture_igp_mdic\nfixture_mac_mdic:\n'))
        marker = 'I82541_PHY_TX_CONTROL = 0x2f5b\n'
        edits.append((IGP, marker, marker + '\n' + (HERE / 'intel-igp-fixture.inc').read_text()))
    if early_fifo:
        edits.extend(fifo_fixture())
    if pcix:
        edits.extend(pcix_fixture())
    if second_port:
        marker = '        test    dword [rdi + 8], 4'
        edits.append((NVM, marker, '        mov     eax, [rdi + 8]\n'
                      '        or      eax, 4\n        test    eax, 4'))

    fixture = HARDWARE['fixture_kernel'](work / 'fixture', bin_dir, edits)

    def peer_check(peer, art):
        check_link = network['check_link']
        if second_port:
            check_link.__globals__['GUEST_MAC'] = bytes.fromhex('525400123457')
        check_link(peer, art, False, False, False, nic=nic, link_toggle=second_port or gpio_mdio or igp)

    network['check'](work / 'guest', fixture, nic=nic, peer_check=peer_check)
    phy = 'GPIO Clause 22' if gpio_mdio else 'paged IGP PHY' if igp else 'MDIC'
    address = 'EEPROM autoload' if igp else 'Microwire'
    print(f'PASS: {model}, {address}, {phy} negotiation and legacy DMA')


def fifo_fixture():
    return [
        (FIFO, 'i82547_reserve_tx:\n', '''fixture_fifo_phase db 0
fixture_fifo_tail dd 0

i82547_reserve_tx:
        cmp     ecx, 1400
        jb      .fixture_positioned
        cmp     byte [fixture_fifo_phase], 0
        jne     .fixture_positioned
        mov     dword [intel_fifo_head], 10000
        mov     rax, [intel_tx_tail]
        mov     eax, [rax]
        mov     [fixture_fifo_tail], eax
        mov     byte [fixture_fifo_phase], 1
.fixture_positioned:
'''),
        (FIFO, '        test    dword [r10 + 8], 1     ; STATUS.FD',
         '        cmp     byte [fixture_fifo_phase], 1  ; force half duplex for the crossing'),
        (FIFO, '        cmp     eax, [r10 + I82547_TDFT]', '''        cmp     byte [fixture_fifo_phase], 1
        jne     .fixture_check_tail
        mov     eax, [r10 + 0x3818]
        cmp     eax, [fixture_fifo_tail]
        jne     .out
        cmp     byte [net_tx_busy], 1
        jne     .out
        mov     byte [fixture_fifo_phase], 2
        jmp     .out                  ; the FIFO is still draining on this poll
.fixture_check_tail:
        cmp     eax, [r10 + I82547_TDFT]'''),
        (FIFO, '        xor     ecx, ecx\n        xchg    ecx, [intel_fifo_pending]',
         '        mov     byte [fixture_fifo_phase], 3\n'
         '        xor     ecx, ecx\n        xchg    ecx, [intel_fifo_pending]'),
        (INTEL, 'i8254x_publish_tx:\n', '''i8254x_publish_tx:
        cmp     ecx, 1400
        jb      .fixture_permit
        cmp     byte [fixture_fifo_phase], 3
        jne     .fixture_deny
.fixture_permit:
'''),
        (INTEL, '        inc     qword [net_tx_packets]\n        ret',
         '        inc     qword [net_tx_packets]\n.fixture_deny:\n        ret'),
    ]


def pcix_fixture():
    return [
        (INTEL, '        test    dword [rdi + 8], I8254X_STATUS_PCIX',
         '        test    r13d, INTEL_DEVICE_82544'),
        (INTEL, '        lea     r10, [net_tx_ring + rax]\n        xor     r8d, r8d', '''        lea     r10, [net_tx_ring + rax]
        mov     r8, [r10]
        lea     r8, [r8 + rcx - 1]
        test    r8b, 4
        jnz     .fixture_odd_dword
        ret                            ; a wrong DMA ending must fail the peer check
.fixture_odd_dword:
        xor     r8d, r8d'''),
    ]


def check(bin_dir, gpio_only=False, igp_only=False, fifo_only=False, id_variants_only=False):
    cases = (
        ('82543GC copper', 0x1004, False, False),
        ('82540EP onboard', 0x1016, False, False),
        ('82545GM', 0x1026, True, False),
        ('82546EB second port', 0x1010, False, True),
        ('82546GB quad', 0x10b5, True, False),
        ('82541EI', 0x1013, False, False),
        ('82541GI rev2', 0x1076, False, False),
        ('82547EI', 0x1019, False, False),
        ('82547GI rev2', 0x1075, False, False),
        ('82540EM 100a', 0x100a, False, False),
        ('82546GB 105b second port', 0x105b, True, True),
        ('82544EI 1107 PCI-X', 0x1107, False, False),
        ('82544GC 1112 PCI-X', 0x1112, False, False),
    )
    if gpio_only:
        cases = cases[:1]
    if igp_only:
        cases = [case for case in cases if case[1] in IGP_MODELS]
    if fifo_only:
        cases = [case for case in cases if case[1] in FIFO_MODELS]
    if id_variants_only:
        cases = [case for case in cases if case[1] in ID_VARIANTS]
    with tempfile.TemporaryDirectory(prefix='k64-intel-copper.', dir='/tmp') as directory:
        with ThreadPoolExecutor(max_workers=2) as workers:
            jobs = [workers.submit(check_variant, Path(directory) / f'v{i}', bin_dir, *case)
                    for i, case in enumerate(cases)]
            for job in jobs:
                job.result()


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=HARDWARE['REPO'] / 'build/fasm2')
    only = parser.add_mutually_exclusive_group()
    only.add_argument('--gpio-only', action='store_true')
    only.add_argument('--igp-only', action='store_true')
    only.add_argument('--82547-only', dest='fifo_only', action='store_true')
    only.add_argument('--id-variants-only', action='store_true')
    args = parser.parse_args()
    check(args.bin_dir.resolve(), args.gpio_only, args.igp_only, args.fifo_only, args.id_variants_only)
