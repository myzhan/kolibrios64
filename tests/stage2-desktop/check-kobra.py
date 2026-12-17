#!/usr/bin/env python3
"""Exercise a native Kobra broker with process and thread clients."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
hw = runpy.run_path(str(here/'check-hardware-boot.py'))
root = hw['REPO']


def check(art, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', root.parent/'fasm2')).resolve()
    asm = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = art/'ktest.bin'
    subprocess.run([asm, "-iInclude 'fasm2.inc'", here/'kobra-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork/'include')), check=True)
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, root/'user/desktop-manifest.json')
    manifest['/KTEST.BIN'] = probe
    disk = art/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    desktop = runpy.run_path(str(here/'demo-session.py'))['Desktop']
    run = runpy.run_path(str(here/'check-ac97snd.py'))['run_command']
    terminal = runpy.run_path(str(here/'check-whois.py'))['terminal_text']
    serial = art/'serial.log'
    with hw['machine'](art, bin_dir, disk, cpus=2, memory=256, serial=f'file:{serial}'):
        ui = desktop(art)
        ui.wait('boot',lambda _: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
        run(ui, 'term --exec /ktest.bin')
        ui.wait('Kobra clients',terminal('[Program exited] Status 0'))
    print('PASS Kobra process/thread multicast, mailbox isolation, TID expiry and slot reuse')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-kobra.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
