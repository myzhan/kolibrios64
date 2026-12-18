#!/usr/bin/env python3
"""Exercise the native EMU10K1X PCM path with a register fixture on QEMU PCI."""

import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
hardware = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
usb = runpy.run_path(str(HERE / 'check-usb-storage.py'))
ROOT = hardware['REPO']


def check(bin_dir):
    with tempfile.TemporaryDirectory(prefix='k64-emu10k-', dir='/tmp') as directory:
        work = Path(directory)
        driver = 'drivers/audio/emu10k1x.inc'
        model = (HERE / 'emu10k1x-register-model.inc').read_text()
        fixture = hardware['fixture_kernel'](work / 'fixture', bin_dir, [
            (driver, 'EMU10K1X_ID = 0x00061102', 'EMU10K1X_ID = 0x00051b36'),
            (driver, 'lea     ecx,[rbx+0x10]', 'lea     ecx,[rbx+0x14]'),
            (driver, '        in      accumulator,dx',
             '        mov     accumulator,dword [emu_model_ports+offset]'),
            (driver, '        out     dx,accumulator',
             '''        if offset = EMU_AC97_ADDR
                mov     byte [emu_model_ports+offset],accumulator
        else
                mov     dword [emu_model_ports+offset],accumulator
        end if'''),
            (driver, '        emu_in  EMU_DATA,eax',
             '        call    emu_model_read\n        emu_in  EMU_DATA,eax'),
            (driver, '        emu_out EMU_DATA,eax\n        ret',
             '        emu_out EMU_DATA,eax\n        jmp     emu_model_write'),
            (driver, '        emu_in  EMU_AC97_DATA,ax', '        call    emu_model_codec_read'),
            (driver, '        emu_out EMU_AC97_DATA,ax', '        call    emu_model_codec_write'),
            (driver, '        call    emu_start_codec', '        call    emu_model_probe'),
            (driver, '\nemu_init:', '\n' + model + '\nemu_init:'),
            ('drivers/audio/state.inc', 'emu_base dd 0',
             '''emu_base dd 0
align 8
emu_model_tick_seen dq 0
emu_model_regs rd 0x46
emu_model_ports rb 32
emu_model_mono_frames dd 0
emu_model_stereo_frames dd 0
emu_model_cursor dd 0
emu_model_fault db 0
emu_model_failed db 0
emu_model_wrapped db 0
emu_model_codec rw 64'''),
            ('desktop/desktop.inc', '        call    pcm_pending',
             '        call    emu_model_tick\n        call    pcm_pending'),
        ])
        probe = work / 'pcm-probe.bin'
        fork = Path(os.environ.get('FASM2_DIR', str(ROOT.parent / 'fasm2'))).resolve()
        assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
        subprocess.run([assembler, "-iInclude 'fasm2.inc'", "-iAC97_MIXER_CHECK = 1",
                        str(HERE / 'cmi-probe.asm'), str(probe)],
                       env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
        builder = usb['builder']
        manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
        menu = work / 'test.ini'
        menu.write_text('[Config]\ntitle=EMU10K1X test\ndefault_icon=35\n[Test]\n'
                        'Probe=/PROGRAMS/PCMPROBE.BIN,35\n')
        manifest.update({'/PROGRAMS/PCMPROBE.BIN': probe, '/SETTINGS/GAMES.INI': menu})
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
            wait('K64-EMU10K1X-MODEL-OK')
    print('PASS: EMU10K1X PCI probe, three IEC-958 status words, independent channel gates, AC97 fixed, VRA, AD1819A and invalid ID, hardware stereo attenuation, 28-bit DMA list, mono and stereo playback after cursor fault')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', required=True, type=Path)
    options = parser.parse_args()
    check(options.bin_dir.resolve())
