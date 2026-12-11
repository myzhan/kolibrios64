#!/usr/bin/env python3
"""Check Realtek register BARs and PHY commands with QEMU C+ packet DMA."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import runpy
import tempfile


HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
REGS = 'drivers/net/rtl-registers.inc'
NO_PIO = (REGS, '.choose:\n        mov     [net_iobase],si',
          '.choose:\n        xor     esi,esi\n        mov     [net_iobase],si')
VARIANTS = (
    ('rtl8168e', 0x816810ec, 0x2c100700, 32, 0x60, True),
    ('rtl8168dp-first', 0x816810ec, 0x28800700, 27, 0xb0, True),
    ('rtl8168dp', 0x816810ec, 0x28a00700, 28, 0x60, True),
    ('rtl8168h', 0x816810ec, 0x54100700, 46, 0xb8, True),
    ('rtl8105e', 0x813610ec, 0x40900700, 29, 0x60, False),
)


def check(work, bin_dir, name, pci_id, signature, revision, phy_port, gigabit):
    driver = 'drivers/net/rtl8169.inc'
    pcie = 'drivers/net/rtl8168-pcie.inc'
    phy = 'drivers/net/rtl8169-phy.inc'
    command_base = 0x52000000 if phy_port == 0xb8 else 0
    commands = [0x80040de1]
    if gigabit:
        commands.append(0x80090200)
    commands.append(0x80001200)
    if revision == 27:
        commands.insert(0, 0x00040000)
    encoded = ','.join(hex(cmd | command_base) for cmd in commands)
    decode = 1 if name == 'rtl8105e' else 2
    init = '        rtl_reg 0x37\n        mov     al, 0x0c'
    edits = [
        ('drivers/net/ethernet.inc', f'cmp     eax, {pci_id:#x}', 'cmp     eax, 0x813910ec'),
        (driver, '        rtl_reg 0x40\n        rtl_read eax', f'        mov     eax,{signature:#x}'),
        (driver, '        mov     [rtl_desc_poll], bp', '        mov     word [rtl_desc_poll],0xd9'),
        (driver, '.pcie_phy:\n        call    rtl_pcie_phy', f'''.pcie_phy:
        lea     ecx,[r15+4]
        call    pci_cfg_read
        and     al,7
        cmp     al,{decode}
        jne     .fail
        call    rtl_pcie_phy'''),
        (driver, '.set_cp:\n        rtl_write ax', '''.set_cp:
        cmp     ax,8
        jne     .fail
        mov     ax,3                    ; enable actual C+ DMA in the QEMU fixture
        rtl_write ax'''),
        (pcie, '        rtl_reg 0x6c\n        rtl_read al', '        mov     al,2'),
        (phy, 'rtl8169_phy_read:\n', f'''rtl8168_test_commands dd {encoded}
rtl8168_test_progress db 0
rtl8168_test_control db 0

rtl8169_phy_read:
        cmp     r12d,{revision}
        jne     rtl8168_test_failure
        cmp     eax,{(0x40000 | command_base):#x}
        jne     rtl8168_test_failure
        mov     ecx,{phy_port:#x}
        add     rcx,[rtl_desc_regs]
        cmp     rdx,rcx
        jne     rtl8168_test_failure
        mov     eax,0x80000c01          ; completion, pause bits and Ethernet selector
        clc
        ret
rtl8168_test_failure:
        stc
        ret
'''),
        (phy, 'rtl8169_phy_write:\n', f'''rtl8169_phy_write:
        movzx   ecx,byte [rtl8168_test_progress]
        cmp     ecx,{len(commands)}
        jae     rtl8168_test_failure
        cmp     eax,[rtl8168_test_commands+rcx*4]
        jne     rtl8168_test_failure
        mov     ecx,{phy_port:#x}
        add     rcx,[rtl_desc_regs]
        cmp     rdx,rcx
        jne     rtl8168_test_failure
        inc     byte [rtl8168_test_progress]
        xor     eax,eax
        ret
'''),
        (driver, init, f'''        cmp     byte [rtl8168_test_progress],{len(commands)}
        jne     .fail
        lea     ecx,[r15+4]
        call    pci_cfg_read
        and     al,7
        cmp     al,{decode|4}
        jne     .fail
{init}'''),
    ]
    if name == 'rtl8168h':
        edits.append(NO_PIO)
    if name == 'rtl8105e':
        # The real QEMU memory BAR is smaller in this modeled variant.
        bar_mask = '        mov     esi,eax\n        lea     ecx,[rbx+r12]'
        edits.append(('drivers/bus/pci-bars.inc', bar_mask, bar_mask.replace('esi,eax', 'esi,0xffffff80')))
    if revision == 27:
        edits.extend([
            (pcie, '        rtl_reg 0xb0\n        rtl_write eax', '''        rtl_reg 0xb0
        call    rtl8169_phy_write       ; inspect OCPDR payload in the fixture
        jc      .out'''),
            (pcie, '        rtl_reg 0xb0\n        rtl_read eax', '        mov     eax,0x00000c01'),
            (pcie, 'rtl_dp_command:\n', f'''rtl_dp_command:
        movzx   ecx,byte [rtl8168_test_control]
        cmp     ecx,{len(commands)+1}
        jae     rtl8168_test_failure
        mov     edx,0x8000f060
        cmp     ecx,1
        jne     @f
        mov     edx,0x0000f060
@@:
        cmp     eax,edx
        jne     rtl8168_test_failure
        inc     byte [rtl8168_test_control]
        clc
        ret
'''),
        ])
    fixture = HW['fixture_kernel'](work, bin_dir, edits)
    # Each fixture publishes the name associated with its actual PCI family.
    network = runpy.run_path(str(HERE / 'check-network.py'))
    network['NIC_NAMES']['rtl8139'] = 'Realtek RTL8168/8111' if gigabit else 'Realtek RTL810x'
    network['check'](work / 'guest', fixture, nic='rtl8139')
    print(f'PASS: {name}, MAC revision {revision}, {"PIO" if decode == 1 else "MMIO"}, MII and C+ DMA')


def check_cplus(work, bin_dir):
    edits = [NO_PIO, ('drivers/net/rtl8169.inc', '.reset_chip:\n        rtl_reg 0x3c', '''.reset_chip:
        lea     ecx,[r15+4]
        call    pci_cfg_read
        and     al,7
        cmp     al,6
        jne     .fail
        cmp     qword [rtl_desc_regs],0
        jns     .fail
        rtl_reg 0x3c''')]
    fixture = HW['fixture_kernel'](work, bin_dir, edits)
    network = runpy.run_path(str(HERE / 'check-network.py'))
    network['check'](work / 'guest', fixture, nic='rtl8139')
    print('PASS: RTL8139C+ on its actual QEMU memory BAR with I/O decode off')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-rtl-pcie.', dir='/tmp') as directory:
        with ThreadPoolExecutor(max_workers=3) as workers:
            cases = [workers.submit(check, Path(directory) / variant[0], args.bin_dir.resolve(), *variant)
                     for variant in VARIANTS]
            cases.append(workers.submit(check_cplus, Path(directory) / 'rtl8139-mmio', args.bin_dir.resolve()))
            for case in cases:
                case.result()
