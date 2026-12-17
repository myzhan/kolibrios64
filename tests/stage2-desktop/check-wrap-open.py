#!/usr/bin/env python3
"""Exercise executable path queries and the native wrap_open launcher."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile
import time
from types import SimpleNamespace

from fixture_manifest import snapshot_manifest


here = Path(__file__).resolve().parent
desktop = runpy.run_path(str(here / 'demo-session.py'))
runtime = desktop['runtime']
launcher = runtime['runner']
root = desktop['ROOT']
builder = runpy.run_path(str(root / 'tools/build-fat32-image.py'))
Fat32 = runpy.run_path(str(root / 'tests/stage2-fs/fat32_model.py'))['Fat32']


def make_disk(work, source):
    fork = Path(os.environ.get('FASM2_DIR', root.parent / 'fasm2')).resolve()
    host = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    probe = work / 'wraptest.bin'
    subprocess.run([host, "-iInclude 'fasm2.inc'", here / 'wrap-open-probe.asm', probe],
                   env={**os.environ, 'INCLUDE': str(fork / 'include')}, check=True)
    manifest = builder['load_manifest'](snapshot_manifest(source, work / 'payloads', root))
    wrapper = manifest['/PROGRAMS/WRAP_OPEN.BIN']
    for name in ('My Long Target_open.BIN', 'Plain_Open', 'Empty_OPEN.BIN', 'TEMPLATE.BIN'):
        manifest['/WRAP/' + name] = wrapper
    for name in ('My Long Target.BIN', 'Plain', 'Empty.BIN'):
        manifest['/WRAP/' + name] = probe
    manifest['/PROGRAMS/WRAPTEST.BIN'] = probe
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    return disk


def check(work, bin_dir, source):
    disk = make_disk(work, source)
    esp = launcher['make_esp'](str(work), str(bin_dir))
    opts = SimpleNamespace(qemu='qemu-system-x86_64', mem=128, cpu='qemu64,+popcnt',
                           disk=str(disk), desktop=True, display='none')
    argv = launcher['qemu_argv'](opts, str(work), esp)
    with (work / 'qemu.log').open('w') as log:
        vm = subprocess.Popen(argv, cwd=work, stdout=log, stderr=subprocess.STDOUT)
        try:
            ui = desktop['Desktop'](work)
            ui.wait('desktop', lambda _: 'K64-FOUNDATION-OK' in
                    (work / 'serial.log').read_text())
            ui.click(32, 754)
            ui.click(100, 699)
            for key in 'wraptest':
                ui.key(key)
            ui.key('ret')
            markers = {'LONG.OK', 'QUOTED.OK', 'EMPTY.OK', 'WRAP.OK'}
            deadline = time.monotonic() + 15
            while time.monotonic() < deadline:
                image = Fat32(disk.read_bytes())
                reported = markers & {entry.name for entry in image.root()}
                if reported == markers:
                    if any(image.read('/' + name) != b'OK' for name in reported):
                        raise ValueError('incorrect wrapper probe marker')
                    break
                time.sleep(.15)
            else:
                raise ValueError(f'wrapper probe did not report {sorted(markers - reported)}')
        finally:
            if vm.poll() is None:
                vm.terminate()
                vm.wait(timeout=10)
    print('PASS executable path query and wrap_open long, quoted and empty arguments')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    parser.add_argument('--disk', type=Path, default=root / 'build/fs-v1/disk-desktop.img')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-wrap-test-', dir='/tmp') as directory:
        check(Path(directory), args.bin_dir.resolve(), args.disk.resolve())
