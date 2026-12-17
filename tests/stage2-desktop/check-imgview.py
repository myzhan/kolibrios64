#!/usr/bin/env python3
"""Check ImageView's original toolbar, native image decoding and folder navigation."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
RED, GREEN, BLUE = bytes.fromhex('ff0000'), bytes.fromhex('00ff00'), bytes.fromhex('0000ff')
BG = bytes.fromhex('efebef')


def pixel(rgb, x=2, y=33):
    i = ((24+y)*1024+x)*3
    return rgb[i:i+3]


def fixtures():
    # 16-bit RGB555, including row padding and bottom-up storage.
    bmp = struct.pack('<2sIIIiiIHH', b'BM', 62, 0, 54, 40, 1, 2, 1, 16)
    bmp += bytes(24) + struct.pack('<II', 31, 31 << 10)
    # One RLE run per padded row. The palette follows the 0x0c marker.
    h = bytearray(128)
    h[:4] = bytes((10, 5, 1, 8))
    h[8], h[10], h[65], h[66] = 2, 1, 1, 4
    pcx = bytes(h) + bytes((196, 0, 196, 1, 12)) + GREEN + BLUE + bytes(762)
    tga = struct.pack('<BBB9xHHBB', 0, 0, 2, 1200, 2, 24, 32)
    tga += (RED[::-1]*32 + BLUE[::-1]*1168)*2
    return {'A.BMP': bmp, 'B.PCX': pcx, 'C.TXT': b'skip', 'D.TGA': tga, 'E.TGA': tga[:-1]}


def check(work, bin_dir):
    run = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
    desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk, serial = work / 'desktop.img', work / 'serial.log'
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/IMGVIEW.BIN', '/PROGRAMS/FILES.BIN')}
    for name, data in fixtures().items():
        path = work / name
        path.write_bytes(data)
        manifest['/IMG/' + name] = path
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    with HW['machine'](work, bin_dir, disk, serial=f'file:{serial}'):
        ui = desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        run(ui, 'imgview /img/b.pcx')
        ui.wait('PCX', lambda f: pixel(f) == GREEN and pixel(f, 4, 34) == BLUE and pixel(f, 5) == BG)
        ui.click(82, 38)
        ui.wait('fit', lambda f: pixel(f, 65, 66) == GREEN and pixel(f, 67, 67) == BLUE and pixel(f) == BG)
        ui.click(82, 38)
        ui.wait('native size', lambda f: pixel(f) == GREEN)
        ui.click(35, 38)
        bmp = lambda f: pixel(f) == bytes((248, 0, 0)) and pixel(f, 2, 34) == bytes((0, 0, 248))
        ui.wait('previous BMP', bmp)
        ui.click(35, 38)
        ui.wait('wrap to truncated TGA', lambda f: pixel(f) == BG and pixel(f, 3, 34) == BG)
        ui.click(35, 38)
        ui.wait('TGA', lambda f: pixel(f) == RED and pixel(f, 34) == BLUE)
        ui.key('right')
        ui.wait('scroll right', lambda f: pixel(f) == BLUE)
        ui.click(58, 38)
        ui.wait('truncated TGA', lambda f: pixel(f) == BG)
        ui.click(58, 38)
        ui.wait('wrap to BMP', bmp)
        ui.click(12, 38)
        ui.wait('Open file', lambda f: any(HW['runtime']['caption_at'](f, 'Open file', x, y)
                                            for x, y in ((200,204),(328,324))))
        ui.key('esc')
        ui.key('esc')
    print('PASS ImageView BMP, PCX, TGA, fit, pan, original toolbar, wrap and file picker')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-imgview-test-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
