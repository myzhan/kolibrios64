#!/usr/bin/env python3
"""Package an unattended hardware report using a diagnostic kernel."""
import argparse
from pathlib import Path
import runpy
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
TOOLS = ROOT / 'tools'


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/nec8')
    args = parser.parse_args()
    output = args.bin_dir.resolve()
    kernel = (output / 'KERNEL64.BIN').read_bytes()
    if b'USB-DIAG ' not in kernel:
        parser.error('build this directory with K64_USB_DIAG=1 first')
    builder = runpy.run_path(str(TOOLS / 'build-fat32-image.py'))
    manifest = builder['load_manifest'](ROOT / 'user/desktop-manifest.json')
    manifest = {name: ROOT / path for name, path in manifest.items()}
    manifest['/SETTINGS/NETWORK.INI'] = ROOT / 'user/settings/network-nec8.ini'
    for font in ('UI8.A4', 'UI16.A4', 'SC-OFL.TXT'):
        manifest['/FONTS/' + font] = ROOT / 'user/charsets/fonts' / font
    auto = output / 'autorun.dat'
    startup = manifest['/SETTINGS/AUTORUN.DAT'].read_text().rstrip()
    auto.write_text(startup + '\n/PROGRAMS/TERM.BIN "--exec /programs/hwprobe.bin --audio" 0\n')
    manifest['/SETTINGS/AUTORUN.DAT'] = auto
    disk = output / 'disk-probe.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    subprocess.run([sys.executable, '-B', str(TOOLS / 'build-ventoy-image.py'),
                    str(output), str(disk)], check=True)


if __name__ == '__main__':
    main()
