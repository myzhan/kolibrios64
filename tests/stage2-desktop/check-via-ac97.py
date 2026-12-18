#!/usr/bin/env python3
"""Exercise VIA PCI audio from native PCM syscalls through a DMA register model."""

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


def fixture_edits(variant, revision):
    driver = 'drivers/audio/via-ac97.inc'
    model = (HERE / 'via-ac97-model.inc').read_text()
    pci_id = {'VIA_686': '0x30581106', 'VIA_823X': '0x30591106'}[variant]
    warm = int(revision == 0x40)
    port_macros = []
    for base in ('[via_base]', '[via_channel]'):
        prefix = f'        mov     edx,{base}\n        add     edx,offset\n'
        port_macros.extend([
            (driver, prefix + '        in      accumulator,dx',
             prefix + '        mov     accumulator,[via_model_regs+offset]'),
            (driver, prefix + '        out     dx,accumulator', prefix + '''        if offset = VIA_CHANNEL_STATUS
                not     al
                and     byte [via_model_regs+offset],al
        else
                mov     [via_model_regs+offset],accumulator
        end if
        if offset = VIA_CHANNEL_CONTROL
                call    via_model_control
        else if offset = VIA_CODEC
                call    via_model_codec
        end if'''),
        ])
    return [
        (driver, f'{variant}_ID = {pci_id}', f'{variant}_ID = 0x00051b36'),
        (driver, 'lea     ecx,[rbx+0x10]', 'lea     ecx,[rbx+0x14]'),
        (driver, 'movzx   r13d,al', f'mov     r13d,{revision}'),
        (driver, '        test    al,1\n        jnz     .enable',
         f'        mov     eax,{warm}\n        test    al,1\n        jnz     .enable'),
        (driver, '        test    al,1\n        jnz     .link_ready',
         '        test    byte [via_model_link],1\n        jnz     .link_ready'),
        (driver, 'via_link_write:', 'via_model_real_link_write:'),
        ('drivers/audio/pcm-delay.inc', 'pcm_io_delay:', '''pcm_io_delay:
        call    via_model_delay'''),
        *port_macros,
        (driver, '\nvia_init:', '\n' + model + '\nvia_init:'),
        ('drivers/audio/state.inc', 'via_input rb VIA_PERIOD', '''via_input rb VIA_PERIOD
align 8
via_model_last_tick dq 0
via_model_regs:
        rb 256
via_model_codec_regs rb 128
via_model_mono_frames dd 0
via_model_stereo_frames dd 0
via_model_cursor dd 0
via_model_fault db 0
via_model_failed db 0
via_model_wrapped db 0
via_model_restart db 0
via_model_elapsed dd 0
via_model_phase db 0
via_model_link db 0
via_model_reset db 0
via_model_pending db 0
via_model_reads db 0'''),
        ('desktop/desktop.inc', '        call    pcm_pending',
         '        call    via_model_tick\n        call    pcm_pending'),
    ]


def check_variant(work, bin_dir, disk, variant, revision):
    work.mkdir()
    fixture = hardware['fixture_kernel'](work / 'fixture', bin_dir, fixture_edits(variant, revision))
    art = work / 'qemu'
    serial = art / 'serial.log'
    with hardware['machine'](art, fixture, disk, serial=f'file:{serial}',
                             devices=('pci-testdev',)):
        def wait(marker):
            deadline = time.monotonic() + 30
            while time.monotonic() < deadline:
                if serial.exists() and marker in serial.read_text(errors='replace'):
                    return
                time.sleep(.1)
            raise ValueError(f'{marker} missing in {work.name}:\n{serial.read_text()}')

        wait('K64-FOUNDATION-OK')
        desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop'](art)
        desktop.click(32, 754)
        desktop.click(100, 596)
        desktop.key('home')
        desktop.key('ret')
        wait('K64-VIA-AUDIO-OK')
    print(f'PASS: {work.name} PCI probe, AC-link, headphone capabilities, linked hardware attenuation, ring wrap and restart after an invalid DMA status')


def check(bin_dir):
    with tempfile.TemporaryDirectory(prefix='k64-via-', dir='/tmp') as directory:
        work = Path(directory)
        probe = work / 'pcm-probe.bin'
        fork = Path(os.environ.get('FASM2_DIR', str(ROOT.parent / 'fasm2'))).resolve()
        assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
        subprocess.run([assembler, "-iInclude 'fasm2.inc'", "-iAC97_MIXER_CHECK = 1",
                        str(HERE / 'cmi-probe.asm'), str(probe)],
                       env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
        builder = usb['builder']
        manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
        menu = work / 'test.ini'
        menu.write_text('[Config]\ntitle=VIA audio test\ndefault_icon=35\n[Test]\n'
                        'Probe=/PROGRAMS/PCMPROBE.BIN,35\n')
        manifest.update({'/PROGRAMS/PCMPROBE.BIN': probe, '/SETTINGS/GAMES.INI': menu})
        disk = work / 'desktop.img'
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])
        cases = [('VT82C686', 'VIA_686', 0), ('VT8233A', 'VIA_823X', 0x40),
                 ('VT8251', 'VIA_823X', 0x70)]
        with ThreadPoolExecutor(max_workers=2) as pool:
            results = [pool.submit(check_variant, work / name, bin_dir, disk, variant, revision)
                       for name, variant, revision in cases]
            for result in results:
                result.result()


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', required=True, type=Path)
    args = parser.parse_args()
    check(args.bin_dir.resolve())
