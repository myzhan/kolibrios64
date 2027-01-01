#!/usr/bin/env python3
"""Run native VIA Rhine through a register/DMA fixture on QEMU PCI."""

import argparse
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import runpy
import subprocess
import tempfile
import time

HERE = Path(__file__).resolve().parent
hardware = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ui_helpers = runpy.run_path(str(HERE / 'demo-session.py'))
ROOT = hardware['REPO']
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))


def fixture(work, bin_dir, chip, revision, phy):
    driver = 'drivers/net/rhine.inc'
    model = '\n'.join((HERE / name).read_text() for name in (
        'nic-model-peer.inc', 'nic-linked-burst.inc', 'rhine-model.inc'))
    reads = '''        if accumulator eq eax
                mov eax,dword [rhine_model_regs+offset]
        else if accumulator eq ax
                mov ax,word [rhine_model_regs+offset]
        else
                mov al,byte [rhine_model_regs+offset]
        end if'''
    writes = '''        if offset = RHINE_ISR
                not ax
                and word [rhine_model_regs+offset],ax
                not ax
        else if offset = RHINE_ISR2
                not al
                and byte [rhine_model_regs+offset],al
                not al
        else if accumulator eq eax
                mov dword [rhine_model_regs+offset],eax
        else if accumulator eq ax
                mov word [rhine_model_regs+offset],ax
        else
                mov byte [rhine_model_regs+offset],al
        end if
        if offset = RHINE_EEPROM
                mov byte [rhine_model_regs+offset],0
        else if offset = RHINE_CMD_HI
                call rhine_model_cmdhi
        else if offset = RHINE_MII_CMD
                call rhine_model_mdio
        else if offset = RHINE_MISC
                mov byte [rhine_model_regs+RHINE_CMD_HI],0
        else if offset = RHINE_CMD
                if accumulator eq al
                        test al,RHINE_RX_DEMAND
                        jz @f
                        mov byte [rhine_model_rx_kicked],1
                @@:
                end if
        end if'''
    seed = '''
        mov     dword [rhine_model_regs+RHINE_STATION],0x12340002
        mov     word [rhine_model_regs+RHINE_STATION+4],0x7856
        mov     byte [rhine_model_regs+RHINE_PHY],3
        mov     word [rhine_model_phy],0x1000
        mov     word [rhine_model_phy+2],0x24
        mov     word [rhine_model_phy+8],0x01e1
        mov     word [rhine_model_phy+10],0x01e1'''
    return hardware['fixture_kernel'](work / 'fixture', bin_dir, [
        # VT3043 exercises polled fallback. Supply MSI at the vector
        # boundary on the remaining devices and verify routing separately.
        ('drivers/net/pci-irq.inc','        call    pci_msi_enable',
         '        xor     eax,eax' if chip == 0x3043 else
         '        mov     [pci_msi_function],ebx\n        mov     eax,1'),
        ('drivers/net/pci-irq.inc','        call    pci_intx_prepare','        xor     eax,eax'),
        ('drivers/net/ethernet.inc', 'cmp     eax,0x30431106', f'''cmp     eax,0x00051b36
        jne     @f
        mov     eax,0x{chip:04x}1106
@@:
        cmp     eax,0x30431106'''),
        (driver, '''lea     ecx,[rbx+0x50]         ; VT6102 PCI MODE3 MII-enable bit
        call    pci_cfg_read''', 'mov     eax,[rhine_model_mode3]'),
        (driver, '''or      edx,1 shl 26
        call    pci_cfg_write''', '''or      edx,1 shl 26
        mov     [rhine_model_mode3],edx'''),
        ('drivers/net/ethernet.inc',
         """mov     r15d,0x401             ; DMA enabled after a verified MAC reset
        jmp     .enable""",
         """mov     r15d,0x401
        lea     ecx,[rbx+0x14]
        jmp     .io_bar"""),
        (driver, '        in      accumulator,dx', reads),
        (driver, '        out     dx,accumulator', writes),
        (driver, '        mov     [rhine_revision],al', f'        mov byte [rhine_revision],{revision}'),
        (driver, '\nrhine_init:', f'\nRHINE_MODEL_PHY = {phy}\nRHINE_MODEL_DEVICE = {chip}\n' + model + '\nrhine_init:'),
        (driver, '        mov     [rhine_pci],ebx', '        mov     [rhine_pci],ebx' + seed),
        ('drivers/net/ethernet-data.inc', 'rhine_command:    db 0', '''rhine_command:    db 0
rhine_model_regs:       rb 256
rhine_model_phy:        rw 32
rhine_model_mode3:      dd 0xa1012345
rhine_model_echoes:     dd 0
rhine_model_slot:       dd 0
rhine_model_tx_slot:    dd 0
rhine_model_resets:     dd 0
rhine_model_link_until: dq 0
rhine_model_rx_kicked:  db 0
rhine_model_seeded:     db 0
rhine_model_demand:     db 0
rhine_model_error:      db 0
rhine_model_injected:   db 0'''),
        ('desktop/desktop.inc', '        call    net_pump',
         '        call    net_pump\n        call    rhine_model_tick'),
    ])


def run_probe(work, images, disk, description, *, memory=None, device='pci-testdev',
              fifo=False, bus='PCI'):
    art = work / 'qemu'
    serial = art / 'serial.log'

    def wait(marker):
        deadline = time.monotonic() + 35
        while time.monotonic() < deadline:
            if serial.exists():
                log = serial.read_text(errors='replace')
                if marker in log:
                    return
                if 'K64-CPU-PANIC' in log:
                    break
            time.sleep(.1)
        raise ValueError(f'{marker} missing for {description}:\n{serial.read_text()}')

    with hardware['machine'](art, images, disk, serial=f'file:{serial}',
                             devices=(device,), memory=memory):
        wait('K64-FOUNDATION-OK')
        desktop = ui_helpers['Desktop'](art)
        desktop.click(854, 160)
        desktop.click(854, 160)
        special = {' ': 'spc', '/': 'slash', '.': 'dot'}
        for key in 'run /programs/nicprobe.bin':
            desktop.key(special.get(key, key))
        desktop.key('ret')
        status_labels = [f'Exit status: {code}' for code in range(10)]
        glyphs = [hardware['glyph_line'](label, b'\xe9\xed\xf2', b'\x10\x17\x1f')
                  for label in status_labels]

        def exited(frame):
            for row in range(17):
                line = hardware['crop'](frame, 204, 234 + 16 * row, len(status_labels[0]) * 8, 16)
                if line in glyphs:
                    code = glyphs.index(line)
                    if code:
                        raise RuntimeError(f'{description} failed probe stage {code}')
                    return True
            return False

        hardware['wait_frame'](art, 'nic-probe-exit', exited)
    data_path = 'FIFO backpressure and partial RX' if fifo else 'malformed RX and ring wrap'
    print(f'PASS {description}: {bus}, {data_path}, TX timeout and link recovery')


def check_variant(work, bin_dir, disk, chip, revision, phy):
    images = fixture(work, bin_dir, chip, revision, phy)
    run_probe(work, images, disk, f'Rhine 1106:{chip:04x} revision {revision:#04x}')


def probe_disk(work, model_nic):
    fork = Path(os.environ.get('FASM2_DIR', str(ROOT.parent / 'fasm2'))).resolve()
    assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    probe = work / 'nicprobe.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", f'-iMODEL_NIC = {model_nic}',
                    str(HERE / 'nic-model-probe.asm'), str(probe)],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    manifest = builder['load_manifest'](ROOT / 'user/desktop-manifest.json')
    # The modeled peers only implement the probe's ARP and ICMP traffic.
    # Keep startup DHCP packets out of their descriptor sequences.
    manifest['/SETTINGS/NETWORK.INI'] = HERE / 'network-static.ini'
    manifest['/PROGRAMS/NICPROBE.BIN'] = probe
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    return disk


def check(bin_dir):
    with tempfile.TemporaryDirectory(prefix='k64-rhine.', dir='/tmp') as directory:
        work = Path(directory)
        disk = probe_disk(work, 'NET_CARD_RHINE')
        with ThreadPoolExecutor(max_workers=2) as workers:
            variants = ((0x3043, 0x05, 3), (0x6100, 0x20, 3), (0x3065, 0x74, 3),
                        (0x3106, 0x83, 1), (0x3053, 0x90, 1))
            tasks = [workers.submit(check_variant, work / f'via{chip:04x}', bin_dir,
                                    disk, chip, revision, phy)
                     for chip, revision, phy in variants]
            for task in tasks:
                task.result()


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    check(parser.parse_args().bin_dir.resolve())
