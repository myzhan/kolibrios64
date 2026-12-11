#!/usr/bin/env python3
"""Verify I218 startup and recovery paths with a QEMU e1000e MAC."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import runpy
import tempfile


HERE = Path(__file__).resolve().parent
HARDWARE = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ETHERNET = 'drivers/net/ethernet.inc'
INTEL = 'drivers/net/i8254x.inc'
I218 = 'drivers/net/i218.inc'
NVM = 'drivers/net/i218-nvm.inc'


def check_variant(work, bin_dir, mode):
    network = runpy.run_path(str(HERE / 'check-network.py'))
    marker = '        cmp     eax, 0x10d38086         ; 82574L PCIe\n        je      .i82574'
    edits = [
        (ETHERNET, marker, marker.replace('je      .i82574', 'je      .i218')),
        (I218, 'I218_EXTCNF = 0x0f00\n',
         'I218_EXTCNF = 0x0f00\n' + f'I218_TEST_SMBUS = {int(mode == "SMBus recovery")}\n'
         + (HERE / 'intel-i218-fixture.inc').read_text()),
        (INTEL, 'i8254x_mdic:\n', 'i8254x_mdic:\n        jmp     fixture_i218_mdic\nfixture_i218_mac_mdic:\n'),
        (INTEL, '        call    i218_init\n        jc      .unmap', '''        call    i218_init
        jc      .unmap
        cmp     byte [fixture_i218_config], 31
        jne     .unmap
        test    dword [rdi + I218_EXTCNF], I218_SWFLAG
        jnz     .unmap
        test    dword [rdi + 0x18], I218_FORCE_SMBUS
        jnz     .unmap'''),
    ]
    if mode == 'flash fallback':
        edits.extend(flash_fixture())
    fixture = HARDWARE['fixture_kernel'](work / 'fixture', bin_dir, edits)
    network['NIC_NAMES']['e1000e'] = 'Intel I218-V Ethernet'

    def peer_check(peer, art):
        if mode == 'flash fallback':
            network['check_link'].__globals__['GUEST_MAC'] = bytes.fromhex('525400123457')
        network['check_link'](peer, art, False, False, False, nic='e1000e', link_toggle=True)

    network['check'](work / 'guest', fixture, nic='e1000e', peer_check=peer_check)
    print(f'PASS: I218-V {mode}, PHY ownership, negotiation and DMA')


def flash_fixture():
    return [
        (I218, '        call    i8254x_read_loaded_station ; RAL0/RAH0 populated by the PCH flash',
         '''        mov     dword [rdi + I8254X_RAR], 0
        mov     dword [rdi + I8254X_RAR + 4], 0
        or      dword [rdi + I218_EXTCNF], 0x00400000
        mov     dword [rdi + 0x0f08], 3 shl 16
        call    i8254x_read_loaded_station'''),
        (NVM, '        test    dword [rdi + 0x28], 1 shl 27 ; FEXTNVM.SW_CONFIG',
         '        test    dword [rdi + 0x0f08], 3 shl 16'),
        (NVM, '        call    i218_map_flash\n        jc      .unlock',
         '        lea     rax, [fixture_i218_flash_regs]'),
        (NVM, '        call    vmm_unmap_page\n        test    eax, eax',
         '        xor     eax, eax\n        test    eax, eax'),
        (NVM, '        mov     word [r14 + I218_FLASH_CTL], I218_FLASH_READ_WORD',
         '        mov     word [r14 + I218_FLASH_CTL], I218_FLASH_READ_WORD\n'
         '        call    fixture_i218_flash_cycle'),
        (NVM, 'I218_WAKE_PAGE = 800 shl 5\n',
         'I218_WAKE_PAGE = 800 shl 5\n' + (HERE / 'intel-i218-flash-fixture.inc').read_text()),
        (I218, '        call    i218_apply_phy_table\n        jc      .release', '''        call    i218_apply_phy_table
        jc      .release
        cmp     byte [fixture_i218_board], 3
        je      .fixture_done
        stc
        jmp     .release
.fixture_done:'''),
    ]


def check(bin_dir, flash_only=False):
    modes = ('flash fallback',) if flash_only else ('D0 start', 'SMBus recovery', 'flash fallback')
    with tempfile.TemporaryDirectory(prefix='k64-intel-i218.', dir='/tmp') as directory:
        with ThreadPoolExecutor(max_workers=2) as workers:
            cases = [workers.submit(check_variant, Path(directory) / f'v{i}', bin_dir, mode)
                     for i, mode in enumerate(modes)]
            for case in cases:
                case.result()


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=HARDWARE['REPO'] / 'build/fasm2')
    parser.add_argument('--flash-only', action='store_true')
    args = parser.parse_args()
    check(args.bin_dir.resolve(), args.flash_only)
