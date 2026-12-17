#!/usr/bin/env python3
"""Verify the native Myson MACs against a register, MDIO and DMA fixture."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
net = runpy.run_path(str(HERE / 'check-rhine.py'))
hardware = net['hardware']


def check(bin_dir, model_id):
    with tempfile.TemporaryDirectory(prefix='k64-mtd.', dir='/tmp') as directory:
        work = Path(directory)
        disk = net['probe_disk'](work, 'NET_CARD_MTD80X')
        driver = 'drivers/net/mtd80x.inc'
        model = '\n'.join((HERE / name).read_text() for name in (
            'nic-model-peer.inc', 'nic-linked-burst.inc', 'mtd80x-model.inc'))
        images = hardware['fixture_kernel'](work / 'fixture', bin_dir, [
            # Keep MTD800 in polling mode. Model MSI delivery on 803/891.
            ('drivers/net/pci-irq.inc','        call    pci_msi_enable',
             '        xor     eax,eax' if model_id == '0x0800' else
             '        mov     [pci_msi_function],ebx\n        mov     eax,1'),
            ('drivers/net/pci-irq.inc','        call    pci_intx_prepare','        xor     eax,eax'),
            ('drivers/net/ethernet.inc', 'cmp     eax,MTD800_PCI_ID', 'cmp     eax,0x00051b36'),
            ('drivers/net/ethernet.inc', '''mov     r14d,NET_CARD_MTD80X
        mov     r15d,0x401
        jmp     .enable''', '''mov     r14d,NET_CARD_MTD80X
        mov     r15d,0x401
        lea     ecx,[rbx+0x14]
        jmp     .io_bar'''),
            (driver, '        in      eax,dx', '''        mov eax,[mtd_model_regs+offset]
        if offset = MTD_MANAGEMENT
                call mtd_model_mdio_read
        end if'''),
            (driver, '        out     dx,eax', '''        if offset = MTD_ISR
                not eax
                and [mtd_model_regs+offset],eax
                not eax
        else if offset = MTD_CONFIG
                mov [mtd_model_regs+offset],eax
                test eax,MTD_ENGINES
                jnz @f
                or dword [mtd_model_regs+offset],MTD_STOPPED
        @@:
        else if offset = MTD_BUS
                test al,1
                jz @f
                call mtd_model_reset
        @@:
                mov [mtd_model_regs+offset],eax
        else if offset = MTD_MANAGEMENT
                call mtd_model_mdio_write
        else
                mov [mtd_model_regs+offset],eax
        end if'''),
            (driver, '\nmtd_init:', '\n' + model + '\nmtd_init:'),
            (driver, '''        mov     ecx,ebx
        call    pci_cfg_read
        shr     eax,16
        mov     [mtd_model],ax''', f'''        mov     word [mtd_model],{model_id}
        mov     dword [mtd_model_regs+MTD_MAC],0x12340002
        mov     dword [mtd_model_regs+MTD_MAC+4],0x7856
        mov     dword [mtd_model_regs+MTD_BMCRSR],0x00241000
        mov     word [mtd_model_phy],0x1000
        mov     word [mtd_model_phy+2],0x0124
        mov     word [mtd_model_phy+8],0x01e1
        mov     word [mtd_model_phy+10],0x01e1
        mov     word [mtd_model_phy+18],0x0200
        mov     word [mtd_model_phy+20],0x0800'''),
            ('drivers/net/ethernet-data.inc', 'mtd_dead:         db 0', '''mtd_dead:         db 0
mtd_model_regs:       rb 256
mtd_model_phy:        rw 32
mtd_model_echoes:     dd 0
mtd_model_rx_slot:    dd 0
mtd_model_tx_slot:    dd 0
mtd_model_resets:     dd 0
mtd_model_mdc_bits:   dd 0
mtd_model_header:     dd 0
mtd_model_link_until: dq 0
mtd_model_seeded:     db 0
mtd_model_error:      db 0
mtd_model_phase:      db 0'''),
            ('desktop/desktop.inc', '        call    net_pump',
             '        call    net_pump\n        call    mtd_model_tick'),
        ])
        net['run_probe'](work, images, disk, f'Myson {model_id}')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    bin_dir = parser.parse_args().bin_dir.resolve()
    with ThreadPoolExecutor(max_workers=3) as workers:
        for result in workers.map(lambda model: check(bin_dir, model),
                                  ('0x0800', '0x0803', '0x0891')):
            pass
