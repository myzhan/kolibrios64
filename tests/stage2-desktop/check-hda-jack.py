#!/usr/bin/env python3
"""Exercise the production HDA routing code with a configurable three-pin codec fixture."""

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
        model += (HERE / 'hda-rirb-model.inc').read_text()
        model += (HERE / 'hda-power-model.inc').read_text()
        fixture = hardware['fixture_kernel'](work / 'fixture', bin_dir, [
            ('drivers/audio/hda-power.inc', 'call    pcm_io_delay', 'call    hda_model_power_delay'),
            ('drivers/audio/hda-codec.inc', 'mov     word [r14+68h],2',
             'call    hda_model_clear'),
            ('drivers/audio/hda-codec.inc', 'mov     word [r14+68h],1',
             'call    hda_model_immediate'),
            ('drivers/audio/hda-codec.inc', 'mov     byte [r14+5ch],0',
             'call    hda_model_stop'),
            ('drivers/audio/hda-codec.inc', 'hda_verb:\n', model + '\nhda_verb:\n'),
            ('drivers/audio/hda-codec.inc', 'mov     [r14+48h],cx',
             'mov     [r14+48h],cx\n        call    hda_model_submit'),
            ('drivers/audio/hda-codec.inc', 'mov     byte [r14+5dh],5',
             'mov     byte [r14+5dh],0'),
            ('drivers/audio/hda-rirb.inc', 'mov     byte [r14+5dh],5',
             'mov     byte [r14+5dh],0'),
            ('drivers/audio/state.inc', 'hda_input rb HDA_BUF_BYTES', '''hda_input rb HDA_BUF_BYTES
hda_model_mmio rb 128
hda_model_dma rb 2048
hda_model_presence dd 0
hda_model_amp_writes dd 0
hda_model_amp_gain db 0
hda_model_amp_fail db 0
hda_model_amp_target db 0
hda_model_stop_busy db 0
hda_model_stale db 0
hda_model_response db 2
hda_model_list_length dd 1
hda_model_list dd 2
hda_model_selected db 0ffh
hda_model_speaker_default dd 0100000h
hda_model_headphone_default dd 0200000h
hda_model_extra_default dd 40000000h
hda_model_extra_caps dd 10018h
hda_model_extra_widget dd 0400100h
hda_model_eapd dd 0
hda_model_pins dd 0
hda_model_reads db 0
hda_model_triggers db 0
hda_model_trigger_required db 0
hda_model_trigger_armed db 0
hda_model_trigger_error db 0
hda_model_writes db 0
hda_model_tags db 0
hda_model_fail_disable db 0
hda_model_unsol db 0
hda_model_latch db 0
hda_model_submit_enabled db 0
hda_model_interleave db 0
hda_model_vendor dd 0
hda_model_power_writes dd 0
hda_model_power_reads dd 0
hda_model_power_ticks dd 0
hda_model_power_hold dd 0
hda_model_power_mode db 0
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
    print('PASS HDA D0 readiness, Conexant settle, power timeout and capture path, ring stop and command failures, fixed, cyclic and ranged connections, line-out priority, fallback, shared route, stereo amplifier mute, unmute and bounded retries, EAPD with balanced and swapped outputs, jack insertion/removal, triggered measurement, unsolicited events interleaved with replies, overflow and timeout recovery, mute retry, and firmware-disabled detection')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', required=True, type=Path)
    check(parser.parse_args().bin_dir.resolve())
