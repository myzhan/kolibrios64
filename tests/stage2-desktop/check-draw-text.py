#!/usr/bin/env python3
"""Verify native text and number drawing against the displayed pixels."""
import argparse
import hashlib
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
FAT = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))


def fixture(edges):
    fonts = ROOT / 'user/charsets/fonts'
    small = (fonts / 'cp866-6x9.raw').read_bytes()
    tall = (fonts / 'Unicode-8x16.raw').read_bytes()
    canvas = [0x294689] * (320 * 200)
    memory = [0x37268943] * (96 * 28)

    def text(x, y, codes, ink, font, scale=1, background=None, redirect=False):
        target, width = (memory, 96) if redirect else (canvas, 320)
        glyph_w, glyph_h = (6, 9) if font is small else (8, 16)
        for code in codes:
            for j in range(glyph_h * scale):
                bits = font[code * glyph_h + j // scale]
                for i in range(glyph_w * scale):
                    if not (0 <= x+i < width and 0 <= y+j < len(target)//width):
                        continue
                    idx = (y+j)*width + x+i
                    if bits & (1 << (i // scale)):
                        target[idx] = ink | (0xff000000 if redirect else 0)
                    elif background is not None:
                        target[idx] = background
            x += glyph_w * scale

    text(2, 2, 'HiЖ!'.encode('cp866'), 0xabcdef, small)
    text(8, 16, map(ord, 'ЖСё'), 0x123456, tall, background=0xddeeff)
    text(12, 33, map(ord, 'AéЖ\0'), 0xac34ef, tall)
    # The leftmost three columns of the stock 2x Жя5 sample are clipped.
    for y in range(32):
        for x in range(45):
            pos = ((y+60)*384 + x+251)*4
            ink = edges[pos:pos+4] == bytes.fromhex('1c4be3ff')
            canvas[(y+52)*320+x] = 0x786f43 if ink else 0x052311
    text(300, 178, b'H', 0x675522, small, scale=8)
    text(90, 3, b'45678', 0xfce578, small)
    text(90, 18, str(2**64 - 1).encode(), 0x785634, tall)
    text(90, 38, b'1A7B', 0x874534, small, background=0x487623)
    text(90, 54, b'000010011', 0xaabbcc, tall)
    text(90, 79, b'0', 0x234567, small)
    text(3, 98, map(ord, 'AЖ'), 0xdd55cc, tall)
    text(0, -2, map(ord, 'AéЖ'), 0xaabbcc, tall, redirect=True)
    text(43, 15, b'000123', 0x76aadb, small, redirect=True)
    return (b''.join(i.to_bytes(3, 'big') for i in canvas),
            struct.pack('<II' + str(len(memory)) + 'I', 96, 28, *memory))


def check(work, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work / 'draw-text.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'draw-text-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk = work / 'test.img'
    disk.write_bytes(builder['build_image'](manifest={'/PROGRAMS/RUN.BIN': probe})[0])
    guest = work / 'guest'
    serial = guest / 'serial.log'
    drive = f'if=none,id=desktop,format=raw,file={disk}'

    def done(_):
        try:
            status = FAT['Fat32'](disk.read_bytes()).read('/RESULT.TXT')
        except FAT['Fat32Error']:
            return False
        if status[:1] != b'0':
            raise ValueError(f'text stage {status[:1]!r} failed with {struct.unpack_from("<q", status, 8)[0]}')
        return True

    with HW['machine'](guest, bin_dir, serial=f'file:{serial}', cpus=2, drives=(drive,),
                       devices=('virtio-blk-pci,drive=desktop',)):
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        Desktop(guest).key('meta_l-r')
        HW['wait_frame'](guest, 'draw-text-status', done)
        edges = FAT['Fat32'](disk.read_bytes()).read('/EDGES.BIN')
        expected, memory = fixture(edges)
        HW['wait_frame'](guest, 'draw-text-pixels',
                         lambda frame: HW['crop'](frame, 110, 134, 320, 200) == expected)
    volume = FAT['Fat32'](disk.read_bytes())
    assert volume.read('/MEM.BIN') == memory
    # Captured from the stock 32-bit gui/font.inc drawChar in QEMU.
    # Same glyphs, 384x384 BGRX buffer, 0x37268943 background, 0xffe34b1c
    # ink and 1536-byte pitch as draw-text-probe.asm. Includes both
    # smoothing modes and scaled diagonal wedges at every integer zoom.
    expected_edges = '4855fa23fc0148b8627a038f78ec929496f9c42abe4a7218527e6258f6e7d52e'
    assert hashlib.sha256(volume.read('/EDGES.BIN')).hexdigest() == expected_edges
    print('PASS: native 4/47 fonts, scaling, clipping, user buffer, number formats and bounds')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-draw-text.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve())
