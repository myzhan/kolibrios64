#!/usr/bin/env python3
"""Check PCnet/FAST III and PCnet/Home against QEMU's PCI DMA engine."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
REGISTERS = 'drivers/net/pcnet-registers.inc'


def check(work, bin_dir, *, home):
    network = runpy.run_path(str(HERE / 'check-network.py'))
    device = 0x2001 if home else 0x2625
    revision = 0x2626 if home else 0x2625
    model = f'PCNET_FIXTURE_HOME = {int(home)}\n' + (HERE / 'pcnet-model.inc').read_text()
    edits = [
        ('drivers/net/ethernet.inc', '        cmp     eax, 0x20001022',
         f'''        cmp     eax,0x20001022
        jne     @f
        mov     eax,{device:#06x} shl 16 or 0x1022
@@:
        cmp     eax, 0x20001022'''),
        ('drivers/net/ethernet-data.inc', 'pcnet_dwio:       db 0', '''pcnet_dwio:       db 0
fixture_pcnet_phy_control: dw 0x0400
fixture_pcnet_bmcr: dw 0x0400
fixture_pcnet_mii_address: dw 0
fixture_pcnet_mii_step: db 0
fixture_pcnet_sram_size: db 0
fixture_pcnet_sram_split: db 0
fixture_pcnet_retry: db 0
fixture_pcnet_home_phy: dw 0x0403'''),
        (REGISTERS, 'pcnet_csr_read:\n', model + f'''
pcnet_csr_read:
        cmp     ecx,88
        je      .revision_low
        cmp     ecx,89
        je      .revision_high
        jmp     .port
.revision_low:
        call    .port
        mov     eax,({revision:#06x} shl 12 or 3) and 0xffff
        ret
.revision_high:
        mov     eax,{revision:#06x} shr 4
        ret
.port:
'''),
        (REGISTERS, 'pcnet_bcr_read:\n', '''pcnet_bcr_read:
        jmp     pcnet_fixture_read
pcnet_fixture_read_port:
'''),
        (REGISTERS, 'pcnet_bcr_write:\n', '''pcnet_bcr_write:
        jmp     pcnet_fixture_write
pcnet_fixture_write_port:
'''),
        # Fail the sixth DMA allocation once. Verify real PMM accounting and
        # cleanup before retrying the same ring with all pages available.
        ('drivers/net/pcnet.inc', '.port_ready:', '''.port_ready:
        mov     r15, [mm_pmm_state + MM_PMM_STATE.allocated_pages]'''),
        ('drivers/net/pcnet.inc', '        call    pmm_alloc_page', '''
        cmp     ebp, 5
        jne     .allocate
        cmp     byte [fixture_pcnet_retry], 0
        jne     .allocate
        inc     byte [fixture_pcnet_retry]
        mov     eax, MM_ENOMEM
        jmp     .allocated
.allocate:
        call    pmm_alloc_page
.allocated:'''),
        ('drivers/net/pcnet.inc', '.release_pages:', '''.release_pages:
        test    ebp, ebp
        jnz     .free
        cmp     byte [fixture_pcnet_retry], 1
        jne     .fail
        cmp     r15, [mm_pmm_state + MM_PMM_STATE.allocated_pages]
        jne     .fail
        lea     rdi, [pcnet_pages]
        xor     eax, eax
        mov     ecx, PCNET_SLOTS
        repe scasd
        jne     .fail
        inc     byte [fixture_pcnet_retry]
        jmp     .port_ready
.free:'''),
        ('drivers/net/pcnet.inc', '        call    pcnet_carrier\n        mov     eax,1',
         '        call    pcnet_carrier\n        call    pcnet_fixture_burst'),
        ('drivers/net/pcnet.inc', '        mov     ebx, PCNET_SLOTS\n.next:',
         '''        call    pcnet_fixture_ready
        jc      .out
        mov     ebx, PCNET_SLOTS
.next:'''),
    ]
    if home:
        # Switch the QEMU device to DWIO before the real access probe.
        edits.append((REGISTERS, 'pcnet_reset:\n        sub     rsp,40',
                      '''pcnet_reset:
        nic_port 0x10
        xor     eax,eax
        out     dx,eax
        sub     rsp,40'''))
    fixture = HW['fixture_kernel'](work / 'fixture', bin_dir, edits)

    def check_peer(peer, art):
        _, frames = network['packet_link'](peer)
        header = b'\xff' * 6 + network['GUEST_MAC'] + b'\x88\xb5'
        burst = [p for p in frames(1) if p.startswith(header)]
        if burst != [header + bytes([i]) * 1500 for i in range(1, 34)]:
            raise ValueError(f'PCnet TX ring sent unexpected packets {[p[14:15] for p in burst]}')
        network['check_link'](peer, art, False, False, False, nic='pcnet', link_toggle=True)

    network['check'](work / 'guest', fixture, nic='pcnet', peer_check=check_peer)
    print(f'PASS: PCnet/{"Home DWIO and 10BASE-T" if home else "FAST III SRAM and MII"}, 32-slot DMA, allocation recovery and carrier transitions')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-pcnet.', dir='/tmp') as folder:
        root = Path(folder)
        with ThreadPoolExecutor(max_workers=2) as workers:
            cases = [workers.submit(check, root / name, args.bin_dir.resolve(), home=home)
                     for name, home in [('fast', False), ('home', True)]]
            for case in cases:
                case.result()
