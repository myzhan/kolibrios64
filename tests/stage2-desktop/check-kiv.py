#!/usr/bin/env python3
"""Check native KIV decoding, directory navigation, panning and wallpaper."""

import argparse
from itertools import groupby
from pathlib import Path
import runpy
import struct
import tempfile
import time

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
runtime = runpy.run_path(str(HERE / 'check-runtime.py'))
monitor = runtime['monitor']
glyphs = runtime['glyph_line']
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
model = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))

RED = bytes.fromhex('ff0000')
GREEN = bytes.fromhex('00ff00')
BLUE = bytes.fromhex('0000ff')
WHITE = bytes.fromhex('ffffff')
BLACK = bytes(3)
ACCENT = bytes.fromhex('ade8f4')
BACK = bytes.fromhex('182532')


def bmp24(rows):
    height = len(rows)
    width = len(rows[0])
    payload = b''.join(b''.join(pixel[::-1] for pixel in row) + bytes((-width * 3) % 4)
                       for row in reversed(rows))
    return (struct.pack('<2sIHHI', b'BM', 54 + len(payload), 0, 0, 54)
            + struct.pack('<IiiHHIIiiII', 40, width, height, 1, 24, 0, len(payload), 0, 0, 0, 0)
            + payload)


def tga(kind, depth, payload, *, width=2, height=2, origin=0x20, identifier=b'',
        first=0, count=0, palette_depth=0, palette=b''):
    header = struct.pack('<BBBHHBHHHHBB', len(identifier), bool(count), kind, first, count,
                         palette_depth, 0, 0, width, height, depth, origin)
    return header + identifier + palette + payload


def tga_records():
    bgr = lambda *colors: b''.join(color[::-1] for color in colors)
    packed = struct.pack('<4H', 0x7c00, 0x03e0, 0x001f, (9 << 10) | (20 << 5) | 3)
    cross = b'\x02' + bgr(WHITE, BLUE, GREEN) + b'\x00' + bgr(RED)
    samples = bgr(RED) * 32 + bgr(GREEN) * 32
    samples = samples * 32 + (bgr(BLUE) * 32 + bgr(WHITE) * 32) * 32
    buffered = b''.join(b'\x7f' + samples[pos:pos + 384]
                        for pos in range(0, len(samples), 384))
    return {
        '/TGA/A.TGA': tga(2, 15, packed, identifier=b'plain BGR555'),
        '/TGA/B.TGA': tga(10, 24, cross, origin=0x10),
        '/TGA/C.TGA': tga(9, 16, b'\x82' + struct.pack('<H', 511)
                         + b'\x00' + struct.pack('<H', 512),
                         first=511, count=2, palette_depth=24, palette=bgr(RED, BLUE)),
        '/TGA/D.TGA': tga(3, 16, bytes([255, 0, 255, 128, 128, 255, 255, 255]), origin=0x28),
        '/TGA/E.TGA': tga(10, 24, buffered, width=64, height=64),
        '/BAD.TGA': tga(10, 24, b'\x84' + bgr(RED)),
        '/SHORT.TGA': tga(10, 24, cross[:-1]),
        '/BADPAL.TGA': tga(1, 8, bytes([3, 3, 3, 4]),
                           first=3, count=1, palette_depth=24, palette=bgr(RED)),
    }


def pnm_records():
    plain_rgb = b'P3\n2 2\n65535\n'
    # The streaming reader starts at offset 2 and refills at 4098.
    plain_rgb += b' ' * (4096 - len(plain_rgb))
    return {
        '/NETPBM/A.PBM': b'P1\r# width and height follow\r2\t2\n01\n# second row\n10',
        '/NETPBM/B.PBM': b'P4\r\n2 2# raster follows\r\n\xbf\x7f',
        '/NETPBM/C.PGM': b'P2\n#' + b'x' * 4200 + b'\n2 2\n1023\n0 511\n1023 256',
        '/NETPBM/D.PPM': plain_rgb + b'65535 0 0\n0 65535 0\n0 0 65535\n65535 65535 65535',
        '/NETPBM/E.PPM': b'P6\n2 2\n255\n\x0a\x23\x0d' + GREEN + BLUE + WHITE,
        '/BAD.PGM': b'P2\n2 2\n1023\n0 511\n1024 256',
        '/SHORT.PPM': b'P3\n2 2\n255\n255 0 0\n0 255 0\n0 0 255\n255 255',
        '/SHORT.PBM': b'P4\n2 2\n\x40',
    }


def pcx_header(bits, planes, pitch, *, encoding=1, version=5, palette=(), gray=False):
    header = bytearray(128)
    header[:4] = bytes((10, version, encoding, bits))
    struct.pack_into('<4H', header, 4, 12, 21, 13, 22)
    for index, color in enumerate(palette):
        header[16 + index * 3:19 + index * 3] = color
    struct.pack_into('<BHH', header, 65, planes, pitch, 2 if gray else 1)
    return bytes(header)


def pcx_rle(*rows):
    encoded = bytearray()
    for row in rows:
        for value, samples in groupby(row):
            count = len(list(samples))
            while count:
                run = min(count, 63)
                if run > 1 or value >= 0xc0:
                    encoded.append(0xc0 | run)
                encoded.append(value)
                count -= run
    return bytes(encoded)


def legacy_records():
    rgb_rows = (
        bytes.fromhex('ff000000 00ff0000 00000000'),
        bytes.fromhex('00ff0000 00ff0000 ffff0000'),
    )
    colors = [BLACK] * 256
    for index, color in zip((1, 2, 3, 4, 192, 193, 254, 255), (RED, GREEN, BLUE, WHITE, GREEN, BLUE, WHITE, RED)):
        colors[index] = color
    tail = b'\x0c' + b''.join(colors)
    low_colors = [BLACK] * 16
    for index, color in zip((0, 1, 2, 3, 5, 9, 15), (RED, GREEN, BLUE, BLUE, WHITE, RED, GREEN)):
        low_colors[index] = color

    def planes(left, right):
        return bytes(component for bit in range(4)
                     for component in (((left >> bit) & 1) * 128 | ((right >> bit) & 1) * 64, 255))

    # The 4096th stored byte of the first row starts an escape pair
    # across a refill boundary. The padding must stay outside the view.
    buffered = b'\x01\x02' + bytes(4093) + b'\xc1\x00'
    buffered += pcx_rle(b'\x03\x04' + bytes(4094))
    return {
        '/LEGACY/A.PCX': pcx_header(8, 3, 4) + pcx_rle(*rgb_rows),
        '/LEGACY/B.PCX': pcx_header(8, 1, 2) + pcx_rle(bytes([192, 193]), bytes([254, 255])) + tail,
        '/LEGACY/C.PCX': pcx_header(1, 4, 2, version=2, palette=low_colors)
                         + pcx_rle(planes(3, 5), planes(9, 15)),
        '/LEGACY/D.PCX': pcx_header(2, 1, 2, encoding=0, version=2, palette=(WHITE, RED, GREEN, BLUE))
                         + bytes.fromhex('1fff bfff'),
        '/LEGACY/E.PCX': pcx_header(8, 1, 2, gray=True) + pcx_rle(bytes([0, 64]), bytes([128, 255])),
        '/LEGACY/F.PCX': pcx_header(1, 1, 2, version=0)
                         + pcx_rle(bytes.fromhex('40ff'), bytes.fromhex('80ff')),
        '/LEGACY/G.PCX': pcx_header(8, 1, 4096) + buffered + tail,
        '/LEGACY/H.WBMP': bytes.fromhex('0000 0202 bf7f'),
        '/TINY.WBMP': bytes.fromhex('0000 0101 80'),
        '/WIDE.WBMP': bytes.fromhex('0000 8102 01') + bytes(8) + b'\xff' * 9,
        '/BADRUN.PCX': pcx_header(8, 1, 2) + b'\x01\x02\xc3\x03' + tail,
        '/BADZERO.PCX': pcx_header(8, 1, 2) + b'\xc0\x01\x02\x03\x04' + tail,
        '/SHORT.PCX': pcx_header(8, 1, 2) + b'\x01\x02\x03\xc1' + tail,
        '/BAD.WBMP': bytes.fromhex('0000 ff807f 02 bf'),
    }


def wbmp_long_names(image, aliases):
    """Fill the reserved FAT32 slot before each WBMP short alias."""
    volume = model['Fat32'](image)
    image = bytearray(image)
    unit_offsets = (1, 3, 5, 7, 9, 14, 16, 18, 20, 22, 24, 28, 30)
    for parent, reserved, alias, long_name in aliases:
        directory = volume.resolve(parent).cluster if parent else volume.root_cluster
        slots = [volume.cluster_off(cluster) + pos for cluster in volume.cluster_chain(directory)
                 for pos in range(0, volume.cluster_bytes, 32)]
        short = builder['encode_83'](alias)
        index = next(index for index, offset in enumerate(slots) if image[offset:offset + 11] == short)
        offset = slots[index - 1]
        assert image[offset:offset + 11] == builder['encode_83'](reserved)
        checksum = 0
        for byte in short:
            checksum = (((checksum & 1) << 7) + (checksum >> 1) + byte) & 255
        name = (long_name + '\0').encode('utf-16le').ljust(26, b'\xff')
        slot = bytearray(32)
        slot[0], slot[11], slot[13] = 0x41, 0x0f, checksum
        for unit, position in enumerate(unit_offsets):
            slot[position:position + 2] = name[unit * 2:unit * 2 + 2]
        image[offset:offset + 32] = slot
    return image


def make_fixture(disk):
    large_row = [RED] * 32 + [GREEN] * 992
    palette = b''.join(pixel[::-1] + b'\0' for pixel in (RED, GREEN, BLUE, WHITE))
    indexed = (struct.pack('<2sIHHI', b'BM', 78, 0, 0, 70)
               + struct.pack('<IiiHHIIiiII', 40, 2, -2, 1, 4, 0, 8, 0, 0, 4, 0)
               + palette + bytes.fromhex('0100000023000000'))
    records = {
        '/PICS/A.BMP': bmp24([[RED, GREEN], [BLUE, WHITE]]),
        '/PICS/B.PPM': b'P6\n# 16-bit samples\n2 2\n1023\n'
                      + struct.pack('>12H', 1023, 512, 0, 0, 1023, 0, 0, 0, 1023, 0, 0, 0),
        '/PICS/C.PGM': b'P5\n2 2\n255\n' + bytes((10, 20, 30, 40)),
        '/LARGE.BMP': bmp24([large_row] * 768),
        '/PAL.BMP': indexed,
        '/BAD.BMP': bmp24([[RED, GREEN], [BLUE, WHITE]])[:-1],
        **tga_records(),
        **pnm_records(),
        **legacy_records(),
    }
    manifest = builder['load_manifest'](ROOT / 'user/desktop-manifest.json')
    aliases = []
    with tempfile.TemporaryDirectory() as folder:
        empty = Path(folder) / 'empty'
        empty.touch()
        for index, (name, data) in enumerate(records.items()):
            source = Path(folder) / str(index)
            source.write_bytes(data)
            if name.endswith('.WBMP'):
                parent, long_name = name.rsplit('/', 1)
                reserved = f'LFN{index}.TXT'
                alias = long_name[:-1]
                manifest[f'{parent}/{reserved}'] = empty
                aliases.append((parent, reserved, alias, long_name))
                name = f'{parent}/{alias}'
            manifest[name] = source
        image, _ = builder['build_image'](manifest=manifest)
    disk.write_bytes(wbmp_long_names(image, aliases))


def check(art, disk):
    mx, my = 517, 387

    def move(x, y):
        nonlocal mx, my
        while (mx, my) != (x, y):
            dx = min(127, max(-127, x - mx))
            dy = min(127, max(-127, y - my))
            monitor(art, f'mouse_move {dx} {dy}')
            time.sleep(0.045)
            mx += dx
            my += dy

    def click(x, y):
        move(x, y)
        monitor(art, 'mouse_button 1')
        time.sleep(0.10)
        monitor(art, 'mouse_button 0')
        time.sleep(0.10)

    def key(*names):
        for name in names:
            monitor(art, f'sendkey {name} 35')
            time.sleep(0.09)

    def type_path(value):
        lookup = {'/': 'slash', '.': 'dot', ' ': 'spc', chr(92): 'backslash'}
        key(*(lookup.get(char, char) for char in value), 'ret')

    def wait(label, probe, timeout=20):
        limit = time.monotonic() + timeout
        while time.monotonic() < limit:
            if probe():
                return
            time.sleep(0.15)
        raise ValueError(f'missing expected output in {label}')

    def crop(rgb, x, y, width, height):
        return b''.join(rgb[((y + row) * 1024 + x) * 3:((y + row) * 1024 + x + width) * 3]
                        for row in range(height))

    def label(rgb, x, y, text, fg=ACCENT, bg=BACK):
        return crop(rgb, x, y, len(text) * 8, 16) == glyphs(text, fg, bg)

    def frame(name, probe, timeout=20):
        def matches():
            try:
                data = runtime['logical_capture'](art, f'kiv-{name}.ppm')
            except ValueError:
                return False
            return probe(runtime['parse_ppm'](data)[2])
        wait(name, matches, timeout)

    def image(rgb, colors):
        return [crop(rgb, x, y, 1, 1) for x, y in ((425, 305), (575, 305), (425, 452), (575, 452))] == colors

    serial = art / 'serial.log'
    wait('boot', lambda: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
    click(32, 754)
    click(100, 410)
    click(300, 570)
    frame('prompt', lambda rgb: label(rgb, 208, 491, 'Image path', ACCENT, bytes.fromhex('263b4c')))
    type_path('/pics/a.bmp')
    frame('bitmap', lambda rgb: image(rgb, [RED, GREEN, BLUE, WHITE]))
    key('f11')
    frame('fullscreen', lambda rgb:
          [crop(rgb, x, y, 1, 1) for x, y in ((50, 10), (200, 100), (800, 100), (200, 650), (800, 650))]
          == [BLACK, RED, GREEN, BLUE, WHITE])
    key('right')
    frame('fullscreen-next', lambda rgb: crop(rgb, 200, 100, 1, 1) == bytes.fromhex('ff7f00'))
    key('left', 'esc')
    frame('fullscreen-exit', lambda rgb: image(rgb, [RED, GREEN, BLUE, WHITE]))
    key('h')
    frame('flip-horizontal', lambda rgb: image(rgb, [GREEN, RED, WHITE, BLUE]))
    key('v')
    frame('flip-vertical', lambda rgb: image(rgb, [WHITE, BLUE, GREEN, RED]))
    key('right')
    frame('ppm', lambda rgb: image(rgb, [bytes.fromhex('ff7f00'), GREEN, BLUE, BLACK]))
    key('right')
    frame('pgm', lambda rgb: image(rgb, [bytes([level]) * 3 for level in (10, 20, 30, 40)]))
    key('right')
    frame('wrap', lambda rgb: image(rgb, [RED, GREEN, BLUE, WHITE]))
    key('left')
    frame('previous', lambda rgb: image(rgb, [bytes([level]) * 3 for level in (10, 20, 30, 40)]))
    key('s')
    frame('slideshow', lambda rgb: image(rgb, [RED, GREEN, BLUE, WHITE]))
    key('s', 'left')
    print('PASS: native BMP and PNM pixels, flips, full screen, slideshow and directory navigation')

    key('f3')
    type_path('/bad.bmp')
    frame('malformed', lambda rgb: image(rgb, [bytes([level]) * 3 for level in (10, 20, 30, 40)])
          and label(rgb, 208, 525, 'Could not open', bytes.fromhex('acbccd')))
    key('f3')
    type_path('/pal.bmp')
    frame('indexed-top-down', lambda rgb: image(rgb, [RED, GREEN, BLUE, WHITE]))

    key('f3')
    type_path('/tga/a.tga')
    frame('tga-bgr555', lambda rgb: image(rgb, [RED, GREEN, BLUE, bytes([74, 165, 24])]))
    key('right')
    frame('tga-cross-row', lambda rgb: image(rgb, [RED, GREEN, BLUE, WHITE]))
    for malformed in ('/bad.tga', '/short.tga', '/badpal.tga'):
        key('f3')
        type_path(malformed)
        frame('tga-invalid-' + malformed[1:-4], lambda rgb: image(rgb, [RED, GREEN, BLUE, WHITE])
              and label(rgb, 208, 525, 'Could not open', bytes.fromhex('acbccd')))
    key('h')
    frame('tga-index-preserved', lambda rgb: image(rgb, [GREEN, RED, WHITE, BLUE]))
    key('right')
    frame('tga-indexed', lambda rgb: image(rgb, [RED, RED, RED, BLUE]))
    key('right')
    frame('tga-gray-alpha', lambda rgb: image(rgb, [BLACK, bytes([128]) * 3, bytes([128]) * 3, WHITE]))
    key('right')
    frame('tga-buffer-refill', lambda rgb: image(rgb, [RED, GREEN, BLUE, WHITE]))
    key('r')
    frame('tga-rotate', lambda rgb: image(rgb, [BLUE, RED, WHITE, GREEN]))
    print('PASS: TGA raw depth, alpha, palette origin, both orientations, cross-row RLE and invalid input')

    key('f3')
    type_path('/netpbm/a.pbm')
    frame('plain-pbm', lambda rgb: image(rgb, [WHITE, BLACK, BLACK, WHITE]))
    key('right')
    frame('raw-pbm', lambda rgb: image(rgb, [BLACK, WHITE, WHITE, BLACK]))
    key('right')
    gray = [bytes([level]) * 3 for level in (0, 127, 255, 63)]
    frame('plain-pgm', lambda rgb: image(rgb, gray))
    for malformed in ('/bad.pgm', '/short.ppm', '/short.pbm'):
        key('f3')
        type_path(malformed)
        frame('pnm-invalid-' + malformed[1:], lambda rgb: image(rgb, gray)
              and label(rgb, 208, 525, 'Could not open', bytes.fromhex('acbccd')))
    key('v', 'f11')
    frame('pnm-rows-preserved', lambda rgb:
          [crop(rgb, x, y, 1, 1) for x, y in ((200, 100), (800, 100), (200, 650), (800, 650))]
          == gray[2:] + gray[:2])
    key('right', 'esc')
    frame('plain-ppm', lambda rgb: image(rgb, [RED, GREEN, BLUE, WHITE]))
    key('r')
    frame('plain-ppm-rotate', lambda rgb: image(rgb, [BLUE, RED, WHITE, GREEN]))
    key('right')
    frame('raw-ppm-separator', lambda rgb: image(rgb, [bytes.fromhex('0a230d'), GREEN, BLUE, WHITE]))
    print('PASS: PBM bit order and row padding, plain Netpbm tokens, reverse reads and binary raster boundary')

    key('f3')
    type_path('/legacy/a.pcx')
    rgb_pattern = [RED, GREEN, BLUE, WHITE]
    frame('pcx-planar-rgb', lambda rgb: image(rgb, rgb_pattern))
    key('right')
    frame('pcx-trailing-palette', lambda rgb: image(rgb, [GREEN, BLUE, WHITE, RED]))
    key('right')
    frame('pcx-index-planes', lambda rgb: image(rgb, [BLUE, WHITE, RED, GREEN]))
    key('right')
    frame('pcx-packed-raw', lambda rgb: image(rgb, [WHITE, RED, GREEN, BLUE]))
    key('right')
    gray_pcx = [bytes([level]) * 3 for level in (0, 64, 128, 255)]
    frame('pcx-gray', lambda rgb: image(rgb, gray_pcx))
    key('right')
    frame('pcx-monochrome', lambda rgb: image(rgb, [BLACK, WHITE, WHITE, BLACK]))
    key('right')
    frame('pcx-cache-boundary', lambda rgb: image(rgb, rgb_pattern))
    for malformed in ('/badrun.pcx', '/badzero.pcx', '/short.pcx', '/bad.wbmp'):
        key('f3')
        type_path(malformed)
        frame('legacy-invalid-' + malformed[1:], lambda rgb: image(rgb, rgb_pattern)
              and label(rgb, 208, 525, 'Could not open', bytes.fromhex('acbccd')))
    key('v')
    frame('legacy-index-preserved', lambda rgb: image(rgb, [BLUE, WHITE, RED, GREEN]))
    key('r')
    frame('legacy-rotated', lambda rgb: image(rgb, [RED, BLUE, GREEN, WHITE]))
    key('right')
    frame('wbmp-neighbor', lambda rgb: image(rgb, [WHITE, BLACK, BLACK, WHITE]))
    key('f3')
    type_path('/tiny.wbmp')
    frame('wbmp-minimum', lambda rgb: crop(rgb, 425, 305, 1, 1) == WHITE
          and crop(rgb, 500, 450, 1, 1) == WHITE)
    key('f3')
    type_path('/wide.wbmp')
    frame('wbmp-multibyte-width', lambda rgb: crop(rgb, 260, 383, 1, 1) == BLACK
          and crop(rgb, 740, 383, 1, 1) == WHITE)
    print('PASS: PCX planar, indexed, packed and raw pixels, RLE bounds and WBMP dimensions')

    key('f3')
    type_path('/large.bmp')
    frame('large', lambda rgb: label(rgb, 728, 504, '1024x768', bytes.fromhex('e9edf2')), timeout=45)
    key('f')
    frame('native', lambda rgb: crop(rgb, 213, 350, 1, 1) == RED)
    key('right')
    frame('pan', lambda rgb: crop(rgb, 213, 350, 1, 1) == GREEN)
    print('PASS: malformed image preserves the previous view and large BMP pans at native size')

    key('f3')
    type_path('/pics/a.bmp')
    key('w')
    frame('wallpaper', lambda rgb: [crop(rgb, x, y, 1, 1) for x, y in ((0, 0), (1023, 0), (0, 700), (1023, 700))]
          == [RED, GREEN, BLUE, WHITE])
    wait('persisted stretch', lambda: persisted(disk, 3))
    key('esc')
    click(32, 754)
    click(100, 699)
    type_path('kiv ' + chr(92) + 't /pics/a.bmp')
    frame('tile', lambda rgb: [crop(rgb, x, y, 1, 1) for x, y in ((0, 0), (1, 0), (0, 1), (1, 1), (2, 0))]
          == [RED, GREEN, BLUE, WHITE, RED])
    wait('persisted tile', lambda: persisted(disk, 1))
    print('PASS: stretch and tile wallpaper actions publish and persist the decoded BGRX pixels')


def persisted(disk, mode):
    try:
        data = model['Fat32'](disk.read_bytes()).read('/K64BG.BIN')
    except (OSError, model['Fat32Error']):
        return False
    magic, width, height, stored = struct.unpack_from('<4sHHI', data)
    expected = b''.join(pixel[::-1] + b'\0' for pixel in (RED, GREEN, BLUE, WHITE))
    return (magic, width, height, stored, data[12:]) == (b'KBG1', 2, 2, mode, expected)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('disk', type=Path)
    parser.add_argument('--prepare', action='store_true')
    parser.add_argument('--art-dir', type=Path)
    args = parser.parse_args()
    if args.prepare:
        make_fixture(args.disk)
    elif args.art_dir:
        check(args.art_dir.resolve(), args.disk.resolve())
    else:
        parser.error('--art-dir required when checking a guest')
