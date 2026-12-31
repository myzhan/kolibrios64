#!/usr/bin/env python3
"""Validate ASIX and ADMtek direct filters using QEMU Tulip descriptor DMA."""

import argparse
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

from fixture_manifest import snapshot_manifest


HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
REPO = HW['REPO']
DRIVER = 'drivers/net/dec21x4x.inc'
MEDIA = 'drivers/net/tulip-media.inc'
DIRECT = 'drivers/net/tulip-direct.inc'


def make_desktop(work):
    fork = Path(os.environ.get('FASM2_DIR', str(REPO.parent / 'fasm2'))).resolve()
    assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    netstat = work / 'netstat.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", REPO / 'user/netstat/netstat.asm', netstat],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = runpy.run_path(str(REPO / 'tools/build-fat32-image.py'))
    manifest_path = snapshot_manifest(REPO / 'build/fs-v1/disk-desktop.img', work / 'files', REPO)
    manifest = builder['load_manifest'](manifest_path)
    key = next(path for path in manifest if path.upper() == '/PROGRAMS/NETSTAT.BIN')
    manifest[key] = netstat
    manifest['/SETTINGS/NETWORK.INI'] = HERE / 'network-static.ini'
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    return disk


def check(work, bin_dir, base_disk, *, asix):
    network = runpy.run_path(str(HERE / 'check-network.py'))
    pci = 0x1400125b if asix else 0x09851317
    name = 'ASIX AX88140' if asix else 'ADMtek AN985'
    network['NIC_NAMES']['tulip'] = name
    model = f'TULIP_FIXTURE_ASIX = {int(asix)}\n' + (HERE / 'tulip-direct-model.inc').read_text()
    edits = [
        ('drivers/net/ethernet.inc', '        cmp     eax, 0x00191011',
         f'''        cmp     eax,0x00191011
        jne     @f
        mov     eax,{pci:#010x}
@@:
        cmp     eax, 0x00191011'''),
        ('drivers/net/ethernet-data.inc', 'tulip_srom_header: rb 26',
         '''tulip_srom_header: rb 26
fixture_filter_step: db 0
fixture_gpio_step: db 0
fixture_mdio_step: db 0
fixture_mdio_command: dd 0
fixture_bmcr: dw 0x0c00
fixture_advert: dw 0
fixture_an985_phy: dw 0x0c00,0x782d,0,0,0,0x0101,0
tulip_fixture_command: dd 0
tulip_fixture_clock: db 0'''),
        (DRIVER, '        mov     eax, value\n        out     dx, eax',
         '''        mov     eax, value
        if csr = 13 | csr = 14 | csr = 27 | csr = 28
                call    tulip_fixture_filter_write
        else
                if csr = 6
                        ; The fixture already checks the real direct filter.
                        ; Let the underlying DEC DMA model receive that traffic.
                        or      eax,0x40
                end if
                out     dx,eax
        end if'''),
        (DRIVER, '.start_rx:\n', '''.start_rx:
        call    tulip_fixture_direct_ready
        jc      .fail
'''),
        (DIRECT, 'tulip_filter_direct:', model + '\ntulip_filter_direct:'),
    ]
    if asix:
        board = (HERE / 'dec21140-model.inc').read_text() + (HERE / 'tulip-srom-model.inc').read_text()
        edits.extend([
            (DRIVER, 'tulip_srom_read:\n',
             'TULIP_FIXTURE_MII = 1\nTULIP_FIXTURE_CSR15 = 0\nTULIP_FIXTURE_FIXED = 0\n'
             + board + '''\ntulip_srom_read:
        mov     dword [tulip_fixture_command],0
        mov     byte [tulip_fixture_clock],0
'''),
            (DRIVER, 'tulip_srom_clock:\n        out',
             'tulip_srom_clock:\n        jmp     tulip_fixture_clock_bit\n        out'),
            (MEDIA, 'tulip_gpio_write:\n        nic_port',
             'tulip_gpio_write:\n        jmp     dc21140_fixture_gpio\n        nic_port'),
            (MEDIA, 'tulip_mdio_preamble:\n', '''tulip_mdio_preamble:
        mov     byte [fixture_mdio_step],0
        mov     dword [fixture_mdio_command],0
'''),
            (MEDIA, 'tulip_mdio_clock:\n        out',
             'tulip_mdio_clock:\n        jmp     dc21140_fixture_clock\n        out'),
        ])
    else:
        edits.extend([
            (DIRECT, '        nic_port 0xa4\n        in      eax,dx',
             '        nic_port 0xa4\n        mov     eax,0x12005452'),
            (DIRECT, '        nic_port 0xa8\n        in      eax,dx',
             '        nic_port 0xa8\n        mov     eax,0x5634'),
            (DIRECT, '        mov     eax,[net_mac]\n        out     dx,eax',
             '        mov     eax,[net_mac]\n        call    tulip_fixture_filter_write'),
            (DIRECT, '        movzx   eax,word [net_mac+4]\n        out     dx,eax',
             '        movzx   eax,word [net_mac+4]\n        call    tulip_fixture_filter_write'),
            (DIRECT, '        nic_port 0x88\n        in      eax,dx',
             '        nic_port 0x88\n        mov     eax,0x10'),
            (DIRECT, '        out     dx,eax\n        ret\n\ntulip_an985_mac:',
             '        call    tulip_fixture_filter_write\n        ret\n\ntulip_an985_mac:'),
            (DIRECT, '        in      eax,dx\n        movzx   eax,ax',
             '        call    tulip_fixture_an985_phy_read\n        movzx   eax,ax'),
            (DIRECT, '        movzx   eax,cx\n        out     dx,eax',
             '        call    tulip_fixture_an985_phy_write'),
        ])
    fixture = HW['fixture_kernel'](work, bin_dir, edits)
    guest = work / 'guest'
    guest.mkdir()
    disk = guest / 'disk.img'
    disk.write_bytes(base_disk.read_bytes())
    network['check'](guest, fixture, nic='tulip', existing_disk=disk)
    print(f'PASS: {name}, station/hash registers, PHY negotiation and descriptor DMA')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-tulip-direct-', dir='/tmp') as directory:
        root = Path(directory)
        disk = make_desktop(root)
        with ThreadPoolExecutor(max_workers=2) as workers:
            cases = [workers.submit(check, root / name, args.bin_dir.resolve(), disk, asix=asix)
                     for name, asix in (('asix', True), ('comet', False))]
            for case in cases:
                case.result()
