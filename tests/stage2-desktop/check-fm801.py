#!/usr/bin/env python3
"""Exercise the native FM801 PCM path with a register fixture on QEMU PCI."""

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
    with tempfile.TemporaryDirectory(prefix='k64-fm801-', dir='/tmp') as directory:
        work = Path(directory)
        driver = 'drivers/audio/fm801.inc'
        model = (HERE / 'fm801-register-model.inc').read_text()
        fixture = hardware['fixture_kernel'](work / 'fixture', bin_dir, [
            (driver, 'FM801_ID = 0x08011319', 'FM801_ID = 0x00051b36'),
            (driver, 'lea     ecx, [rbx + 0x10]', 'lea     ecx, [rbx + 0x14]'),
            (driver, '        in      accumulator, dx',
             '''        if offset = FM801_CODEC_COMMAND
                call    fm801_model_poll
        end if
        mov     accumulator, [fm801_model_regs + offset]'''),
            (driver, '        out     dx, accumulator',
             '''        mov     [fm801_model_regs + offset], accumulator
        if offset = FM801_CODEC_COMMAND
                call    fm801_model_command
        end if'''),
            (driver, '        call    fm801_reset', '        call    fm801_model_reset'),
            (driver, '        fm801_out FM801_PLAY_CONTROL, ax\n.done:',
             '        fm801_out FM801_PLAY_CONTROL, ax\n        call    fm801_model_start\n.done:'),
            (driver, '\nfm801_init:', '\n' + model + '\nfm801_init:'),
            ('drivers/audio/state.inc', 'fm801_input rb FM801_WRITE_BLOCK',
             '''fm801_input rb FM801_WRITE_BLOCK
align 8
fm801_model_last_tick dq 0
fm801_model_regs:
        rb 128
fm801_model_codec rw 64
fm801_model_pending db 0
fm801_model_mono_frames dd 0
fm801_model_stereo_frames dd 0
fm801_model_cursor dd 0
fm801_model_fault db 0
fm801_model_failed db 0
fm801_model_wrapped db 0'''),
            ('desktop/desktop.inc', '        call    pcm_pending',
             '        call    fm801_model_tick\n        call    pcm_pending'),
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
        menu.write_text('[Config]\ntitle=FM801 test\ndefault_icon=35\n[Test]\n'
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
            wait('K64-FM801-MODEL-OK')
    print('PASS: FM801 PCI probe, AC-link timeout, headphone capability and floating register, VRA and AD1819A setup, hardware stereo attenuation, DMA periods, mono expansion and stereo restart after fault')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', required=True, type=Path)
    options = parser.parse_args()
    check(options.bin_dir.resolve())
