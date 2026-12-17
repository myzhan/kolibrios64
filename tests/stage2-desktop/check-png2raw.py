#!/usr/bin/env python3
"""Validate the native zSea PNG plugin byte-for-byte against independent RAW fixtures."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile
import zlib

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
Fat32 = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']
terminal_text = runpy.run_path(str(HERE / 'check-whois.py'))['terminal_text']


def chunk(tag, data):
    return struct.pack('>I', len(data)) + tag + data + struct.pack('>I', zlib.crc32(tag + data))


def png(w, h, depth, mode, data, extra=b'', adam7=False):
    header = struct.pack('>IIBBBBB', w, h, depth, mode, 0, 0, adam7)
    return (bytes.fromhex('89504e470d0a1a0a') + chunk(b'IHDR', header) + extra +
            chunk(b'IDAT', zlib.compress(data)) + chunk(b'IEND', b''))


def raw(w, h, depth, channels, data, palette=b''):
    header = struct.pack('<4sIIIHH6I', b'RAW ', w, h, depth * channels, depth, channels,
                         44 if palette else 0, len(palette), 44 + len(palette), len(data), 0, 0)
    return header + palette + data


def fixtures():
    # Sub filter on RGBA8, two pixels with distinct alpha.
    yield png(2, 1, 8, 6, bytes(range(1, 10))), raw(2, 1, 8, 4, bytes([4, 3, 2, 5, 12, 10, 8, 14]))
    yield png(1, 1, 16, 6, bytes(range(9))), raw(1, 1, 16, 4, bytes([6, 5, 4, 3, 2, 1, 8, 7]))
    # Four indexed colors, three nonempty Adam7 passes on a 2x2 image.
    palette = bytes(range(12))
    entries = b''.join(palette[i:i+3][::-1] + bytes(1) for i in range(0, 12, 3))
    yield (png(2, 2, 2, 3, bytes([0, 0, 0, 64, 0, 176]), chunk(b'PLTE', palette), True),
           raw(2, 2, 2, 1, bytes([16, 176]), entries))
    ramp = b''.join(bytes([x, x, x, 0]) for x in range(256))
    yield png(1, 1, 16, 4, bytes(range(5))), raw(1, 1, 16, 2, bytes([2, 1, 4, 3]), ramp)
    yield png(1, 1, 8, 2, bytes(range(4))), raw(1, 1, 8, 3, bytes([3, 2, 1]))


def check(work, bin_dir, fmt="PNG", sources=fixtures):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk, serial = work / 'desktop.img', work / 'serial.log'
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', f'/PROGRAMS/{fmt}2RAW.BIN', f'/LIB/CNV_{fmt}.K64')
    manifest = {p: files[p] for p in paths}
    cases = list(sources())
    for i, (src, _) in enumerate(cases):
        manifest[f'/P{i}'] = path = work / f'p{i}.{fmt}'
        path.write_bytes(src)
    manifest['/BAD'] = bad = work / f'bad.{fmt}'
    bad.write_bytes(cases[0][0][:-1])
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    with HW['machine'](work, bin_dir, serial=f'file:{serial}', memory=256,
                       devices=('virtio-blk-pci,drive=desktop',), drives=(drive,)):
        ui = Desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        ui.click(32, 754)
        ui.click(100, 699)
        args = ''.join(f' /p{i} /r{i}' for i in range(len(cases)))
        for ch in fmt.lower() + '2raw' + args + ' /bad /r0 /r1 /r0':
            ui.key({' ': 'spc', '/': 'slash'}.get(ch, ch))
        ui.key('ret')
        for text in (f'Converted {fmt} to RAW', f'Invalid {fmt} or insufficient memory', '[Program exited] Status 1'):
            ui.wait(text, terminal_text(text))
    fs = Fat32(disk.read_bytes())
    for i, (_, expected) in enumerate(cases):
        actual = fs.read(f'/R{i}')
        assert actual == expected, (i, actual[:64], expected[:64])
    print(f'PASS CNV_{fmt}.K64 and {fmt}2RAW, {len(cases)} RAW fixtures and invalid input')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-png2raw-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
