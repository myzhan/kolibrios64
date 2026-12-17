#!/usr/bin/env python3
"""Check the MPU-401 protocol fixture and the MIDI TEST desktop entry."""
import argparse
import os
from pathlib import Path
import runpy
import shutil
import subprocess
import tempfile
from types import SimpleNamespace


here = Path(__file__).resolve().parent
desktop = runpy.run_path(str(here / 'demo-session.py'))
runtime = desktop['runtime']
launcher = runtime['runner']
root = desktop['ROOT']


def check_registers(work):
    fork = Path(os.environ.get('FASM2_DIR', root.parent / 'fasm2')).resolve()
    host = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    boot = work / 'EFI' / 'BOOT'
    boot.mkdir(parents=True)
    subprocess.run([host, "-iInclude 'fasm2.inc'", here / 'mpu401-fixture.asm',
                    boot / 'BOOTX64.EFI'],
                   env={**os.environ, 'INCLUDE': str(fork / 'include')}, check=True)
    vm = subprocess.run(['qemu-system-x86_64', '-accel', 'tcg', '-m', '128',
                         '-bios', root / 'OVMF.fd', '-drive', f'format=raw,file=fat:rw:{work}',
                         '-device', 'isa-debug-exit,iobase=0xf4,iosize=4', '-display', 'none',
                         '-serial', 'none', '-monitor', 'none', '-nic', 'none', '-no-reboot'],
                        timeout=30)
    if vm.returncode != 67:
        raise ValueError(f'MPU-401 register fixture returned {vm.returncode}')
    print('PASS MPU-401 reset retry, UART messages, ownership and timeout cleanup')


def check_desktop(work, bin_dir, source):
    work.mkdir()
    disk = work / 'disk.img'
    shutil.copyfile(source, disk)
    esp = launcher['make_esp'](str(work), str(bin_dir))
    opts = SimpleNamespace(qemu='qemu-system-x86_64', mem=128, cpu='qemu64,+popcnt',
                           disk=str(disk), desktop=True, display='none')
    argv = launcher['qemu_argv'](opts, str(work), esp)
    glyph_line = runtime['glyph_line']

    def status(text):
        pattern = glyph_line(text, bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
        width = len(text) * 24

        def visible(rgb):
            for y in range(137, 166):
                start = (y * 1024 + 30) * 3
                if all(rgb[start + i * 3072:start + i * 3072 + width] ==
                       pattern[i * width:(i + 1) * width] for i in range(16)):
                    return y
            return 0

        return visible

    with (work / 'qemu.log').open('w') as log:
        vm = subprocess.Popen(argv, cwd=work, stdout=log, stderr=subprocess.STDOUT)
        try:
            ui = desktop['Desktop'](work)
            ui.wait('desktop', lambda _: 'K64-FOUNDATION-OK' in
                    (work / 'serial.log').read_text())
            ui.click(32, 754)
            ui.click(100, 699)
            for key in 'midiplay':
                ui.key(key)
            ui.key('ret')
            y = ui.wait('MIDI TEST startup', status('MPU-401 at 330h'))
            ui.click(120, y - 45)
            unavailable = status('MPU-401 did not respond.')
            ui.wait('MIDI TEST missing hardware', unavailable)
            ui.key('esc')
            ui.wait('MIDI TEST closes', lambda rgb: not unavailable(rgb))
        finally:
            if vm.poll() is None:
                vm.terminate()
                vm.wait(timeout=10)
    print('PASS MIDI TEST launch, missing MPU-401 message and close')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    parser.add_argument('--disk', type=Path, default=root / 'build/fs-v1/disk-desktop.img')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-mpu401-', dir='/tmp') as directory:
        work = Path(directory)
        check_registers(work / 'fixture')
        check_desktop(work / 'desktop', args.bin_dir.resolve(), args.disk.resolve())
