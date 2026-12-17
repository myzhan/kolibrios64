#!/usr/bin/env python3
"""Verify large native client storage, clipping, remapping and process exit."""

import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile
import time
import zlib


HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
DEMO = runpy.run_path(str(HERE / 'demo-session.py'))
RED = bytes.fromhex('b02820')
BLUE = bytes.fromhex('1d58b2')
GREEN = bytes.fromhex('228c49')
AMBER = bytes.fromhex('a27616')


def check(art, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', str(ROOT.parent / 'fasm2'))).resolve()
    assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    probe = art / 'lprobe.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'",
                    str(HERE / 'large-window-probe.asm'), str(probe)],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = builder['load_manifest'](ROOT / 'user/desktop-manifest.json')
    manifest['/PROGRAMS/LPROBE.BIN'] = probe
    png = runpy.run_path(str(HERE / 'check-kiv-png.py'))['png']
    image = art / 'quad.png'
    image.write_bytes(png(2, 2, 8, 2, [zlib.compress(b'\0'+RED+BLUE+b'\0'+GREEN+AMBER)]))
    manifest['/QUAD.PNG'] = image
    avi = art / 'raw.avi'
    avi.write_bytes(runpy.run_path(str(HERE / 'check-fplay.py'))['make_avi']())
    manifest['/RAW.AVI'] = avi
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    guest = art / 'guest'
    serial = guest / 'serial.log'
    with HW['machine'](guest, bin_dir, disk, serial=f'file:{serial}', cpus=2, memory=256):
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        ui = DEMO['Desktop'](guest)
        ui.click(854, 160)
        ui.click(854, 160)
        special = {' ': 'spc', '/': 'slash', '.': 'dot'}
        for char in 'run /programs/lprobe.bin':
            ui.key(special.get(char, char))
        ui.key('ret')
        glyphs = [HW['glyph_line'](f'Exit status: {code}', b'\xe9\xed\xf2', b'\x10\x17\x1f')
                  for code in range(9)]

        def exit_status(frame):
            for row in range(17):
                line = HW['crop'](frame, 204, 234 + row * 16, 14 * 8, 16)
                if line in glyphs:
                    code = glyphs.index(line)
                    if code:
                        raise ValueError(f'large window probe failed at stage {code}')
                    return True
            return False

        def samples(frame, logical, points):
            width, height, rgb = HW['runtime']['parse_ppm'](frame, qemu_row_padding=True)
            lw, lh = logical
            w, h = min(width, height*lw//lh), min(height, width*lh//lw)
            left, top = (width-w)//2, (height-h)//2
            for x, y, color in points:
                px = left + (x*w+lw-1)//lw
                py = top + (y*h+lh-1)//lh
                i = (py*width+px)*3
                if rgb[i:i+3] != color:
                    return False
            return True

        # The client starts at (60,68) with its 24-pixel title. Its final
        # column and row both lie outside the original 1024x768 canvas.
        large = (1920, 1080)
        wide = [(60, 68, BLUE), (1859, 75, BLUE), (1859, 76, GREEN),
                (1859, 1019, GREEN), (60, 1020, RED), (1859, 1027, RED),
                (1083, 783, AMBER)]
        wait = HW['wait_frame']
        wait(guest, 'large-client', lambda f: samples(f, large, wide))
        ui.key('n')
        # The backing is now clipped at (0,24). Check the last visible
        # pixel directly above the taskbar and the original source stride.
        wait(guest, 'clipped', lambda f: samples(f, (1024, 768),
             [(0, 24, BLUE), (1023, 31, BLUE), (1023, 739, AMBER), (120, 26, BLUE)])
             and not samples(f, (1024, 768), [(120, 24, BLUE)]))
        ui.key('n')
        wait(guest, 'expanded', lambda f: samples(f, large, wide))
        ui.key('n')
        wait(guest, 'reallocated', lambda f: samples(f, large,
             [(1859, 75, bytes.fromhex('8c24de')), (1859, 1019, bytes(3)),
              (1859, 1027, bytes(3)), (1083, 783, bytes(3))]))
        ui.key('n')
        wait(guest, 'exit', exit_status)

        def run(command):
            ui.key('meta_l-r')
            time.sleep(.5)
            for ch in command:
                ui.key(special.get(ch, ch))
            ui.key('ret')
            time.sleep(.6)

        # Neither the screen pitch nor the final batch is a full power of two.
        logical = (1367, 793)
        run('cropflat logical xs1367 ys793')
        for viewer in ('kiv', 'zsea'):
            run(viewer+' /quad.png')
            for flip in (False, True):
                if flip:
                    ui.key('v')
                ui.key('f11')
                colors = (GREEN, AMBER, RED, BLUE) if flip else (RED, BLUE, GREEN, AMBER)
                points = [(287, 0), (1079, 0), (287, 792), (1079, 792)]
                expected = [(x, y, c) for (x, y), c in zip(points, colors)]
                expected.extend([(286, 350, bytes(3)), (1080, 350, bytes(3))])
                wait(guest, f'{viewer}-full-{flip}', lambda f: samples(f, logical, expected))
                ui.key('esc')
                wait(guest, f'{viewer}-restored-{flip}', lambda f: not samples(f, logical, expected))
            ui.key('esc')
        run('fplay /raw.avi')
        ui.key('ret')
        # The final AVI frame is solid blue. At 65:48 the fitted image is
        # 1073 pixels wide with 147 black pixels on each side.
        expected = [(146, 400, bytes(3)), (147, 0, bytes.fromhex('0000ff')),
                    (1219, 792, bytes.fromhex('0000ff')), (1220, 400, bytes(3))]
        wait(guest, 'video-full', lambda f: samples(f, logical, expected))
        ui.key('esc')
        wait(guest, 'video-restored', lambda f: not samples(f, logical, expected))
    print('PASS: KIV and zSea forward/reverse PNG, Fplay native stripes at 1367x793')
    print('PASS: 1800x960 client, packed BLIT edges, invalid resize, clip, restore and release')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-large-window.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
