#!/usr/bin/env python3
"""Exercise native AC'97 and HDA PCM-in using QEMU's silent audio input."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile
import time
from types import SimpleNamespace

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
serial = runpy.run_path(str(HERE / 'check-serial.py'))
root = serial['root']
launcher = serial['launcher']


def check(work, bin_dir, hda=False):
    if hda:
        serial["check_serial_fixture"](work / "model", "hda-input-model.asm",
                                       "HDA line and mic jack selection, live multi-stage mux, mixer and cross-ADC switching, DP isolation, DMA page discard, bounded impedance sampling, pin direction and bias, ADC format and stream/channel readback, multi-stage routing, shared and indexed live gain, caps, stereo readback, cycles, power, mixer isolation, shared playback and rollback")
        for index, codec in enumerate(('hda-duplex', 'hda-micro', 'hda-output'), 1):
            (work / codec).mkdir()
            run_probe(work / codec, bin_dir, index, codec)
            gain = ', owner-only gain controls' if index != 3 else ''
            print(f'PASS {codec}: capture source selection and playback{gain}')
        return
    serial["check_serial_fixture"](work / "model", "ac97-capture-model.asm",
                                   "ICH/SiS PCM-in register offsets, DMA bytes, FIFO faults, reset timeout and scrubbing")
    run_probe(work, bin_dir, 0, None)
    print('PASS AC97 capture: DMA wrap, backpressure, range checks, competing process, exit cleanup and line-in restart')


def run_probe(work, bin_dir, mode, codec):
    fork = Path(os.environ.get('FASM2_DIR', root.parent / 'fasm2')).resolve()
    asm = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work / 'probe.bin'
    subprocess.run([asm, "-iInclude 'fasm2.inc'", f"-iHDA_RECORD = {mode}", HERE / 'ac97-capture-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = runpy.run_path(str(root / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, root / 'user/desktop-manifest.json')
    files['/PROGRAMS/RECPROBE.BIN'] = probe
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=files)[0])
    esp = launcher['make_esp'](str(work), str(bin_dir))
    opts = SimpleNamespace(qemu='qemu-system-x86_64', mem=128, cpu='qemu64,+popcnt',
                           disk=str(disk), desktop=True, display='none', hold_power=True,
                           pcm_audio='none,in.frequency=48000', pcm_device='hda' if codec else 'ac97')
    argv = launcher['qemu_argv'](opts, str(work), esp)
    if codec:
        assert any(arg.startswith('hda-output,') for arg in argv)
        argv = [arg.replace('hda-output,', codec + ',') for arg in argv]
    with (work / 'qemu.log').open('w') as log:
        vm = subprocess.Popen(argv, cwd=work, stdout=log, stderr=subprocess.STDOUT)
        try:
            ui = serial['desktop']['Desktop'](work)
            ui.wait('desktop', lambda _: 'K64-FOUNDATION-OK' in (work / 'serial.log').read_text())
            ui.open_run()
            for key in 'recprobe':
                ui.key(key)
            ui.key('ret')
            until = time.monotonic() + 20
            last_error = None
            while time.monotonic() < until:
                # A host snapshot may see the new directory entry before
                # the guest has flushed the corresponding FAT sectors.
                try:
                    fs = serial['Fat32'](disk.read_bytes())
                    if any(entry.name == 'RECORD.TXT' for entry in fs.root()):
                        result = fs.read('/RECORD.TXT')
                        assert result == b'P', f'capture failed at stage {result!r}'
                        break
                except serial['Fat32Error'] as error:
                    last_error = error
                time.sleep(.2)
            else:
                raise AssertionError('capture probe did not report') from last_error
        finally:
            vm.terminate()
            vm.wait(timeout=10)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    parser.add_argument('--work-dir', type=Path, default=Path('/tmp'))
    parser.add_argument('--hda', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-record-', dir=args.work_dir.resolve()) as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.hda)
