#!/usr/bin/env python3
"""Boot with no emulated UART or VirtIO devices and exercise the GOP path."""

import argparse
import os
from pathlib import Path
import runpy
import shutil
import subprocess
import time
from contextlib import contextmanager

REPO = Path(__file__).resolve().parents[2]
runtime = runpy.run_path(str(Path(__file__).with_name('check-runtime.py')))
launcher = runtime['runner']
capture = runtime['capture']
monitor = runtime['monitor']
glyph_line = runtime['glyph_line']


@contextmanager
def machine(art, bin_dir, ramdisk=None, *, machine='pc', serial='none',
            devices=(), drives=(), memory=128, vga='std', trace=()):
    art.mkdir(parents=True, exist_ok=True)
    esp = Path(launcher['make_esp'](str(art), str(bin_dir)))
    payload = esp / 'EFI/RAMDISK.IMG'
    if ramdisk:
        shutil.copyfile(ramdisk, payload)
    else:
        payload.unlink(missing_ok=True)
    argv = [
        'qemu-system-x86_64', '-machine', machine, '-accel', 'tcg', '-m', str(memory), '-cpu', 'qemu64,+popcnt',
        '-bios', str(REPO / 'OVMF.fd'), '-drive', launcher['esp_drive'](str(esp)),
        '-display', 'none', '-vga', vga, '-serial', serial, '-nic', 'none',
        '-monitor', f'unix:{art / "monitor.sock"},server=on,wait=off',
        '-no-reboot', '-no-shutdown',
    ]
    for drive in drives:
        argv.extend(('-drive', drive))
    for device in devices:
        argv.extend(('-device', device))
    for event in trace:
        argv.extend(('-trace', f'enable={event}'))
    with (art / 'qemu.log').open('w') as log:
        proc = subprocess.Popen(argv, cwd=art, stdout=log, stderr=subprocess.STDOUT)
        try:
            yield payload
        finally:
            if proc.poll() is None:
                proc.terminate()
            proc.wait(timeout=15)


def fixture_kernel(case, bin_dir, edits):
    """Build a normal kernel from an isolated tree with precise source edits."""
    tree = case / 'source'
    tree.mkdir(parents=True, exist_ok=True)
    shutil.copytree(REPO / 'kernel', tree / 'kernel', dirs_exist_ok=True)
    for directory in ('build', 'user'):
        link = tree / directory
        if not link.is_symlink():
            link.symlink_to(REPO / directory, target_is_directory=True)
    for path, before, after in edits:
        source_file = tree / 'kernel' / path
        source = source_file.read_text()
        if source.count(before) != 1:
            raise ValueError(f'{path}: wrong number of fixture anchors for {before}')
        source_file.write_text(source.replace(before, after))
    output = case / 'bin'
    output.mkdir(exist_ok=True)
    shutil.copyfile(bin_dir / 'BOOTX64.EFI', output / 'BOOTX64.EFI')
    fork = Path(os.environ.get('FASM2_DIR', str(REPO.parent / 'fasm2'))).resolve()
    assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", str(tree / 'kernel/kernel64.asm'),
                    str(output / 'KERNEL64.BIN')],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    return output


def wait_frame(art, name, probe):
    deadline = time.monotonic() + 40
    while time.monotonic() < deadline:
        try:
            ppm = capture(art, name=name + '.ppm')
        except (OSError, ValueError):
            time.sleep(0.15)
            continue
        if probe(ppm):
            return
        time.sleep(0.15)
    raise ValueError(f'{art.name}: missing {name}')


def crop(ppm, x, y, width, height):
    screen_width, screen_height, rgb = runtime['parse_ppm'](ppm)
    if (screen_width, screen_height) == (1024, 768):
        scale = 1
    elif (screen_width, screen_height) == (2048, 1536):
        scale = 2
    else:
        return b''
    return b''.join(
        rgb[offset:offset + 3]
        for row in range(y, y + height)
        for col in range(x, x + width)
        for offset in ((row * screen_width + col) * scale * 3,)
    )


def text(art, name, x, y, label, ink, background, rows=16):
    pixels = glyph_line(label, bytes.fromhex(ink), bytes.fromhex(background))
    expected = pixels[:len(label) * 8 * 3 * rows]
    wait_frame(art, name, lambda ppm: crop(ppm, x, y, len(label) * 8, rows) == expected)


def check(art, bin_dir):
    image = REPO / 'build/fs-v1/disk-desktop.img'
    good = art / 'ramdisk'
    wallpaper = (REPO / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()

    def desktop(ppm):
        locations = [(10, 200), (500, 300), (16, 747)]
        for x, y in locations:
            offset = (1024 * y + x) * 4
            if crop(ppm, x, y, 1, 1) != wallpaper[offset:offset + 3][::-1]:
                return False
        return True

    with machine(good, bin_dir, image) as payload:
        wait_frame(good, 'desktop', desktop)
        print('PASS: GOP desktop boot from RAM disk with COM1 and VirtIO absent')

        def key(*names):
            for name in names:
                monitor(good, f'sendkey {name} 40')
                time.sleep(0.13)

        x, y = 517, 387
        while (x, y) != (34, 92):
            dx = min(127, max(-127, 34 - x))
            dy = min(127, max(-127, 92 - y))
            monitor(good, f'mouse_move {dx} {dy}')
            x += dx
            y += dy
            time.sleep(0.06)
        def open_tinypad(label):
            for state in (1, 0, 1, 0):
                monitor(good, f'mouse_button {state}')
                time.sleep(0.10)
            text(good, label, 204, 234, 'Untitled', 'ade8f4', '182532')

        open_tinypad('tinypad')
        key(*'volatile', 'f2', *'ramtest', 'dot', *'txt', 'ret')
        text(good, 'saved', 204, 499, 'Saved.', 'ade8f4', '182532')
        key('esc')
        wait_frame(good, 'closed', desktop)
        open_tinypad('new-process')
        key('f3', *'ramtest', 'dot', *'txt', 'ret')
        text(good, 'reopened', 206, 269, 'volatile', 'e9edf2', '263b4c', rows=14)
    if payload.read_bytes() != image.read_bytes():
        raise ValueError('runtime RAM disk writes modified the source image')
    print('PASS: normal FAT32 save/read with the firmware disk image unchanged')

    missing = art / 'no-disk'
    with machine(missing, bin_dir):
        text(missing, 'screen-error', 16, 16, 'K64-BOOT-ERROR', 'ffffff', '231a2a')
        text(missing, 'block-error', 16, 44, 'foundation: blk bring-up failed',
             'ffffff', '231a2a')
        text(missing, 'error-code', 16, 66, 'Status 0xFFFFFFFFFFFFFFFD',
             'ffffff', '231a2a')
    print('PASS: a missing boot disk is reported on GOP with COM1 absent')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    parser.add_argument('--bin-dir', required=True, type=Path)
    options = parser.parse_args()
    check(options.art_dir.resolve(), options.bin_dir.resolve())
