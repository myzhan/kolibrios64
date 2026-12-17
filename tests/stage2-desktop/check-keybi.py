#!/usr/bin/env python3
"""Check native keyboard indicators while another window owns focus."""
import argparse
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
positions = ((25, 50), (25, 72), (25, 94))
colors = ((38, 59, 76), (83, 183, 132))


def lock_state(rgb):
    pixels = desktop['pixels'](rgb, positions)
    if all(color in colors for color in pixels):
        return tuple(color == colors[1] for color in pixels)
    return None


def check(work, bin_dir, source, usb):
    disk = work / 'disk.img'
    shutil.copyfile(source, disk)
    esp = launcher['make_esp'](str(work), str(bin_dir))
    opts = SimpleNamespace(qemu='qemu-system-x86_64', mem=128, cpu='qemu64,+popcnt',
                           disk=str(disk), desktop=True, display='none')
    argv = launcher['qemu_argv'](opts, str(work), esp)
    if usb:
        argv.extend(('-machine', 'pc,i8042=off', '-device', 'qemu-xhci,id=xhci',
                     '-device', 'usb-kbd,bus=xhci.0', '-device', 'usb-mouse,bus=xhci.0'))
    with (work / 'qemu.log').open('w') as log:
        vm = subprocess.Popen(argv, cwd=work, stdout=log, stderr=subprocess.STDOUT)
        try:
            ui = desktop['Desktop'](work)
            ui.wait('desktop', lambda _: 'K64-FOUNDATION-OK' in (work / 'serial.log').read_text())

            def launch(name):
                ui.click(32, 754)
                ui.click(100, 699)
                for key in name:
                    ui.key(key)
                ui.key('ret')

            launch('keybi')
            original = ui.wait('initial lock state', lock_state)
            launch('tinypad')
            ui.wait('Tinypad focused', lambda rgb: desktop['editor_title'](rgb, 'Untitled'))
            expected = list(original)
            for index, key in enumerate(('num_lock', 'caps_lock', 'scroll_lock')):
                ui.key(key)
                expected[index] = not expected[index]
                ui.wait(f'{key} updates background indicators',
                        lambda rgb: lock_state(rgb) == tuple(expected))
            for index, key in enumerate(('num_lock', 'caps_lock', 'scroll_lock')):
                ui.key(key)
                expected[index] = not expected[index]
                ui.wait(f'{key} restores background indicators',
                        lambda rgb: lock_state(rgb) == tuple(expected))
            ui.click(71, 20)
            ui.key('esc')
            ui.wait('indicator window closed', lambda rgb: lock_state(rgb) is None)
        finally:
            if vm.poll() is None:
                vm.terminate()
                vm.wait(timeout=10)
    print(f'PASS {"USB" if usb else "PS/2"} lock changes update the unfocused Keyboard Indicators')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    parser.add_argument('--disk', type=Path, default=root / 'build/fs-v1/disk-desktop.img')
    parser.add_argument('--usb', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-keybi-test-', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), args.disk.resolve(), args.usb)
