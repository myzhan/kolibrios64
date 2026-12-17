#!/usr/bin/env python3
"""Compare boot TSC calibration against the RTC and the CPU Speed display."""

import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))
AC97SND = runpy.run_path(str(HERE / 'check-ac97snd.py'))
MATCH = AC97SND['mp3info']['matches']
ROOT = HW['REPO']
FAT = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']


def check(art, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    probe = art / 'probe.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'cpuspeed-probe.asm', probe],
                   env={**os.environ, 'INCLUDE': str(fork / 'include')}, check=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    files['/PROGRAMS/CPURATE.BIN'] = probe
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=files)[0])
    serial = art / 'serial.log'

    def reported():
        fs = FAT(disk.read_bytes())
        if not any(entry.name == 'CPURATE.BIN' for entry in fs.root()):
            return None
        return struct.unpack('<QQ', fs.read('/CPURATE.BIN'))

    with HW['machine'](art, bin_dir, serial=f'file:{serial}',
                       drives=(f'if=none,id=cpurate,file={disk},format=raw',),
                       devices=('virtio-blk-pci-transitional,drive=cpurate',)):
        ui = DESKTOP['Desktop'](art)
        ui.wait('boot', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
        AC97SND['run_command'](ui, 'cpurate')
        deadline = time.monotonic() + 15
        while (sample := reported()) is None and time.monotonic() < deadline:
            time.sleep(.1)
        assert sample is not None, 'TSC probe produced no result'
        calibrated, measured = sample
        assert measured > 0 and abs(calibrated - measured) * 20 <= measured, (calibrated, measured)

        AC97SND['run_command'](ui, 'cpuspeed')
        label = f'CPU RUNNING AT {calibrated // 1000000:05} MHZ'

        def speed(frame):
            return MATCH(frame, 104, 136, label, bytes.fromhex('e9edf2'), bytes.fromhex('182532'))

        ui.wait('CPU Speed displays the calibrated MHz', speed)
        ui.click(287, 111)
        ui.wait('close button closes CPU Speed', lambda frame: not speed(frame))
    print(f'PASS: calibrated TSC {calibrated} Hz, sampled against the RTC at {measured} Hz')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-cpuspeed.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
