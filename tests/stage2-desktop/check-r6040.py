#!/usr/bin/env python3
"""Verify native RDC R6040 using PCI enumeration and a register/DMA fixture."""

import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
net = runpy.run_path(str(HERE / 'check-rhine.py'))
hardware = net['hardware']


def check(bin_dir):
    with tempfile.TemporaryDirectory(prefix='k64-r6040.', dir='/tmp') as directory:
        work = Path(directory)
        disk = net['probe_disk'](work, 'NET_CARD_R6040')
        driver = 'drivers/net/r6040.inc'
        model = (HERE / 'nic-model-peer.inc').read_text() + (HERE / 'r6040-model.inc').read_text()
        images = hardware['fixture_kernel'](work / 'fixture', bin_dir, [
            # PCI testdev has no RDC interrupt source. Inject MSI at
            # the vector boundary and test routing in check-pci-intx.py.
            ('drivers/net/pci-irq.inc', '        call    pci_msi_enable',
             '        mov     [pci_msi_function],ebx\n        mov     eax,1'),
            ('drivers/net/ethernet.inc', 'cmp     eax,R6040_PCI_ID', 'cmp     eax,0x00051b36'),
            ('drivers/net/ethernet.inc',
             """mov     r15d,0x401             ; leave DMA disabled until the rings are ready
        jmp     .enable""",
             """mov     r15d,0x401
        lea     ecx,[rbx+0x14]
        jmp     .io_bar"""),
            (driver, '        in      ax,dx', '''        mov ax,word [r6040_model_regs+offset]
        if offset = R6040_ISR
                mov word [r6040_model_regs+offset],0
        end if'''),
            (driver, '        out     dx,ax', '''        mov word [r6040_model_regs+offset],ax
        if offset = R6040_MDIO
                call r6040_model_mdio
        else if offset = R6040_RESET
                call r6040_model_reset
        else if offset = R6040_TX_POLL
                mov byte [r6040_model_demand],1
        end if'''),
            (driver, '\nr6040_init:', '\n' + model + '\nr6040_init:'),
            (driver, '        mov     [r6040_pci],ebx', '''        mov     [r6040_pci],ebx
        mov     dword [r6040_model_regs+R6040_MAC],0x12340002
        mov     word [r6040_model_regs+R6040_MAC+4],0x7856
        mov     word [r6040_model_regs+R6040_MDC],0x40
        mov     word [r6040_model_phy],0x1000
        mov     word [r6040_model_phy+2],0x24
        mov     word [r6040_model_phy+4],0x0141
        mov     word [r6040_model_phy+8],0x0401
        mov     word [r6040_model_phy+10],0x01e1
        call    r6040_model_probe
        jc      .fail'''),
            ('drivers/net/ethernet-data.inc', 'r6040_tx_fault:   db 0', '''r6040_tx_fault:   db 0
r6040_model_regs:       rb 256
r6040_model_bank:       rw 3*32
r6040_model_phy:        rw 32
                        rw 28*32
r6040_model_phase:      db 0
r6040_model_hang:       db 0
r6040_model_echoes:     dd 0
r6040_model_rx_slot:    dd 0
r6040_model_tx_slot:    dd 0
r6040_model_resets:     dd 0
r6040_model_link_until: dq 0
r6040_model_seeded:     db 0
r6040_model_demand:     db 0
r6040_model_error:      db 0'''),
            ('desktop/desktop.inc', '        call    net_pump',
             '        call    net_pump\n        call    r6040_model_tick'),
        ])
        net['run_probe'](work, images, disk, 'RDC R6040')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    check(parser.parse_args().bin_dir.resolve())
