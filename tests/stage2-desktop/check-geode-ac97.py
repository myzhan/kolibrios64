#!/usr/bin/env python3
"""Exercise the native CS5535 and CS5536 AC97 PCM paths with a register fixture on QEMU PCI."""

import argparse
from concurrent.futures import ThreadPoolExecutor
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


def check(bin_dir, *, ad1819):
    with tempfile.TemporaryDirectory(prefix='k64-geode-', dir='/tmp') as directory:
        work = Path(directory)
        driver = 'drivers/audio/geode-ac97.inc'
        model = (HERE / 'geode-register-model.inc').read_text()
        identity = 'GEODE_CS5535_ID' if ad1819 else 'GEODE_CS5536_ID'
        identifier = '0x002e100b' if ad1819 else '0x20931022'
        bar = [(driver, '        mov     ebx,r8d\n        lea     ecx,[rbx+0x10]',
                '        mov     ebx,r8d\n        lea     ecx,[rbx+0x14]')] if ad1819 else []
        fixture = hardware['fixture_kernel'](work / 'fixture', bin_dir, [
            (driver, f'{identity} = {identifier}', f'{identity} = 0x00051b36'),
            *bar,
            (driver, '        ac97_in accumulator',
             '''        if offset = GEODE_CODEC_STATUS
                mov     accumulator,[geode_model_reply]
        else if offset = GEODE_CODEC_CONTROL
                xor     accumulator,accumulator
        else if offset = GEODE_PLAY_ADDRESS
                mov     accumulator,[geode_model_address]
        else if offset = GEODE_PLAY_STATUS
                mov     accumulator,[geode_model_status]
                mov     byte [geode_model_status],0
        else
                xor     accumulator,accumulator
        end if'''),
            (driver, '        ac97_out accumulator',
             '''        if offset = GEODE_CODEC_CONTROL
                call    geode_model_codec
        else if offset = GEODE_PLAY_TABLE
                mov     [geode_model_table],accumulator
        else if offset = GEODE_PLAY_COMMAND
                call    geode_model_play
        end if'''),
            (driver, '\ngeode_init:', f'\nGEODE_TEST_AD1819 = {int(ad1819)}\n{model}\ngeode_init:'),
            ('drivers/audio/state.inc', 'geode_base dq 0',
             '''geode_base dq 0
geode_model_last_tick dq 0
geode_model_reply dd 0
geode_model_codec_regs dw 128 dup 0xffff
geode_model_table dd 0
geode_model_address dd 0
geode_model_cursor dd 0
geode_model_stereo dd 0
geode_model_mono dd 0
geode_model_running db 0
geode_model_status db 0
geode_model_failed db 0
geode_model_wrapped db 0
geode_model_fault db 0'''),
            ('desktop/desktop.inc', '        call    pcm_pending',
             '        call    geode_model_tick\n        call    pcm_pending'),
        ])
        probe = work / 'pcm-probe.bin'
        fork = Path(os.environ.get('FASM2_DIR', str(ROOT.parent / 'fasm2'))).resolve()
        assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
        subprocess.run([assembler, "-iInclude 'fasm2.inc'", str(HERE / 'cmi-probe.asm'), str(probe)],
                       env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
        builder = usb['builder']
        manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
        menu = work / 'test.ini'
        menu.write_text('[Config]\ntitle=Geode test\ndefault_icon=35\n[Test]\n'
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
            wait('K64-GEODE-MODEL-OK')
    variant = 'CS5535/AD1819A' if ad1819 else 'CS5536/AC97'
    print(f'PASS {variant}: PCI probe, AC97 rate setup, cyclic PRDs and playback recovery')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', required=True, type=Path)
    options = parser.parse_args()
    with ThreadPoolExecutor(max_workers=2) as pool:
        checks = [pool.submit(check, options.bin_dir.resolve(), ad1819=variant)
                  for variant in (True, False)]
        for result in checks:
            result.result()
