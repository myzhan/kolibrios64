#!/usr/bin/env python3
"""Open, browse, rotate and export zSea's plugin-backed BMP files."""
import argparse
from io import BytesIO
from pathlib import Path
import runpy
import struct
import tempfile

from PIL import Image
from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
bitmap = runpy.run_path(str(HERE / 'check-bmp2raw.py'))
plugin = bitmap['plugin']
ROOT, HW = plugin['ROOT'], plugin['HW']
desktop = runpy.run_path(str(HERE / 'demo-session.py'))
bmp = bitmap['bmp']
RED, GREEN, BLUE, WHITE = (255, 0, 0), (0, 255, 0), (0, 0, 255), (255, 255, 255)


def fixtures():
    palette = b''.join(bytes(color[::-1]) + bytes(1) for color in (RED, GREEN, BLUE, WHITE))
    for name, depth, mode in [('a', 4, 2), ('b', 8, 1)]:
        order = (0, 1, 2, 3) if depth == 4 else (3, 2, 1, 0)
        runs = bytearray()
        for row in range(64):
            for x in range(2):
                value = order[(row < 32)*2+x]
                runs.extend([32, value*17 if depth == 4 else value])
            runs.extend([0, 0])
        runs.extend([0, 1])
        yield name, bmp(64, 64, depth, bytes(runs), mode, palette)
    values = (0x001f, 0xf800, 0xffff, 0x07e0)
    row = lambda x: struct.pack('<H', values[x])*32
    yield 'c', bmp(64, -64, 16, ((row(0)+row(1))*32+(row(2)+row(3))*32),
                   3, masks=(0xf800, 0x07e0, 0x001f))
    yield 'd', bmp(64, 64, 16, struct.pack('<H', 0x7c00)*4096)
    yield 'e', bmp(64, 64, 32, bytes([7, 0, 255, 0])*4096,
                   3, masks=(0xff000000, 0xff0000, 0xff00))
    yield 'f', bmp(64, 64, 24, bytes([255, 0, 0])*4096)
    yield 'g', bmp(64, 64, 8, bytes([65, 2, 0, 1]), 1, palette)


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk, serial = work / 'desktop.img', work / 'serial.log'
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/ZSEA.BIN', '/LIB/CNV_BMP.K64')
    manifest = {p: files[p] for p in paths}
    for name, image in fixtures():
        manifest[f'/P/{name.upper()}.BMP'] = path = work / f'{name}.bmp'
        path.write_bytes(image)
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    with HW['machine'](work, bin_dir, serial=f'file:{serial}', memory=256,
                       devices=('virtio-blk-pci,drive=desktop',), drives=(drive,)):
        ui = plugin['Desktop'](work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())

        def submit(path):
            for ch in path:
                ui.key({' ': 'spc', '/': 'slash', '.': 'dot'}.get(ch, ch))
            ui.key('ret')
            ui.move(960, 640)

        origins = [(192, 224), (320, 344), (320, 340)]

        def pixels(label, expected):
            def visible(rgb):
                for x, y in origins:
                    points = [(x+u, y+v) for v in (110, 210) for u in (270, 370)]
                    if desktop['pixels'](rgb, points) == expected:
                        origins[:] = [(x, y)]
                        return True
                return False
            ui.wait(label, visible)

        def hint(text):
            glyphs = HW['runtime']['glyph_line'](text, bytes.fromhex('acbccd'), bytes.fromhex('182532'))
            x, y = origins[0]
            at = ((y+301)*1024+x+16)*3
            n = len(text)*24
            ui.wait(text, lambda rgb: all(rgb[at+3072*i:at+3072*i+n] == glyphs[n*i:n*(i+1)]
                                          for i in range(16)))

        ui.click(32, 754)
        ui.click(100, 699)
        submit('zsea /p/a.bmp')
        pixels('RLE4 bottom-up quadrants', (RED, GREEN, BLUE, WHITE))
        ui.key('pgdn')
        pixels('RLE8 browser', (WHITE, BLUE, GREEN, RED))
        ui.key('pgdn')
        pixels('top-down RGB565', (BLUE, RED, WHITE, GREEN))
        ui.key('f3')
        submit('/p/g.bmp')
        hint('Could not open this image.')
        pixels('corrupt RLE preserves current bitmap', (BLUE, RED, WHITE, GREEN))
        ui.key('r')
        pixels('clockwise turn of decoded raster', (WHITE, BLUE, GREEN, RED))
        ui.key('f2')
        submit('/out.png')
        hint('Image saved.')
        for name, color in [('d', RED), ('e', GREEN), ('f', BLUE)]:
            ui.key('f3')
            submit(f'/p/{name}.bmp')
            pixels(f'{name}.bmp', (color,)*4)
    fs = plugin['Fat32'](disk.read_bytes())
    image = Image.open(BytesIO(fs.read('/OUT.PNG'))).convert('RGB')
    assert image.size == (64, 64)
    for y in range(64):
        for x in range(64):
            assert image.getpixel((x, y)) == (WHITE, BLUE, GREEN, RED)[2*(y//32)+x//32]
    print('PASS zSea CNV_BMP, RLE4/RLE8, RGB555/565, bitfields, browse, rollback, rotation and PNG export')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-zsea-bmp-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
