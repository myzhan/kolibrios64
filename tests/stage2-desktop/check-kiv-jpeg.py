#!/usr/bin/env python3
"""Check KIV raster decoding and zSea's shared JPEG path."""

import argparse
from io import BytesIO
from pathlib import Path
import runpy
import struct
import tempfile

from PIL import Image

from fixture_manifest import fixture_manifest

DESKTOP = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
ROOT = DESKTOP['ROOT']
PALETTE = ((222, 31, 48), (19, 199, 72), (37, 65, 231), (225, 214, 193))
FILES = ('/JPEG/A.JPG', '/JPEG/B.JPEG', '/JPEG/C.JPE', '/JPEG/D.JPG')
TIFF_FILES = ('/TIFF/A.TIF', '/TIFF/B.TIFF', '/TIFF/C.TIF', '/TIFF/D.TIFF')
POINTS = ((425, 305), (575, 305), (425, 452), (575, 452))
SAMPLES = ((20, 20), (100, 20), (20, 100), (100, 100))
XBM_WIDTH, XBM_HEIGHT = 19, 9
SPECTRUM_SAMPLES = ((0, 0), (1, 0), (8, 7), (16, 65), (31, 130), (255, 191))


def xbm_bit(x, y, phase):
    return (x + 2*y + phase) % 5 < 2


def xbm(word_bits, phase):
    words = [hex(sum(xbm_bit(x + bit, y, phase) << bit
                     for bit in range(min(word_bits, XBM_WIDTH - x))))
             for y in range(XBM_HEIGHT) for x in range(0, XBM_WIDTH, word_bits)]
    header = (f'/* XBM */\n#define sample_width {XBM_WIDTH}\n'
              f'#define sample_height {XBM_HEIGHT}\n')
    kind = 'unsigned char' if word_bits == 8 else 'short'
    return (header + f'static {kind} sample_bits[] = {{\n'
            + ', '.join(words) + ',\n};\n').encode()

def spectrum_attr(column, row, flashing):
    ink = (row + column + 2 + flashing) % 8
    paper = (ink + 1) % 8
    return ink | (paper << 3) | ((row & 1) << 6) | (0x80 if flashing and column % 2 == 0 else 0)


def spectrum_dump(flashing):
    bitmap = bytearray(6144)
    for row in range(192):
        address = ((row & 0xc0) << 5) | ((row & 7) << 8) | ((row & 0x38) << 2)
        for column in range(32):
            bitmap[address + column] = 0x55 if (row + column) % 2 else 0xaa
    attributes = bytes(spectrum_attr(column, row, flashing) for row in range(24) for column in range(32))
    return (bytes(range(17)) if flashing else b'') + bytes(bitmap) + attributes


def spectrum_pixel(x, y, flashing=False, inverted=False):
    attr = spectrum_attr(x // 8, y // 8, flashing)
    ink = (x + y + x // 8) % 2 == 0
    if inverted and attr & 0x80:
        ink = not ink
    index = (attr if ink else attr >> 3) & 7
    intensity = 255 if attr & 0x40 else 176
    return tuple(intensity if index & channel else 0 for channel in (2, 4, 1))



def jpeg(image, **options):
    output = BytesIO()
    image.save(output, 'JPEG', quality=93, **options)
    return output.getvalue()


def fixtures():
    color = Image.new('RGB', (128, 128))
    for index, value in enumerate(PALETTE):
        x, y = 64 * (index % 2), 64 * (index // 2)
        color.paste(value, (x, y, x + 64, y + 64))
    baseline = jpeg(color, subsampling=2)
    # Two legal comment markers put legitimate data beyond the file-read chunk.
    for length in (64000, 2048):
        baseline = baseline[:2] + b'\xff\xfe' + struct.pack('>H', length + 2) + bytes(length) + baseline[2:]
    progressive = jpeg(color.transpose(Image.Transpose.FLIP_LEFT_RIGHT), progressive=True)
    cmyk = jpeg(Image.new('CMYK', (128, 128), (18, 93, 221, 54)))
    gray = Image.new('L', (128, 128))
    for index, value in enumerate((48, 105, 175, 221)):
        x, y = 64 * (index % 2), 64 * (index // 2)
        gray.paste(value, (x, y, x + 64, y + 64))
    records = dict(zip(FILES, (baseline, progressive, cmyk, jpeg(gray))))
    bilevel = Image.new('1', (128, 128))
    for y in range(bilevel.height):
        bilevel.paste(255, (40 * (y // 32 % 3), y, 128, y + 1))
    for path, image, compression in zip(
            TIFF_FILES, (color, color.transpose(Image.Transpose.FLIP_LEFT_RIGHT), gray, bilevel),
            ('raw', 'packbits', 'tiff_lzw', 'tiff_ccitt')):
        output = BytesIO()
        tags = {317: 2} if compression == 'tiff_lzw' else {}
        if compression == 'tiff_ccitt':
            tags = {266: 2, 262: 0}
        strip_size = 512 if compression == 'tiff_ccitt' else 2048
        image.save(output, 'TIFF', compression=compression, strip_size=strip_size, tiffinfo=tags)
        records[path] = output.getvalue()
    return records


def prepare(disk):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    records = fixtures()
    records['/SHORT.JPG'] = records[FILES[1]][:-15]
    records['/XBM/A.XBM'] = xbm(8, 0)
    records['/XBM/B.XBM'] = xbm(16, 1)
    records['/BROKEN.XBM'] = xbm(8, 0)[:-16]
    records['/SPECTRUM/A.Z80'] = spectrum_dump(False)
    records['/SPECTRUM/B.Z80'] = spectrum_dump(True)
    records['/BAD.Z80'] = spectrum_dump(False)[:-1]
    records['/INVALID.JPG'] = b'\xff\xd8\xff\xc0\x00\x02\xff\xd9'
    bad = bytearray(records[TIFF_FILES[0]])
    bad[4:8] = b'\xff' * 4
    records['/BROKEN.TIF'] = bad
    bad = bytearray(records[TIFF_FILES[-1]])
    with Image.open(BytesIO(bad)) as encoded:
        start, length = encoded.tag_v2[273][0], encoded.tag_v2[279][0]
    bad[start:start + length] = bytes(length)
    records['/BADFAX.TIF'] = bad
    with tempfile.TemporaryDirectory() as folder:
        for index, (name, contents) in enumerate(records.items()):
            source = Path(folder) / str(index)
            source.write_bytes(contents)
            manifest[name] = source
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def check(art):
    ui = DESKTOP['Desktop'](art)
    ui.click(32, 754)
    ui.click(100, 410)
    ui.click(300, 570)

    def open_path(path, prompt=False):
        if not prompt:
            ui.key('f3')
        special = {'/': 'slash', '.': 'dot'}
        for char in path.lower():
            ui.key(special.get(char, char))
        ui.key('ret')
        ui.move(960, 640)

    def matches(frame, expected):
        actual = DESKTOP['pixels'](frame, POINTS)
        return all(abs(a - e) <= 3 for pixel, target in zip(actual, expected)
                   for a, e in zip(pixel, target))

    def show(name):
        with Image.open(BytesIO(records[name])) as encoded:
            image = encoded.convert('RGB')
            expected = tuple(image.getpixel(point) for point in SAMPLES)
        ui.wait(name, lambda frame: matches(frame, expected))
        return expected

    records = fixtures()
    open_path(FILES[0], prompt=True)
    show(FILES[0])
    ui.key('right')
    show(FILES[1])
    open_path(FILES[2])
    show(FILES[2])
    open_path(FILES[3])
    last = show(FILES[3])
    error = DESKTOP['runtime']['glyph_line']('Could not open', bytes.fromhex('acbccd'),
                                            bytes.fromhex('182532'))

    def rejected(frame):
        return matches(frame, last) and b''.join(
            frame[(y * 1024 + 208) * 3:(y * 1024 + 320) * 3]
            for y in range(525, 541)) == error

    for name in ('/INVALID.JPG', '/SHORT.JPG'):
        open_path(name)
        ui.wait(name + ' preserves the open image', rejected)
    open_path(TIFF_FILES[0])
    show(TIFF_FILES[0])
    ui.key('right')
    show(TIFF_FILES[1])
    ui.key('right')
    show(TIFF_FILES[2])
    ui.key('right')
    last = show(TIFF_FILES[3])
    open_path('/BADFAX.TIF')
    ui.wait('invalid CCITT run preserves the open image', rejected)
    open_path('/BROKEN.TIF')
    ui.wait('invalid TIFF IFD preserves the open image', rejected)
    open_path('/XBM/A.XBM')
    ui.key('f')
    xbm_points = tuple((502 + x, 379 + y) for y in range(XBM_HEIGHT) for x in range(XBM_WIDTH))

    def xbm_frame(frame, phase):
        expected = tuple((0, 0, 0) if xbm_bit(x, y, phase) else (255, 255, 255)
                         for y in range(XBM_HEIGHT) for x in range(XBM_WIDTH))
        return DESKTOP['pixels'](frame, xbm_points) == expected

    ui.wait('X11 XBM', lambda frame: xbm_frame(frame, 0))
    ui.key('pgdn')
    ui.wait('X10 XBM with row padding', lambda frame: xbm_frame(frame, 1))
    open_path('/BROKEN.XBM')
    ui.wait('truncated XBM preserves the complete raster',
            lambda frame: xbm_frame(frame, 1) and b''.join(
                frame[(y*1024+208)*3:(y*1024+320)*3] for y in range(525, 541)) == error)
    open_path('/SPECTRUM/A.Z80')
    points = tuple((384 + x, 288 + y) for x, y in SPECTRUM_SAMPLES)

    def screen_matches(frame, flashing=False, inverted=False):
        return DESKTOP['pixels'](frame, points) == tuple(
            spectrum_pixel(x, y, flashing, inverted) for x, y in SPECTRUM_SAMPLES)

    ui.wait('ZX Spectrum raw bitmap and BRIGHT', screen_matches)
    ui.key('pgdn')
    ui.wait('ZX Spectrum prefixed image FLASH phase A', lambda f: screen_matches(f, True, False))
    ui.wait('ZX Spectrum prefixed image FLASH phase B', lambda f: screen_matches(f, True, True))
    open_path('/BAD.Z80')
    ui.wait('wrong-sized ZX Spectrum file preserves the open screen',
            lambda frame: (screen_matches(frame, True, False) or screen_matches(frame, True, True))
            and b''.join(frame[(y*1024+208)*3:(y*1024+320)*3] for y in range(525, 541)) == error)
    ui.key('esc')

    ui.click(32, 754)
    ui.click(100, 414)
    ui.click(300, 597)
    open_path(FILES[1], prompt=True)
    show(FILES[1])
    print('PASS: JPEG, TIFF with raw/PackBits/LZW/CCITT 1D, XBM, ZX Spectrum, and malformed-file rollback')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('path', type=Path)
    parser.add_argument('--prepare', action='store_true')
    args = parser.parse_args()
    if args.prepare:
        prepare(args.path)
    else:
        check(args.path)
