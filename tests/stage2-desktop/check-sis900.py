#!/usr/bin/env python3
"""Verify native SiS Ethernet and its three MAC address sources."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
net = runpy.run_path(str(HERE / 'check-rhine.py'))
hardware = net['hardware']


def check(bin_dir, revision, pci_id):
    with tempfile.TemporaryDirectory(prefix='k64-sis.', dir='/tmp') as directory:
        work = Path(directory)
        disk = net['probe_disk'](work, 'NET_CARD_SIS900')
        driver = 'drivers/net/sis900.inc'
        model = '\n'.join((HERE / name).read_text() for name in (
            'nic-model-peer.inc', 'nic-linked-burst.inc', 'sis900-model.inc'))
        images = hardware['fixture_kernel'](work / 'fixture', bin_dir, [
            # Exercise fallback on 7016 and inject at the MSI boundary
            # on both SiS900 revisions. PCI routing is checked separately.
            ('drivers/net/pci-irq.inc','        call    pci_msi_enable',
             '        xor     eax,eax' if revision == '0x03' else
             '        mov     [pci_msi_function],ebx\n        mov     eax,1'),
            ('drivers/net/pci-irq.inc','        call    pci_intx_prepare','        xor     eax,eax'),
            ('drivers/net/ethernet.inc', f'cmp     eax,{pci_id}', 'cmp     eax,0x00051b36'),
            ('drivers/net/ethernet.inc', '''mov     r14d,NET_CARD_SIS900
        mov     r15d,0x401
        jmp     .enable''', '''mov     r14d,NET_CARD_SIS900
        mov     r15d,0x401
        lea     ecx,[rbx+0x14]
        jmp     .io_bar'''),
            (driver, '        in      eax,dx', '''        if offset = SIS_ISR
                xor eax,eax
                xchg eax,[sis_model_regs+offset]
                cmp eax,0x02000000
                jne @f
                mov dword [sis_model_regs+offset],0x01000000
        @@:
        else if offset = SIS_FILTER_DATA
                call sis_model_filter_read
        else if offset = SIS_SERIAL
                call sis_model_serial_read
        else
                mov eax,[sis_model_regs+offset]
        end if'''),
            (driver, '        out     dx,eax', '''        if offset = SIS_COMMAND
                call sis_model_command
        else if offset = SIS_FILTER_DATA
                call sis_model_filter_write
        else if offset = SIS_SERIAL
                call sis_model_serial_write
        else
                mov [sis_model_regs+offset],eax
        end if'''),
            (driver, '\nsis900_init:', '\n' + model + '\nsis900_init:'),
            (driver, '        mov     [sis900_revision],al', f'''        mov     byte [sis900_revision],{revision}
        mov     word [sis_model_phy],0x1400
        mov     word [sis_model_phy+2],0x7824
        mov     word [sis_model_phy+8],0x01e1
        mov     word [sis_model_phy+10],0x01e1'''),
            ('drivers/net/ethernet-data.inc', 'sis900_dead:       db 0', '''sis900_dead:       db 0
sis_model_regs:       rb 256
sis_model_phy:        rw 32
sis_model_filter:     rw 3
sis_model_echoes:     dd 0
sis_model_rx_slot:    dd 0
sis_model_tx_slot:    dd 0
sis_model_resets:     dd 0
sis_model_mdc_bits:   dd 0
sis_model_header:     dd 0
sis_model_word:       dd 0
sis_model_ee_bits:    dd 0
sis_model_ee_header:  dd 0
sis_model_link_until: dq 0
sis_model_seeded:     db 0
sis_model_error:      db 0
sis_model_dma:        db 0
sis_model_grant:      db 0'''),
            ('desktop/desktop.inc', '        call    net_pump',
             '        call    net_pump\n        call    sis_model_tick'),
        ])
        net['run_probe'](work, images, disk, f'SiS revision {revision}')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    bin_dir = parser.parse_args().bin_dir.resolve()
    with ThreadPoolExecutor(max_workers=3) as workers:
        runs = [workers.submit(check, bin_dir, revision, pci_id) for revision, pci_id in (
            ('0x03', 'SIS7016_PCI_ID'), ('0x84', 'SIS900_PCI_ID'), ('0x91', 'SIS900_PCI_ID')
        )]
        for run in runs:
            run.result()
