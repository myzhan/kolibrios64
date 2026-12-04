#!/usr/bin/env python3
"""Exercise the production HDA routing code with a two-output codec fixture."""

import argparse
from pathlib import Path
import runpy
import tempfile
import time

HERE = Path(__file__).resolve().parent
hardware = runpy.run_path(str(HERE / 'check-hardware-boot.py'))


def check(bin_dir):
    with tempfile.TemporaryDirectory(prefix='k64-hda-jack-', dir='/tmp') as directory:
        work = Path(directory)
        model = (HERE / 'hda-jack-model.inc').read_text()
        fixture = hardware['fixture_kernel'](work / 'fixture', bin_dir, [
            ('drivers/audio/hda-codec.inc', 'hda_verb:\n', model + '\nhda_verb:\n'
             '        jmp     hda_model_verb\n'),
            ('drivers/audio/state.inc', 'hda_input rb HDA_BUF_BYTES', '''hda_input rb HDA_BUF_BYTES
hda_model_mmio rb 64
hda_model_presence dd 0
hda_model_headphone_default dd 0200000h
hda_model_eapd dd 0
hda_model_pins dw 0
hda_model_reads db 0
hda_model_writes db 0
hda_model_tags db 0
hda_model_fail_disable db 0
hda_model_done db 0'''),
            ('desktop/desktop.inc', '        call    hda_jack_tick',
             '        call    hda_model_probe\n        call    hda_jack_tick'),
        ])
        art = work / 'qemu'
        serial = art / 'serial.log'
        ramdisk = hardware['REPO'] / 'build/fs-v1/disk-desktop.img'
        with hardware['machine'](art, fixture, ramdisk, serial=f'file:{serial}'):
            deadline = time.monotonic() + 30
            log = ''
            while time.monotonic() < deadline:
                if serial.exists():
                    log = serial.read_text(errors='replace')
                    if 'K64-HDA-JACK-OK' in log:
                        break
                    if 'K64-HDA-JACK-FAIL' in log:
                        raise ValueError(log)
                time.sleep(.1)
            else:
                raise ValueError(f'HDA jack fixture timed out:\n{log}')
    print('PASS HDA shared route, EAPD, jack insertion/removal, mute retry, and firmware-disabled detection')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', required=True, type=Path)
    check(parser.parse_args().bin_dir.resolve())
