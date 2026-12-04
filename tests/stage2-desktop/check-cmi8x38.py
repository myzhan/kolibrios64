#!/usr/bin/env python3
"""Exercise native PCM through a CMI8x38 register fixture on QEMU PCI."""

import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile
import time

HERE = Path(__file__).resolve().parent
hardware = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
usb = runpy.run_path(str(HERE / 'check-usb-storage.py'))
ROOT = hardware['REPO']


def check(bin_dir):
    with tempfile.TemporaryDirectory(prefix='k64-cmi-', dir='/tmp') as directory:
        work = Path(directory)
        driver = 'drivers/audio/cmi8x38.inc'
        model = (HERE / 'cmi-register-model.inc').read_text()
        fixture = hardware['fixture_kernel'](work / 'fixture', bin_dir, [
            (driver, 'CMI8738_A = 0x011113f6', 'CMI8738_A = 0x00051b36'),
            (driver, 'CMI_BAR = 0x10', 'CMI_BAR = 0x14'),
            (driver, '        in      accumulator, dx',
             '''        if accumulator eq eax
                mov     eax, dword [cmi_model_regs + offset]
        else if accumulator eq ax
                mov     ax, word [cmi_model_regs + offset]
        else
                mov     al, byte [cmi_model_regs + offset]
        end if'''),
            (driver, '        out     dx, accumulator', '''        if accumulator eq eax
                mov     dword [cmi_model_regs + offset], eax
        else
                mov     byte [cmi_model_regs + offset], al
        end if
        if offset = CMI_CONTROL
                call    cmi_model_started
        else if offset = CMI_MIXER_DATA
                call    cmi_model_mix
        end if'''),
            (driver, '\ncmi_init:', '\n' + model + '\ncmi_init:'),
            ('drivers/audio/state.inc', 'cmi_input rb 4096', '''cmi_input rb 4096
cmi_model_regs rb 256
cmi_model_mixer rb 256
cmi_model_mono_frames dd 0
cmi_model_stereo_frames dd 0
cmi_model_cursor dd 0
cmi_model_fault db 0
cmi_model_failed db 0
cmi_model_wrapped db 0'''),
            ('desktop/desktop.inc', '        call    pcm_pending',
             '        call    cmi_model_tick\n        call    pcm_pending'),
        ])
        probe = work / 'cmi-probe.bin'
        fork = Path(os.environ.get('FASM2_DIR', str(ROOT.parent / 'fasm2'))).resolve()
        assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
        subprocess.run([assembler, "-iInclude 'fasm2.inc'", str(HERE / 'cmi-probe.asm'), str(probe)],
                       env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
        builder = usb['builder']
        manifest = builder['load_manifest'](ROOT / 'user/desktop-manifest.json')
        menu = work / 'test.ini'
        menu.write_text('[Config]\ntitle=CMI test\ndefault_icon=35\n[Test]\n'
                        'Probe=/PROGRAMS/CMIPROBE.BIN,35\n')
        manifest.update({'/PROGRAMS/CMIPROBE.BIN': probe, '/SETTINGS/GAMES.INI': menu})
        disk = work / 'desktop.img'
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])
        case = work / 'qemu'
        serial = case / 'serial.log'
        with hardware['machine'](case, fixture, disk, serial=f'file:{serial}',
                                 devices=('pci-testdev',)):
            def wait(marker):
                deadline = time.monotonic() + 30
                while time.monotonic() < deadline:
                    if serial.exists() and marker in serial.read_text(errors='replace'):
                        return
                    time.sleep(.1)
                raise ValueError(f'{marker} missing:\n{serial.read_text()}')

            wait('K64-FOUNDATION-OK')
            ui = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop'](case)
            ui.click(32, 754)
            ui.click(100, 596)
            ui.key('home')
            ui.key('ret')
            wait('K64-CMI-MODEL-OK')
    print('PASS: PCI probe, 48 kHz mixer and DMA programming, mono expansion, ring wrap, cursor fault and stereo restart')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', required=True, type=Path)
    options = parser.parse_args()
    check(options.bin_dir.resolve())
