#!/usr/bin/env python3
"""Check native logical desktop sizing, wide GOP damage and live VirtIO resize."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import runpy
import tempfile
import time

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
GOP = runpy.run_path(str(HERE / 'check-gop-scanout.py'))
coverage_line = runpy.run_path(str(HERE / 'check-nec8-image.py'))['coverage_line']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
disk = HW['REPO'] / 'build/fs-v1/disk-desktop.img'


def label(frame, size, x, y, text, ink, paper, *, glyphs=HW['glyph_line']):
    w, h, rgb = HW['runtime']['parse_ppm'](frame, qemu_row_padding=True)
    if (w, h) != size:
        return False
    expected = glyphs(text, bytes.fromhex(ink), bytes.fromhex(paper))
    start = (y*w+x)*3
    return b''.join(rgb[i:i+len(text)*24] for i in range(start, start+16*w*3, w*3)) == expected


def check(guest, bin_dir, virtio, low_memory=False):
    guest.mkdir()
    serial = guest / 'serial.log'
    vnc = guest / 'vnc.sock' if virtio else None
    if virtio:
        size = (2048, 1536)
        devices = ('virtio-vga,xres=2048,yres=1536',)
    else:
        size = (3840, 2160)
        bin_dir = GOP['build_loader'](guest, bin_dir, size)
        devices = ('VGA,vgamem_mb=64,xres=3840,yres=2160',)
    ramdisk = disk
    if low_memory:
        # Lock the pressure test to the 160 MiB guest and 80 MiB disk
        # that reproduce exhaustion. SDK growth must not turn this into
        # an OVMF allocation failure before VMODE can run.
        builder = runpy.run_path(str(HW['REPO']/'tools/build-fat32-image.py'))
        files = builder['load_manifest'](HW['REPO']/'user/desktop-manifest.json')
        fixture = {p: src for p, src in files.items() if p in (
            '/PROGRAMS/RUN.BIN', '/PROGRAMS/VMODE.BIN', '/PROGRAMS/CROPFLAT.BIN',
            '/PROGRAMS/SYSPANEL.BIN') or p.startswith(('/SETTINGS/', '/SYS/SETTINGS/'))}
        ramdisk = guest/'low.img'
        ramdisk.write_bytes(builder['build_image'](size_mib=80, manifest=fixture)[0])
    with HW['machine'](guest, bin_dir, ramdisk, serial=f'file:{serial}', devices=devices,
                       memory=160 if low_memory else 256, vga='none', vnc_socket=vnc):
        ui = Desktop(guest)

        def wait(name, predicate):
            HW['wait_frame'](guest, name, predicate)
            (guest / (name + '.ppm')).unlink(missing_ok=True)

        # Each process caches its font on first use. The initial VMODE
        # starts on the small desktop, before switching to native 4K.
        font = HW['glyph_line']

        def native(w, h):
            wait(f'match-{w}-{h}', lambda f: label(
                f, (w, h), 556, 430, f'F5 Desktop: {w} x {h}', '121212', 'e2e4e8', glyphs=font))

        wait('boot', lambda _: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
        ui.key('meta_l-r')
        time.sleep(.5)
        for key in 'vmode':
            ui.key(key)
        ui.key('ret')
        time.sleep(.8)
        ui.key('f6')
        if low_memory:
            # The 4K GOP canvas plus shadow need 63 MiB, in addition to
            # the running kernel and RAM disk. Check rollback and reuse.
            wait('allocation-rejected', lambda f: scaled_text(
                f, size, 526, 452, 'Not enough memory', 'b63a47', 'f0f0f0'))
            ui.key('esc')
            ui.key('meta_l-r')
            time.sleep(.5)
            for key in 'cropflat logical xs1920 ys1080':
                ui.key('spc' if key == ' ' else key)
            ui.key('ret')
            time.sleep(.8)
            ui.key('meta_l-r')
            time.sleep(.5)
            for key in 'vmode':
                ui.key(key)
            ui.key('ret')
            wait('smaller-allocation', lambda f: scaled_text(
                f, size, 556, 430, 'F5 Desktop: 1920 x 1080', '121212', 'e2e4e8', (1920, 1080)))
            print('PASS: low-memory GOP rejected 4K and accepted 1920x1080')
            return
        native(*size)
        if virtio:
            with HW['runtime']['rfb_display'](vnc) as resize:
                for size in ((1600, 900), (3840, 2160), (1280, 1024), (2048, 1536)):
                    resize(*size)
                    native(*size)
        # Coordinates exceed both original limits. The pointer and menu at
        # the far edge exercise the stride of the compositor and GOP shadow.
        w, h = size
        ui.click(714, 120)
        def maximized(ppm):
            sw, sh, rgb = HW['runtime']['parse_ppm'](ppm, qemu_row_padding=True)
            if (sw, sh) != size:
                return False
            cw = min(w, (h-52)*570//342)
            ch = min(h-52, w*342//570)
            left, top = (w-cw)//2, 24+(h-52-ch)//2
            text = 'VirtIO GPU' if virtio else 'UEFI GOP'
            expected = HW['glyph_line'](text, bytes.fromhex('121212'), bytes.fromhex('f0f0f0'))
            return b''.join(rgb[i:i+3] for y in range(16, 32) for x in range(16, 16+8*len(text))
                            for i in [((top+(y*ch+341)//342)*w+left+(x*cw+569)//570)*3]) == expected

        wait('maximized', maximized)
        ui.click(w-36, 12)
        native(*size)
        ui.key('esc')
        ui.move(w-34, 161)
        ui.click(w-34, 161)
        ui.click(w-34, 161)
        if size == (3840, 2160):
            font = coverage_line
        wait('right-panel', lambda f: label(f, size, 424, 229, 'KolibriOS System Panel',
                                            '121212', 'dce0e7', glyphs=font))
        ui.key('esc')
        ui.click(32, h-14)
        wait('bottom-menu', lambda f: label(f, size, 35, h-440, 'Welcome', '101010', 'ddd7cf'))
        ui.key('esc')
        ui.key('meta_l-r')
        time.sleep(.5)
        for key in 'vmode':
            ui.key(key)
        ui.key('ret')
        native(*size)
        ui.key('f6')
        wait('reset', lambda f: scaled_text(
            f, size, 556, 430, 'F5 Desktop: 1024 x 768', '121212', 'e2e4e8', glyphs=font))
    print(f'PASS: {guest.name} native desktop, right shortcut, bottom menu and restore')


def scaled_text(frame, size, x0, y0, text, ink, paper, logical=(1024, 768), *, glyphs=HW['glyph_line']):
    w, h, rgb = HW['runtime']['parse_ppm'](frame, qemu_row_padding=True)
    if (w, h) != size:
        return False
    lw, lh = logical
    width, height = min(w, h*lw//lh), min(h, w*lh//lw)
    left, top = (w-width)//2, (h-height)//2
    expected = glyphs(text, bytes.fromhex(ink), bytes.fromhex(paper))
    return b''.join(rgb[i:i+3] for y in range(y0, y0+16) for x in range(x0, x0+8*len(text))
                    for i in [((top+(y*height+lh-1)//lh)*w+left+(x*width+lw-1)//lw)*3]) == expected


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-native-desktop-', dir='/tmp') as tmp, ThreadPoolExecutor(2) as pool:
        cases = [pool.submit(check, Path(tmp)/name, args.bin_dir.resolve(), name == 'virtio')
                 for name in ('virtio', 'gop')]
        cases.append(pool.submit(check, Path(tmp)/'low', args.bin_dir.resolve(), False, True))
        for case in cases:
            case.result()
