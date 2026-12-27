#!/usr/bin/env python3
"""Exercise the native C Gears client on a 3840x2160 logical and GOP desktop."""
import argparse
import os
from pathlib import Path
import runpy
import shutil
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
hw = runpy.run_path(str(HERE/'check-hardware-boot.py'))
ROOT = hw['REPO']
demo = runpy.run_path(str(HERE/'demo-session.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))


def view(ppm):
    width, height, rgb = hw['runtime']['parse_ppm'](ppm)
    if (width, height) != (3840, 2160):
        raise AssertionError(f'expected 4K scanout, got {width}x{height}')
    return rgb


def scene(ppm, full=False):
    rgb = view(ppm)
    if full:
        x, y, w, h, step = 0, 0, 3840, 2160, 16
    else:
        x, y, w, h, step = 100, 124, 400, 400, 4
    for col, row in ((x, y), (x+w-1, y), (x, y+h-1), (x+w-1, y+h-1)):
        pos = 3*(row*3840+col)
        if rgb[pos:pos+3] != bytes(3):
            return None
    gears = (set(), set(), set())
    for row in range(y+24, y+h, step):
        for col in range(x, x+w, step):
            i = 3*(row*3840+col)
            r, g, b = rgb[i:i+3]
            if r > 2*max(g, b):
                gears[0].add(i)
            elif g > 2*max(r, b):
                gears[1].add(i)
            elif b > 2*max(r, g):
                gears[2].add(i)
    if min(map(len, gears)) < 100:
        return None
    if full:
        # The lower-left red and lower-right green wheels must both reach
        # the bottom half. The smaller blue wheel lies above the other two.
        axis = 3*3840*1080
        if not (max(gears[2]) < axis < min(max(gears[0]), max(gears[1]))):
            return None
    return gears


def check(work, bin_dir, binary):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work/'run.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE/'gears-4k-launch.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork/'include')), check=True)
    # Use the NEC8 preference for UHD when QEMU firmware offers no EDID.
    shutil.copyfile(bin_dir/'KERNEL64.BIN', work/'KERNEL64.BIN')
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", '-iK64_GOP_4K = 1',
                    ROOT/'kernel/boot/bootx64.asm', work/'BOOTX64.EFI'],
                   env=dict(os.environ, INCLUDE=str(fork/'include')), check=True)
    disk = work/'disk.img'
    files = {'/PROGRAMS/RUN.BIN': probe, '/KOLIBRIOS/3D/GEARS': binary}
    disk.write_bytes(builder['build_image'](manifest=files, include_roms=False)[0])
    art = work/'vm'
    serial = art/'serial.log'
    with hw['machine'](art, work, disk, machine='q35', memory=512, cpus=4,
                       serial=f'file:{serial}', vga='none',
                       devices=('VGA,vgamem_mb=64,xres=3840,yres=2160',)):
        hw['wait_frame'](art, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        ui = demo['Desktop'](art)
        ui.key('meta_l-r')
        hw['wait_frame'](art, 'window', scene)
        ui.key('f')
        first = hw['wait_frame'](art, 'fullscreen', lambda ppm: scene(ppm, True))
        hw['wait_frame'](art, 'rotation', lambda ppm:
                         (now := scene(ppm, True)) and all(a != b for a, b in zip(first, now)))
        ui.key('f')
        hw['wait_frame'](art, 'restored', scene)
        ui.key('esc')
        hw['wait_frame'](art, 'closed', lambda ppm: not scene(ppm))
    print('PASS C Gears on 3840x2160 GOP, three rotating fullscreen meshes, window restore and exit')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--binary', type=Path, default=ROOT/'build/user-gears/gcc.bin')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-gears4k.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.binary.resolve())
