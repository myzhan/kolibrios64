#!/usr/bin/env python3
"""Exercise 3Com PCI binding, windowed I/O and DMA or FIFO recovery."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import runpy
import subprocess
import tempfile


HERE = Path(__file__).resolve().parent
NET = runpy.run_path(str(HERE / 'check-rhine.py'))
HARDWARE = NET['hardware']
DRIVER = 'drivers/net/3c59x.inc'
VORTEX = 'drivers/net/3c59x-vortex.inc'


def check(work, bin_dir, disk, device, eeprom, mii, *, power=None, xcvr=False,
          collision=False, backed=False, vortex=False, eisa=False):
    model = (HERE / 'nic-model-peer.inc').read_text() + (HERE / '3c59x-model.inc').read_text()
    if vortex:
        model += (HERE / '3c59x-vortex-model.inc').read_text()
    if eisa:
        model += (HERE / '3c59x-eisa-model.inc').read_text()
    transceiver = 6 << 20 if device in (0x5b57, 0x5952, 0x5970) else mii << 24
    # 9055 has the extended preamble. 5b57 also lacks 100 half duplex.
    capabilities, advertisement = {0x9055: (0x7809, 0x05e1),
                                   0x5b57: (0x5809, 0x0561)}.get(device, (0x782d, 0))
    tick = 'vortex_model_tick' if vortex else 'xl_model_tick'
    eisa_id = f'EISA_TCM{device:04x}' if eisa else '0'
    definitions = f'''
XL_MODEL_MII = {mii}
XL_MODEL_ANAR = {advertisement}
XL_MODEL_EEPROM = {eeprom}
XL_MODEL_CARD_BUS = {int(power is not None)}
XL_MODEL_POWER = {power or 0}
XL_MODEL_XCVR = {int(xcvr)}
XL_MODEL_COLLISION = {int(collision)}
XL_MODEL_BACKED = {int(backed)}
XL_MODEL_VORTEX = {int(vortex)}
XL_MODEL_EISA = {int(eisa)}
XL_MODEL_EISA_ID = {eisa_id}
'''
    pci_edits = [
        ('drivers/net/ethernet.inc', '        cmp     ax,0x10b7', f'''        cmp     eax,0x00051b36
        jne     @f
        mov     eax,{(device << 16) | 0x10b7:#010x}
@@:
        cmp     ax,0x10b7'''),
        ('drivers/net/ethernet.inc', '''mov     r15d,0x401             ; enable bus mastering after descriptor setup
        jmp     .enable''', '''mov     r15d,0x401
        lea     ecx,[rbx+0x14]
        jmp     .io_bar'''),
    ]
    edits = [
        (DRIVER, '        in      size,dx', '''        local mdio_done
        if offset = XL_CMD
                mov ax,[xl_model_status]
        else if offset < XL_CMD
                if offset = 8 & size eq ax
                        cmp dword [xl_model_window],64
                        jne @f
                        call xl_model_mdio_read
                        jmp mdio_done
                @@:
                end if
                push rdx
                mov edx,[xl_model_window]
                mov size,[xl_model_windows+rdx+offset]
                pop rdx
                if offset = 8 & size eq ax
                mdio_done:
                end if
        else
                mov size,[xl_model_regs+offset]
        end if'''),
        (DRIVER, '        out     dx,size', '''        local window_written, eeprom_written
        if offset = XL_CMD
                call xl_model_command
        else if offset < XL_CMD
                if offset = 8 & size eq ax
                        cmp dword [xl_model_window],64
                        jne @f
                        call xl_model_mdio_write
                        jmp window_written
                @@:
                end if
                if offset = 10 & size eq ax
                        cmp dword [xl_model_window],0
                        jne @f
                        call xl_model_eeprom
                        jmp eeprom_written
                @@:
                end if
                push rdx
                mov edx,[xl_model_window]
                mov [xl_model_windows+rdx+offset],size
                pop rdx
                if offset = 8 & size eq ax
                window_written:
                end if
                if offset = 10 & size eq ax
                eeprom_written:
                end if
        else
                mov [xl_model_regs+offset],size
        end if'''),
        (DRIVER, '''        out     dx,ax
        add     dx,6
        xor     eax,eax
        out     dx,ax''', '''        mov     [xl_model_windows+32+rcx],ax
        mov     word [xl_model_windows+38+rcx],0'''),
        (DRIVER, '\nxl_init:', definitions + model + '\nxl_init:'),
        (DRIVER, '        mov     [xl_pci],ebx', f'''        mov     [xl_pci],ebx
        mov     dword [xl_model_windows+48],{transceiver}
        mov     word [xl_model_windows+48+8],0x4a
        mov     word [xl_model_windows+64+10],0x0800
        mov     word [xl_model_phy],{0x1c00 if advertisement else 0x1000}
        mov     word [xl_model_phy+2],{capabilities}
        mov     word [xl_model_phy+8],{0x0401 if advertisement else 0x01e1}
        mov     word [xl_model_phy+10],0x01e1'''),
        ('drivers/net/ethernet-data.inc', 'xl_dead:          db 0', '''xl_dead:          db 0
        align 8
xl_model_link_until: dq 0
xl_model_regs:       rb 64
xl_model_windows:    rb 128
xl_model_phy:        rw 32
xl_model_status:     dw 0
xl_model_window:     dd 0
xl_model_resets:     dd 0
xl_model_rx_slot:    dd 0
xl_model_stalls:     dd 0
xl_model_unstalls:   dd 0
xl_model_drain:      db 0
align 4
xl_model_echoes:     dd 0
xl_model_mdio_header: dd 0
xl_model_mdio_clocks: db 0
xl_model_mdio_writes: db 0
xl_model_mdio_pos:   db 0
xl_model_mdio_data:  db 0
xl_model_seeded:     db 0
xl_model_filter:     db 0
xl_model_hold:       db 0
xl_model_rx:         db 0
xl_model_tx:         db 0
xl_model_acks:       dd 0
xl_model_collisions: dd 0
xl_model_error:      db 0'''),
        ('drivers/net/3c59x-cardbus.inc', '        mov     dword [rdx+4],0x8000',
         '        mov     dword [rdx+4],0x8000\n        inc     dword [xl_model_acks]'),
        ('desktop/desktop.inc', '        call    net_pump',
         f'        call    net_pump\n        call    {tick}'),
    ]
    if eisa:
        edits.append(('drivers/bus/eisa.inc', '        in      al,dx',
                      '        call    eisa_model_read'))
    else:
        edits.extend(pci_edits)
    if vortex:
        edits.extend([
            (VORTEX, '        mov     ah,248\n        mov     edx,eax',
             '        mov     ah,248\n        mov     [vortex_model_latency],ah\n        mov     edx,eax'),
            (VORTEX, '        rep     outsd', '        call    vortex_model_output'),
            (VORTEX, '        rep     insd', '        call    vortex_model_input'),
            ('drivers/net/ethernet-data.inc', 'xl_model_error:      db 0', '''xl_model_error:      db 0
vortex_model_tx_data: rb NET_FRAME_CAP
vortex_model_rx_data: rb NET_FRAME_CAP
vortex_model_threshold: dw 0
vortex_model_tx_queued: db 0
vortex_model_rx_copied: db 0
vortex_model_rx_state: db 0
vortex_model_latency: db 0
vortex_model_backpressure: db 0'''),
        ])
    fixture = HARDWARE['fixture_kernel'](work, bin_dir, edits)
    pci_device = 'pci-testdev'
    if power is not None:
        pci_device += ',membar=4096'
        if backed:
            pci_device += ',membar-backed=on'
    family = 'Vortex EISA' if eisa else 'Vortex' if vortex else 'EtherLink XL'
    NET['run_probe'](work, fixture, disk, f'{family} {device:04x}',
                     memory=256, device=pci_device, fifo=vortex, bus='EISA' if eisa else 'PCI')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    bin_dir = parser.parse_args().bin_dir.resolve()
    properties = subprocess.check_output(['qemu-system-x86_64', '-device', 'pci-testdev,help'],
                                         text=True)
    backed = 'membar-backed=' in properties
    variants = (
        (0x9000, 0x80, 0, {}),
        (0x9055, 0x80, 1, {}),
        (0x5055, 0x230, 0, {}),
        (0x5b57, 0x230, 1, {}),
        (0x6056, 0xb0, 1, {'power': 0x4000, 'xcvr': True, 'backed': backed}),
        (0x6560, 0x230, 1, {'power': 0x4010, 'backed': backed}),
        (0x5257, 0x230, 1, {'power': 0x4000, 'collision': True, 'backed': backed}),
        (0x5900, 0x80, 0, {'vortex': True}),
        (0x5952, 0x80, 1, {'vortex': True}),
        (0x5920, 0x80, 0, {'vortex': True, 'eisa': True}),
        (0x5970, 0x80, 1, {'vortex': True, 'eisa': True}),
    )
    with tempfile.TemporaryDirectory(prefix='k64-xl.', dir='/tmp') as directory:
        work = Path(directory)
        disk = NET['probe_disk'](work, 'NET_CARD_3C59X')
        vortex_space = work / 'vortex'
        vortex_space.mkdir()
        vortex_disk = NET['probe_disk'](vortex_space, 'NET_CARD_3C59X_VORTEX')
        with ThreadPoolExecutor(max_workers=3) as pool:
            runs = [pool.submit(check, work / f'{device:04x}', bin_dir,
                                vortex_disk if options.get('vortex') else disk,
                                device, base, mii, **options)
                    for device, base, mii, options in variants]
            for run in runs:
                run.result()
