#!/usr/bin/env python3
"""Exercise the native C Gears client on a 3840x2160 logical and GOP desktop."""
import argparse
import os
from pathlib import Path
import runpy
import re
import shutil
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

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


PAGE = 4096
FRAME = 3840 * 2160 * 4
CANVAS = 0xffffc00040000000
FULLSCREEN = 0xffffc0004c000000
SURFACES = 0xffffc00050000000
STRIDE = 4096 * 3072 * 4


def mappings(art):
    """Snapshot the active CR3 while the guest cannot change tasks or mappings."""
    monitor = hw['monitor']
    mask = 0x000ffffffffff000
    tables = {}

    def table(pa):
        if pa not in tables:
            assert 0 < pa < 1 << 32 and not pa % PAGE, hex(pa)
            path = art/'table.raw'
            path.unlink(missing_ok=True)
            monitor(art, f'pmemsave {pa:#x} 0x1000 "{path}"')
            tables[pa] = struct.unpack('<512Q', path.read_bytes())
        return tables[pa]

    def frames(start, size):
        result = {}
        for va in range(start, start+size, PAGE):
            pa = root
            for shift in (39, 30, 21, 12):
                entry = table(pa)[(va >> shift) & 511]
                if not entry & 1:
                    break
                assert entry & 7 == 3, (hex(va), hex(entry))
                pa = entry & mask
                if shift == 12:
                    assert entry >> 63 and pa, (hex(va), hex(entry))
                    result[va] = pa
                else:
                    assert not entry & 128, (hex(va), hex(entry))
        return result

    monitor(art, 'stop')
    try:
        regs = monitor(art, 'info registers')
        root = int(re.search(r'\bCR3=([0-9a-fA-F]+)', regs)[1], 16) & mask
        canvas = frames(CANVAS, 2*FRAME)
        upload = frames(FULLSCREEN, FRAME)
        windows = {}
        for slot in range(26):
            windows.update(frames(SURFACES + slot*STRIDE, 400*400*4))
        return canvas, upload, windows
    finally:
        monitor(art, 'cont')


def check(work, bin_dir, binary, memory, cpu):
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
    installed = fixture_manifest(builder,ROOT/'user/desktop-manifest.json')
    app, module = '/KOLIBRIOS/3D/GEARS', '/LIB/TINYGL.K64'
    files = {'/PROGRAMS/RUN.BIN': probe, app:binary or installed[app], module:installed[module]}
    disk.write_bytes(builder['build_image'](manifest=files, include_roms=False)[0])
    art = work/'vm'
    serial = art/'serial.log'
    board = 'q35,max-ram-below-4g=1G' if memory == 1088 else 'q35'
    with hw['machine'](art, work, disk, machine=board, memory=memory, cpus=4, cpu=cpu,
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
        canvas, upload, windows = mappings(art)
        assert len(canvas) == 2*FRAME//PAGE and len(upload) == FRAME//PAGE, (len(canvas),len(upload))
        assert len(windows) == (400*400*4+PAGE-1)//PAGE, len(windows)
        pages = list(canvas.values()) + list(upload.values()) + list(windows.values())
        assert len(pages) == len(set(pages))
        high = sum(pa >= 1 << 32 for pa in pages)
        if memory == 512:
            assert high == 0
        elif memory == 1088:
            assert 0 < high <= 64*1024*1024//PAGE < len(pages), high
        else:
            assert high == len(pages), (high, len(pages))
        print('PASS distinct supervisor RW/NX frames, high', high, 'low', len(pages)-high)
        ui.key('f')
        hw['wait_frame'](art, 'restored', scene)
        assert mappings(art) == (canvas, {}, windows), 'fullscreen release changed live mappings'
        ui.key('esc')
        hw['wait_frame'](art, 'closed', lambda ppm: not scene(ppm))
        assert mappings(art) == (canvas, {}, {}), 'window surface survived exit'
    print('PASS C Gears on 3840x2160 GOP, three rotating fullscreen meshes, window restore and exit')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--binary', type=lambda path: Path(path).resolve())
    parser.add_argument('--memory', type=int, choices=(512, 1088, 5121), default=512,
                        help='MiB of guest RAM for low, mixed or high physical backing')
    parser.add_argument('--cpu', default='qemu64,+popcnt', help='QEMU processor model')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-gears4k.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.binary, args.memory, args.cpu)
