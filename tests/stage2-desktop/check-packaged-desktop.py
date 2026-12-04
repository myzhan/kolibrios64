#!/usr/bin/env python3
"""Drive the desktop through QEMU using the packaged release image."""
import argparse
from pathlib import Path
import runpy
import subprocess
from types import SimpleNamespace

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
runner = runpy.run_path(str(ROOT / 'tools/run-qemu-debug.py'))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    parser.add_argument('--bin-dir', type=Path, required=True)
    parser.add_argument('--resize', action='store_true', help='exercise live VirtIO display resizing over RFB')
    args = parser.parse_args()
    art = args.art_dir.resolve()
    art.mkdir(parents=True, exist_ok=True)
    for filename in ('serial.log', 'monitor.sock', 'vnc.sock'):
        (art / filename).unlink(missing_ok=True)
    image = args.bin_dir.resolve() / 'KolibriOS64.img'
    config = SimpleNamespace(qemu='qemu-system-x86_64', mem=256 if args.resize else 128, cpu='qemu64,+popcnt',
                             desktop=True, display='none', disk=None)
    command = runner['qemu_argv'](config, str(art), None,
                                  boot_drive=f'file={image},format=raw,snapshot=on')
    check = ['python3', '-u', str(HERE / 'check-runtime.py'), str(art)]
    if args.resize:
        vnc = art/'vnc.sock'
        command.extend(('-vnc', f'unix:{vnc}'))
        check.extend(('--vnc-socket', str(vnc)))
    with (art / 'qemu.log').open('w') as log:
        machine = subprocess.Popen(command, cwd=art, stdout=log, stderr=subprocess.STDOUT)
        try:
            subprocess.run(check, check=True, timeout=180)
        finally:
            if machine.poll() is None:
                machine.terminate()
            machine.wait(timeout=10)


if __name__ == '__main__':
    main()
