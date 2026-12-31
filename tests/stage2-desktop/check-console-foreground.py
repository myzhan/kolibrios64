#!/usr/bin/env python3
"""Check nested foreground programs and console cleanup through the Shell."""
import argparse
import os
from pathlib import Path
import runpy
import shutil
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


def disk_image(work, source):
    fork = Path(os.environ.get('FASM2_DIR', root.parent / 'fasm2')).resolve()
    host = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    probe = work / 'conprobe.bin'
    subprocess.run([host, "-iInclude 'fasm2.inc'", here / 'console-foreground-probe.asm', probe],
                   env={**os.environ, 'INCLUDE': str(fork / 'include')}, check=True)
    invalid = work / 'bad.bin'
    invalid.write_bytes(b'Invalid native executable')
    mapping = builder['load_manifest'](snapshot_manifest(source, work / 'payloads', root))
    mapping.update({'/PROGRAMS/CONPROBE.BIN': probe, '/PROGRAMS/BAD.BIN': invalid})
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=mapping)[0])
    return disk


def contains(text):
    pixels = runtime['glyph_line'](text, bytes.fromhex('e9edf2'), bytes.fromhex('10171f'))
    width = len(text) * 24

    def visible(rgb):
        for row in range(17):
            start = ((234 + row * 16) * 1024 + 204) * 3
            if all(rgb[start + i * 3072:start + i * 3072 + width] ==
                   pixels[i * width:(i + 1) * width] for i in range(16)):
                return True
        return False

    return visible


def check(work, bin_dir, source):
    disk = disk_image(work, source)
    esp = launcher['make_esp'](str(work), str(bin_dir))
    opts = SimpleNamespace(qemu='qemu-system-x86_64', mem=launcher['desktop_memory_mib'](disk.stat().st_size), cpu='qemu64,+popcnt',
                           smp=2, disk=str(disk), desktop=True, display='none')
    argv = launcher['qemu_argv'](opts, str(work), esp)
    with (work / 'qemu.log').open('w') as log:
        vm = subprocess.Popen(argv, cwd=work, stdout=log, stderr=subprocess.STDOUT)
        try:
            ui = desktop['Desktop'](work)

            def open_shell():
                ui.click(854, 160)
                ui.click(854, 160)
                ui.wait('Shell prompt', contains('0:/> '))

            keys = {'/': 'slash', ' ': 'spc', '-': 'minus', '.': 'dot'}

            def command(line):
                for char in line:
                    runtime['monitor'](work, f'sendkey {keys.get(char, char)} 25')
                    time.sleep(.06)
                ui.key('ret')

            # The serial milestone precedes any screen checks. Repeated
            # monitor screendumps during firmware startup stall slow runners.
            runtime['wait_foundation'](work)
            open_shell()
            prompt = contains('Inner waiting for Up and z')
            command('run -c /programs/conprobe.bin')
            ui.wait('nested input prompt in the original Terminal', prompt)
            ui.key('up')
            ui.key('z')
            ui.wait('outer foreground restored', contains('Outer console restored'))
            ui.wait('Shell received exit status', contains('Exit status: 7'))

            command('run -c /programs/bad.bin')
            command('echo loader returned')
            ui.wait('Shell restored after loader failure', contains('loader returned'))

            command('clear')
            ui.wait('old prompt removed', lambda rgb: not prompt(rgb))
            command('run -c /programs/conprobe.bin')
            ui.wait('nested task waiting when frontend closes', prompt)
            ui.key('esc')
            ui.wait('Terminal closed', lambda rgb: not prompt(rgb))
            open_shell()
            command('run -c /programs/conprobe.bin list')
            ui.wait('old nested tasks reaped', contains('Previous foreground processes closed'))
        except Exception:
            if dest := os.environ.get('K64_TEST_FAILURE_DIR'):
                evidence = Path(dest)
                evidence.mkdir(parents=True, exist_ok=True)
                for name in ('serial.log', 'qemu.log'):
                    if (work / name).is_file():
                        shutil.copyfile(work / name, evidence / name)
            raise
        finally:
            if vm.poll() is None:
                vm.terminate()
                try:
                    vm.wait(timeout=10)
                except subprocess.TimeoutExpired:
                    vm.kill()
                    vm.wait()
    print('PASS nested console delegation, input isolation, loader failure and teardown')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', required=True, type=Path)
    parser.add_argument('--disk', type=Path, default=root / 'build/fs-v1/disk-desktop.img')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-foreground-', dir='/tmp') as directory:
        check(Path(directory), args.bin_dir.resolve(), args.disk.resolve())
