#!/usr/bin/env python3
"""Verify full-screen patterns, cursor controls and desktop restoration."""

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
BLACK = '000000'
WHITE = 'ffffff'


def check_desktop(art):
    monitor = runtime['monitor']
    pointer = [517, 387]

    def move(x, y):
        while (x, y) != tuple(pointer):
            dx = min(127, max(-127, x - pointer[0]))
            dy = min(127, max(-127, y - pointer[1]))
            monitor(art, f'mouse_move {dx} {dy}')
            pointer[0] += dx
            pointer[1] += dy
            time.sleep(0.06)

    def click(x, y):
        move(x, y)
        for state in (1, 0):
            monitor(art, f'mouse_button {state}')
            time.sleep(0.16)

    def key(name):
        if 'invalid parameter' in monitor(art, f'sendkey {name} 30').lower():
            raise ValueError(f'QEMU rejected {name}')
        time.sleep(0.13)

    def wait(label, probe):
        deadline = time.monotonic() + 20
        while time.monotonic() < deadline:
            if probe():
                return
            time.sleep(0.12)
        raise ValueError(f'missing {label}')

    def frame(label, probe):
        wait(label, lambda: probe(runtime['logical_capture'](art, f'disptest-{label}.ppm')))

    def text(label, x, y, value, ink, background):
        glyphs = runtime['glyph_line'](value, bytes.fromhex(ink), bytes.fromhex(background))
        frame(label, lambda image: runtime['crop'](image, x, y, len(value) * 8, 16) == glyphs)

    def pixels(label, *samples):
        frame(label, lambda image: all(
            runtime['crop'](image, x, y, 1, 1) == bytes.fromhex(color) for x, y, color in samples))

    serial = art / 'serial.log'
    wait('boot marker', lambda: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
    wait('VirtIO scanout', lambda: runtime['parse_ppm'](
        runtime['capture'](art, name='disptest-scanout.ppm'))[:2] == (2048, 1536))

    click(32, 754)
    click(100, 623)
    text('panel', 424, 229, 'KolibriOS System Panel', '121212', 'dce0e7')
    key('pgdn')
    text('diagnostics', 202, 419, 'Diagnostics', '121212', 'f0f0f0')
    click(412, 459)
    text('placement', 384, 362, 'Image Size and Placement', WHITE, BLACK)
    key('i')
    pixels('no-details', (376, 359, BLACK), (511, 250, WHITE),
           (100, 383, WHITE), (900, 740, BLACK), (1023, 767, WHITE))

    # The fullscreen lease consumes mouse edges. Clicking Menu must leave
    # the calibration frame intact. A visible cursor can still move.
    click(32, 754)
    pixels('no-menu', (100, 383, WHITE), (55, 753, BLACK))
    move(210, 170)
    frame('visible-cursor', lambda image: any(runtime['crop'](image, 210, 170, 12, 12)))
    key('c')
    frame('hidden-cursor', lambda image: not any(runtime['crop'](image, 210, 170, 12, 12)))
    move(310, 170)
    frame('hidden-moved', lambda image: not any(runtime['crop'](image, 310, 170, 12, 12)))
    key('c')
    frame('cursor-restored', lambda image: any(runtime['crop'](image, 310, 170, 12, 12)))
    key('c')

    patterns = [
        ('grid', [(100, 64, WHITE), (64, 100, WHITE), (100, 100, BLACK)]),
        ('horizontal', [(100, 48, WHITE), (100, 49, BLACK)]),
        ('vertical', [(63, 100, WHITE), (64, 100, BLACK)]),
        ('distortion', [(30, 100, WHITE), (100, 60, WHITE), (31, 100, BLACK)]),
        ('horizontal-resolution', [(58, 100, WHITE), (59, 100, BLACK), (70, 100, WHITE)]),
        ('vertical-resolution', [(100, 42, WHITE), (100, 43, BLACK), (100, 54, WHITE)]),
        ('moire', [(3, 100, WHITE), (4, 100, BLACK)]),
        ('reverse', [(40, 10, WHITE), (63, 10, BLACK), (40, 650, BLACK)]),
        ('flicker', [(40, 10, WHITE), (63, 10, WHITE), (40, 650, WHITE)]),
        ('glare', [(40, 10, BLACK), (40, 650, BLACK)]),
        ('interlacing', [(200, 60, WHITE), (200, 61, BLACK)]),
        ('regulation', [(25, 25, WHITE), (24, 25, BLACK), (100, 650, BLACK)]),
        ('primaries', [(100, 100, 'ff0000'), (420, 100, '00ff00'), (740, 100, '0000ff')]),
        ('gradient', [(512, 155, '800000'), (1023, 230, '00ff00'), (400, 210, BLACK)]),
        ('alignment', [(128, 25, '00ff00'), (128, 10, 'ff0000'), (32, 96, '00ff00'), (30, 96, 'ff0000')]),
        ('synchronization', [(33, 65, '00ffff'), (412, 300, 'ff0000'), (800, 300, '00ffff'), (33, 63, BLACK)]),
    ]
    for label, samples in patterns:
        key('spc')
        pixels(label, *samples)
    key('right')
    text('finish', 8, 8, 'Test has finished. Press ESC.', WHITE, BLACK)
    key('left')
    pixels('back', *patterns[-1][1])
    key('d')
    pixels('redraw', *patterns[-1][1])
    key('esc')
    text('restored-panel', 202, 419, 'Diagnostics', '121212', 'f0f0f0')
    click(412, 459)
    text('reopened', 384, 362, 'Image Size and Placement', WHITE, BLACK)
    key('esc')
    text('second-exit', 202, 419, 'Diagnostics', '121212', 'f0f0f0')
    print('PASS: 17 full-screen test patterns, cursor toggle, input isolation, exit and relaunch')


def check(art, bin_dir):
    art.mkdir(parents=True, exist_ok=True)
    disk = art / 'disk.img'
    shutil.copy2(REPO / 'build/fs-v1/disk-desktop.img', disk)
    esp = launcher['make_esp'](str(art), str(bin_dir))
    args = SimpleNamespace(qemu='qemu-system-x86_64', mem=128, cpu='qemu64,+popcnt',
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
