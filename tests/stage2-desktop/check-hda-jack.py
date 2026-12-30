#!/usr/bin/env python3
"""Exercise the production HDA routing code with a configurable three-pin codec fixture."""

import argparse
from pathlib import Path
import runpy
import shutil
import subprocess
import tempfile
import time
from types import SimpleNamespace

HERE = Path(__file__).resolve().parent
hardware = runpy.run_path(str(HERE / 'check-hardware-boot.py'))


def check(bin_dir, work_dir='/tmp'):
    with tempfile.TemporaryDirectory(prefix='k64-hda-jack-', dir=work_dir) as directory:
        work = Path(directory)
        model = (HERE / 'hda-jack-model.inc').read_text()
        model += (HERE / 'hda-output-model.inc').read_text()
        model += (HERE / 'hda-gain-model.inc').read_text()
        model += (HERE / 'hda-eapd-model.inc').read_text()
        model += (HERE / 'hda-pin-mute-model.inc').read_text()
        model += (HERE / 'hda-pin-rollback-model.inc').read_text()
        model += (HERE / 'hda-rirb-model.inc').read_text()
        model += (HERE / 'hda-line-events-model.inc').read_text()
        model += (HERE / 'hda-jack-stable-model.inc').read_text()
        model += (HERE / 'hda-power-model.inc').read_text()
        fixture = hardware['fixture_kernel'](work / 'fixture', bin_dir, [
            ('drivers/audio/hda-power.inc', 'call    pcm_io_delay', 'call    hda_model_power_delay'),
            ('drivers/audio/hda-output.inc', 'jmp     pcm_io_delay', 'jmp     hda_model_settle'),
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
hda_model_line_presence dd 0
hda_model_line_triggers db 0
hda_model_line_reads db 0
hda_model_line_event db 0
hda_model_amp_writes dd 0
hda_model_amp_gain db 0
hda_model_sel_gain db 0
hda_gain_fault db 0
hda_gain_error db 0
hda_gain_regs dq 0
hda_gain_sets dq 0
hda_gain_reads dq 0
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
hda_model_eapd dd 020401h
hda_model_eapd_reads dd 0
hda_model_eapd_writes dd 0
hda_model_eapd_fault db 0
hda_model_pins dd 0
hda_pin_fault db 0
hda_pin_sets dd 0
hda_pin_gets dd 0
hda_model_pin_gain dd 0
hda_model_pin_amps db 0
hda_model_amp_timeout db 0
hda_model_stuck_right db 0
hda_model_ignore_pin db 0
hda_model_bad_read db 0
hda_model_reads db 0
hda_model_triggers db 0
hda_model_trigger_required db 0
hda_model_trigger_armed db 0
hda_model_trigger_error db 0
hda_model_writes db 0
hda_model_tags db 0
hda_model_output_fault db 0
hda_model_dac_format dw 0,0
hda_model_dac_tag db 0,0
hda_model_detach db 0,0
hda_model_format_sets db 0,0
hda_model_select_sets db 0
hda_model_tag_restores db 0
hda_model_settled db 0
hda_model_delays db 0
hda_model_order_error db 0
hda_model_pin_source db 0
hda_model_fail_disable db 0
hda_model_unsol db 0
hda_model_latch db 0
hda_line_latch db 0
hda_line_ignore db 0
hda_line_sets db 0
hda_line_stream db 0
hda_model_submit_enabled db 0
hda_model_interleave db 0
hda_model_vendor dd 0
hda_model_power_writes dd 0
hda_model_power_reads dd 0
hda_model_power_ticks dd 0
hda_model_power_hold dd 0
hda_model_power_mode db 0
hda_power_case db 0
hda_power_regs rb 9
hda_power_gets rb 9
hda_power_wakes dd 0
hda_power_sleeps dd 0
hda_power_order_error db 0
hda_model_done db 0'''),
            ('desktop/desktop.inc', '        call    hda_jack_tick',
             '        call    hda_model_probe\n        call    hda_jack_tick'),
        ])
        art = work / 'qemu'
        serial = art / 'serial.log'
        ramdisk = hardware['REPO'] / 'build/fs-v1/disk-desktop.img'
        # Use the common launcher so K64_QEMU_MONITOR_PIPE also works
        # on hosts which cannot bind a Unix monitor socket.
        launcher = hardware['launcher']
        esp = launcher['make_esp'](str(art), str(fixture))
        shutil.copyfile(ramdisk, Path(esp) / 'EFI/RAMDISK.IMG')
        memory = launcher['desktop_memory_mib'](ramdisk.stat().st_size)
        opts = SimpleNamespace(qemu='qemu-system-x86_64', mem=memory, cpu='qemu64,+popcnt',
                               disk=None, desktop=True, display='none', hold_power=True)
        vm = subprocess.Popen(launcher['qemu_argv'](opts, str(art), esp), cwd=art)
        try:
            deadline = time.monotonic() + 30
            log = ''
            while time.monotonic() < deadline:
                if vm.poll() is not None:
                    raise ValueError(f'HDA jack fixture exited with status {vm.returncode}:\n{log}')
                if serial.exists():
                    log = serial.read_text(errors='replace')
                    if 'K64-HDA-JACK-OK' in log:
                        break
                    if 'K64-HDA-JACK-FAIL' in log:
                        raise ValueError(log)
                time.sleep(.1)
            else:
                raise ValueError(f'HDA jack fixture timed out:\n{log}')
        finally:
            hardware['stop_qemu'](vm)
    print('PASS HDA D0 readiness, Conexant settle, power timeout and capture path, ring stop and command failures, fixed, cyclic and ranged connections, fixed speaker, line-out and headphone switching, fallback, shared route, stereo amplifier mute, unmute and bounded retries, EAPD with balanced and swapped outputs, jack insertion/removal, triggered measurement, unsolicited events interleaved with replies, overflow and timeout recovery, mute retry, and firmware-disabled detection')
    print('PASS HDA mono/stereo pin amps, master mute during switching, ignored pin writes, invalid readback and independent shutdown after amp timeout')
    print('PASS HDA initial pin verification, EAPD capability, readback, ignored SET, timeout, three-pin rollback and retry')
    print('PASS HDA original pin controls across probe and jack failures, lost replies, '
          'invalid snapshots, bounded restore, local mute and retry')
    print('PASS HDA playback D1/D2/D3 snapshots, lost wake and restore replies, '
          'reverse cleanup, group fallback, D0 settling and jack isolation')
    print('PASS HDA DAC and selector snapshots, stream/channel and format restore, '
          '1 ms ordering, lost replies, shared and independent routes, cleanup retry and reprobe')
    print('PASS HDA analog gain and mute snapshots, indexed input, per-channel rollback, '
          'partial SET, cleanup faults, shared route and muted reprobe')
    print('PASS HDA deferred headphone and line measurements, contact bounce, lost events, '
          'WALLCLK wrap, interleaved headphone insertion and bounded retry')
    print('PASS independent line and headphone events, DP response interleave, '
          'shared DAC, mixed polling, line-only detector and lost line event recovery')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', required=True, type=Path)
    parser.add_argument('--work-dir', type=Path, default=Path('/tmp'))
    args = parser.parse_args()
    check(args.bin_dir.resolve(), args.work_dir.resolve())
