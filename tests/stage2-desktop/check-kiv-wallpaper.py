#!/usr/bin/env python3
"""Verify native KIV wall modes against the original 1920x1080 indexed PNG."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
SETUP = runpy.run_path(str(HERE/'check-setup.py'))
ROOT = SETUP['ROOT']
decode = runpy.run_path(str(ROOT/'tools/gen-wallpaper.py'))['decode_source']
pixels = SETUP['DESKTOP']['pixels']
points = [(x, y) for x in range(305, 820, 7) for y in range(95, 720, 9)]


def launch(ui, mode):
    ui.key('meta_l-r')
    ui.wait('Run', lambda f: SETUP['MATCH'](f, 214, 252, 'Open a program',
                                            bytes.fromhex('ade8f4'), bytes.fromhex('182532')))
    for c in 'kiv ' + chr(92) + mode + ' /sys/home.png':
        ui.key({' ': 'spc', '/': 'slash', '.': 'dot', chr(92): 'backslash'}.get(c, c))
    ui.key('ret')
    ui.move(850, 400)


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    original = ROOT / manifest['/SYS/HOME.PNG']
    assert original.read_bytes() == (HERE/'fixtures/wallpaper-source.png').read_bytes()
    palette, rows = decode(original)
    colors = [bytes((*rgb[::-1], 0)) for rgb in palette]
    cache = work/'cache.bin'
    # Off-by-one errors in reverse in-place expansion show at the seams.
    def seed(x, y):
        return (x % 256, y % 256, (x+y) % 256)
    raster = b''.join(bytes((*seed(x, y)[::-1], 0)) for y in range(357) for x in range(701))
    cache.write_bytes(struct.pack('<4sHHI', b'KBG1', 701, 357, 1) + raster)
    tiled = tuple(seed(x % 701, y % 357) for x, y in points)
    manifest['/K64BG.BIN'] = cache
    # Persisting a 1024x768 BGRA frame needs another 3 MiB beside the
    # desktop applications and the previous cache during replacement.
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](size_mib=40, manifest=manifest,
        writable_paths=('/K64BG.BIN', '/SETTINGS/SYSTEM.INI'))[0])
    with SETUP['machine'](work/'set', bin_dir, disk) as ui:
        ui.move(850, 400)
        ui.wait('seed cache', lambda f: pixels(f, points) == tiled)
        for mode, action in [('t', 1), ('s', 3)]:
            xs = [x if mode == 't' else x*1920//1024 for x in range(1024)]
            ys = [y if mode == 't' else y*1080//768 for y in range(768)]
            expected = tuple(palette[rows[ys[y]][xs[x]]] for x, y in points)
            assert len(set(expected)) > 1
            launch(ui, mode)
            ui.wait('full-size '+mode, lambda f: pixels(f, points) == expected, timeout=90)
            volume = SETUP['FAT'](disk.read_bytes(), long_names=True)
            raw = volume.read('/K64BG.BIN')
            assert raw[:12] == struct.pack('<4sHHI', b'KBG1', 1024, 768, action), raw[:12]
            assert raw[12:] == b''.join(colors[rows[y][x]] for y in ys for x in xs)
            assert (b'bg_param=\\'+mode.upper().encode()+b'__/sys/home.png') in volume.read('/SETTINGS/SYSTEM.INI')
            print('PASS KIV', mode, 'full cached frame and INI')
    # Restore from the native cache alone, without reloading the image.
    cache.write_bytes(raw)
    disk.write_bytes(builder['build_image'](size_mib=40, manifest=manifest)[0])
    with SETUP['machine'](work/'restore', bin_dir, disk) as ui:
        ui.move(850, 400)
        ui.wait('full frame restore', lambda f: pixels(f, points) == expected)
    print('PASS full-size background cache restore')

    cache.write_bytes(struct.pack('<4sHHI', b'KBG1', 701, 357, 3) + raster)
    disk.write_bytes(builder['build_image'](size_mib=40, manifest=manifest)[0])
    stretched = tuple(seed(x*701//1024, y*357//768) for x, y in points)
    with SETUP['machine'](work/'stretch', bin_dir, disk) as ui:
        ui.move(850, 400)
        ui.wait('non-integral stretch', lambda f: pixels(f, points) == stretched)
    print('PASS non-integral tile and stretch')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-kiv-wall.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
