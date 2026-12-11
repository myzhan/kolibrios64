#!/usr/bin/env python3
"""Check both stock System Panel entry points and native diagnostics in QEMU."""

import argparse
from pathlib import Path
import runpy
import shutil
import subprocess
import time
from types import SimpleNamespace

REPO = Path(__file__).resolve().parents[2]
runtime = runpy.run_path(str(Path(__file__).with_name('check-runtime.py')))
launcher = runtime['runner']
PANEL_INK = bytes.fromhex('121212')
PANEL_BACK = bytes.fromhex('f0f0f0')
TOP = bytes.fromhex('dce0e7')
CPU_INK = bytes.fromhex('161616')
CPU_MUTED = bytes.fromhex('585858')


def check_desktop(art):
    monitor = runtime['monitor']
    mouse_x, mouse_y = 517, 387

    def wait(label, probe):
        deadline = time.monotonic() + 18
        while time.monotonic() < deadline:
            if probe():
                return
            time.sleep(0.12)
        raise ValueError(f'missing {label}')

    def frame(label, probe):
        wait(label, lambda: probe(runtime['logical_capture'](art, f'syspanel-{label}.ppm')))

    def text(label, x, y, value, ink=PANEL_INK, background=PANEL_BACK):
        glyphs = runtime['glyph_line'](value, ink, background)
        frame(label, lambda image: runtime['crop'](image, x, y, len(value) * 8, 16) == glyphs)

    def click(x, y):
        nonlocal mouse_x, mouse_y
        while (x, y) != (mouse_x, mouse_y):
            dx = min(127, max(-127, x - mouse_x))
            dy = min(127, max(-127, y - mouse_y))
            monitor(art, f'mouse_move {dx} {dy}')
            mouse_x += dx
            mouse_y += dy
            time.sleep(0.06)
        for state in (1, 0):
            monitor(art, f'mouse_button {state}')
            time.sleep(0.14)

    def keys(*names):
        for name in names:
            if 'invalid parameter' in monitor(art, f'sendkey {name} 30').lower():
                raise ValueError(f'QEMU rejected {name}')
            time.sleep(0.15)

    serial = art / 'serial.log'
    wait('boot marker', lambda: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
    wait('VirtIO scanout', lambda: runtime['parse_ppm'](
        runtime['capture'](art, name='syspanel-scanout.ppm'))[:2] == (2048, 1536))

    # The stock desktop shortcut opens the panel at the default origin.
    click(990, 161)
    click(990, 161)
    text('shortcut', 424, 229, 'KolibriOS System Panel', background=TOP)
    text('configuration', 202, 264, 'Configuration')
    tile = (REPO / 'user/syspanel/panelicons.bgrx').read_bytes()[4096:8192]
    icon = b''.join(tile[index:index + 3][::-1] for index in range(0, 4096, 4))
    frame('date-icon', lambda image: runtime['crop'](image, 307, 290, 32, 32) == icon)
    click(230, 303)
    text('autorun-cedit', 158, 150, 'autorun.dat', bytes(3), b'\xff' * 3)
    keys('esc')
    text('back-from-autorun', 202, 264, 'Configuration')

    keys('pgdn')
    text('diagnostics', 202, 419, 'Diagnostics')
    click(231, 459)
    text('pci', 336, 356, 'PCI Device Enumerator', bytes.fromhex('172737'), bytes.fromhex('ffffff'))
    keys('esc')
    text('back-to-panel', 202, 419, 'Diagnostics')
    click(319, 459)
    text('cpu', 336, 351, 'CPUID - Processor Information', CPU_INK)
    text('vendor', 524, 420, 'GenuineIntel', CPU_INK)
    keys('2')
    text('feature-name', 342, 420, 'FPU', CPU_MUTED)
    text('feature-value', 446, 420, 'Yes', CPU_INK)
    keys('3')
    text('cache-columns', 342, 415, 'Level', CPU_MUTED)
    text('cache-level', 342, 435, 'L1', CPU_INK)
    keys('esc', 'esc')
    click(32, 754)
    click(100, 623)
    text('start-menu', 424, 229, 'KolibriOS System Panel', background=TOP)
    print('PASS: stock shortcut and menu, section icons, paging and native PCI/CPUID tools')


def check(art, bin_dir):
    art.mkdir(parents=True, exist_ok=True)
    (art / 'serial.log').unlink(missing_ok=True)
    disk = art / 'disk.img'
    shutil.copy2(REPO / 'build/fs-v1/disk-desktop.img', disk)
    esp = launcher['make_esp'](str(art), str(bin_dir))
    args = SimpleNamespace(qemu='qemu-system-x86_64', mem=128,
                           cpu='qemu64,+popcnt,vendor=GenuineIntel',
                           disk=str(disk), desktop=True, display='none')
    argv = launcher['qemu_argv'](args, str(art), esp)
    with (art / 'qemu.log').open('w') as log:
        proc = subprocess.Popen(argv, cwd=art, stdout=log, stderr=subprocess.STDOUT)
        try:
            check_desktop(art)
        finally:
            if proc.poll() is None:
                proc.terminate()
            proc.wait(timeout=15)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    parser.add_argument('--bin-dir', required=True, type=Path)
    options = parser.parse_args()
    check(options.art_dir.resolve(), options.bin_dir.resolve())
