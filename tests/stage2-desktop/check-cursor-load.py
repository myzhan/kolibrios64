#!/usr/bin/env python3
"""Compare native 37.4 cursors against the original arrow and synthetic DIBs."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
BG = bytes.fromhex('223344')


def fixture(depth, zero=False):
    # Deliberately asymmetric rows, mask and hotspot. Keep the source
    # colors distinct across formats to detect a missed cursor switch.
    palette = bytes.fromhex('33669900') + bytes((depth, 160, 255, 0))
    indexed = depth <= 8
    colors = palette if indexed else b''
    pixels, mask, expected = bytearray(), bytearray(), bytearray()
    for y in reversed(range(32)):
        line, bits, pattern = bytearray(), 0, 0
        for x in range(32):
            hide = (x + 3*y) % 7 == 0
            bits = bits * 2 + hide
            index = int(x < y or x == 19)
            color = palette[4*index:4*index+3]
            if indexed:
                pattern = (pattern << depth) | index
            else:
                pixels.extend(color)
                if depth == 32:
                    pixels.append(0 if zero or x == 15 else 255)
                    hide |= not zero and x == 15
            line.extend(BG if hide else color[::-1])
        if indexed:
            pixels.extend(pattern.to_bytes(depth * 4, 'big'))
        mask.extend(bits.to_bytes(4, 'big'))
        expected[:0] = line
    dib = struct.pack('<IiiHHIIiiII', 40, 32, 64, 1, depth, 0, len(pixels), 0, 0, len(colors)//4, 0)
    resource = dib + colors + pixels + mask
    cur = struct.pack('<HHHBBBBHHII', 0, 2, 1, 32, 32, 0, 0, 7, 13, len(resource), 22)
    return cur + resource, (7, 13, expected)


def arrow():
    raw = (ROOT / 'kernel/desktop/assets/arrow.cur').read_bytes()
    # The stock resource is a 4bpp, 16-color, bottom-up DIB.
    pixels = bytearray()
    for y in reversed(range(32)):
        for x in range(32):
            pair = raw[126 + 16*y + x//2]
            index = pair & 15 if x % 2 else pair >> 4
            clear = raw[638 + 4*y + x//8] & (128 >> (x % 8))
            pixels.extend(BG if clear else raw[62+4*index:65+4*index][::-1])
    return 0, 0, pixels


def check(work, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work / 'cursor.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'cursor-load-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    manifest = {'/PROGRAMS/RUN.BIN': probe, '/TOOBIG.CUR': work / 'big.cur'}
    manifest['/TOOBIG.CUR'].write_bytes(bytes(16384))
    frames = {'arrow': arrow()}
    for depth in (1, 4, 8, 24, 32, 0):
        name = f'D{depth}' if depth else 'ZERO'
        cur, frames[name] = fixture(depth or 32, not depth)
        path = work / (name + '.cur')
        path.write_bytes(cur)
        manifest[f'/{name}.CUR'] = path
    disk = work / 'test.img'
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    guest = work / 'guest'
    serial = guest / 'serial.log'
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    with HW['machine'](guest, bin_dir, serial=f'file:{serial}', cpus=2, drives=(drive,),
                       devices=('virtio-blk-pci,drive=desktop',)):
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        ui = Desktop(guest)
        ui.key('meta_l-r')
        ui.move(420, 320)
        for name, (hx, hy, expected) in frames.items():
            HW['wait_frame'](guest, name, lambda f: HW['crop'](f, 420-hx, 320-hy, 32, 32) == expected)
            ui.key('n')
    print('PASS 37.4 CUR sources, bounds, hotspots, palette, AND and alpha')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-cursor-load.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve())
