#!/usr/bin/env python3
"""Independently encode PNG fixtures and check decoded guest pixels."""

import argparse
from pathlib import Path
import runpy
import struct
import tempfile
import time
import zlib

shared = runpy.run_path(str(Path(__file__).with_name('check-kiv.py')))
ROOT = shared['ROOT']
runtime = shared['runtime']
monitor = shared['monitor']
builder = shared['builder']


def chunk(kind, payload):
    return (struct.pack('>I', len(payload)) + kind + payload
            + struct.pack('>I', zlib.crc32(kind + payload)))


def png(width, height, depth, kind, blocks, extras=b'', *, interlace=0):
    header = struct.pack('>IIBBBBB', width, height, depth, kind, 0, 0, interlace)
    return (bytes.fromhex('89504e470d0a1a0a') + chunk(b'IHDR', header) + extras
            + b''.join(chunk(b'IDAT', block) for block in blocks) + chunk(b'IEND', b''))


def filtered(rows, bpp):
    def paeth(a, b, c):
        p = a + b - c
        return min((a, b, c), key=lambda x: abs(p - x))

    for y, row in enumerate(rows):
        mode = y % 5
        yield mode
        previous = rows[y - 1] if y else bytes(len(row))
        for x, sample in enumerate(row):
            left = row[x - bpp] if x >= bpp else 0
            up = previous[x]
            corner = previous[x - bpp] if x >= bpp else 0
            predict = (0, left, up, (left + up) // 2, paeth(left, up, corner))[mode]
            yield (sample - predict) % 256


COLORS = [bytes.fromhex(value) for value in ('ff0000', '00ff00', '0000ff', 'ffffff')]
ADAM7 = ('16462646', '77777777', '56565656', '77777777',
         '36463646', '77777777', '56565656', '77777777')


def adam7(rows, pack, bpp):
    """Encode from pixel positions in the specification's rank matrix."""
    raw = bytearray()
    for number in '1234567':
        pass_rows = []
        for y, row in enumerate(rows):
            samples = [pixel for x, pixel in enumerate(row) if ADAM7[y % 8][x % 8] == number]
            if samples:
                pass_rows.append(pack(samples))
        raw.extend(filtered(pass_rows, bpp))
    return bytes(raw)


def adam_rgb(rows):
    data = zlib.compress(adam7(rows, b''.join, 3))
    return png(len(rows[0]), len(rows), 8, 2, [data[:9], data[9:]], interlace=1)


def adam_sample(x, y):
    return bytes((x * 27, y * 29, int(ADAM7[y % 8][x % 8]) * 33))


def make_fixture(disk, captured):
    source_pixels = [b''.join(COLORS[2 * (y >= 64) + (x >= 64)] for x in range(128))
                     for y in range(128)]
    rgb = zlib.compress(bytes(filtered(source_pixels, 3)))
    if (rgb[2] >> 1) & 3 != 2:
        raise ValueError('fixture needs dynamic Huffman codes')
    compress_fixed = zlib.compressobj(wbits=15, strategy=zlib.Z_FIXED)
    fixed_raw = bytes.fromhex('00fc80408078f018ff00ff0000002040807f')
    # 2x2 rows with four 8-bit channels. The first byte of each row is filter 0.
    fixed = compress_fixed.compress(fixed_raw) + compress_fixed.flush()
    if (fixed[2] >> 1) & 3 != 1:
        raise ValueError('fixture needs fixed Huffman codes')
    indexed = zlib.compress(bytes((0, 0x10, 0, 0x23)), level=0)
    palette = chunk(b'PLTE', b''.join(COLORS)) + chunk(b'tRNS', bytes((255, 128, 0, 255)))
    gray16 = zlib.compress(bytes.fromhex('000000123400abcdffff'), level=0)
    damaged = bytearray(rgb)
    damaged[-1] ^= 1
    bad_crc = bytearray(png(128, 128, 8, 2, [rgb]))
    bad_crc[-13] ^= 1
    adam_grid = [[adam_sample(x, y) for x in range(9)] for y in range(9)]
    adam_indexed = adam7([[1, 0], [2, 3]], lambda p: bytes([p[0] << 4 | (p[1] if len(p) == 2 else 0)]), 1)
    adam_palette = png(2, 2, 4, 3, [zlib.compress(adam_indexed)], palette, interlace=1)
    adam_icon = (struct.pack('<HHHBBBBHHII', 0, 1, 1, 2, 2, 0, 0, 1, 32, len(adam_palette), 22)
                 + adam_palette)
    records = {
        '/PICS/A.PNG': png(128, 128, 8, 2, [rgb[:1], b'', rgb[1:19], rgb[19:]],
                           chunk(b'tEXt', b'Fixture\0independent encoder')),
        '/PICS/B.PNG': png(2, 2, 8, 6, [fixed]),
        '/PICS/C.PNG': png(2, 2, 4, 3, [indexed], palette),
        '/PICS/D.PNG': png(2, 2, 16, 0, [gray16]),
        '/PICS/E'+('я'*120)+'.PNG': png(2, 2, 4, 3, [indexed], palette),
        '/KEY.PNG': png(2, 2, 8, 2, [zlib.compress(b'\0' + b''.join(COLORS[:2])
                                                  + b'\0' + b''.join(COLORS[2:]))],
                        chunk(b'tRNS', struct.pack('>3H', 255, 0, 0))),
        '/BADCRC.PNG': bad_crc,
        '/ADLER.PNG': png(128, 128, 8, 2, [damaged]),
        '/ADAM.PNG': adam_rgb(adam_grid),
        '/ADAM4.PNG': adam_palette,
        '/ADAM.ICO': adam_icon,
        '/ADAMBAD.PNG': png(2, 2, 4, 3, [zlib.compress(adam_indexed[:-1])], palette, interlace=1),
    }
    if captured:
        volume = shared['model']['Fat32'](captured.read_bytes())
        records['/EASY.PNG'] = volume.read('/EASY0001.PNG')
    from fixture_manifest import fixture_manifest
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as folder:
        for index, (name, data) in enumerate(records.items()):
            source = Path(folder) / str(index)
            source.write_bytes(data)
            manifest[name] = source
        image, _ = builder['build_image'](manifest=manifest)
    disk.write_bytes(image)


def check(art, disk, capture):
    mouse_x, mouse_y = 517, 387

    def click(x, y):
        nonlocal mouse_x, mouse_y
        while (mouse_x, mouse_y) != (x, y):
            dx = min(127, max(-127, x - mouse_x))
            dy = min(127, max(-127, y - mouse_y))
            monitor(art, f'mouse_move {dx} {dy}')
            time.sleep(0.05)
            mouse_x += dx
            mouse_y += dy
        monitor(art, 'mouse_button 1')
        time.sleep(0.13)
        monitor(art, 'mouse_button 0')
        time.sleep(0.13)

    def keys(*names):
        for name in names:
            monitor(art, f'sendkey {name} 35')
            time.sleep(0.10)

    def open_path(path, prompt_open=False):
        if not prompt_open:
            keys('f3')
        special = {'/': 'slash', '.': 'dot'}
        keys(*(special.get(token, token) for token in path), 'ret')

    def wait(label, probe, timeout=20):
        until = time.monotonic() + timeout
        while time.monotonic() < until:
            if probe():
                return
            time.sleep(0.15)
        raise ValueError(f'missing expected output in {label}')

    def pixel(rgb, x, y):
        start = (y * 1024 + x) * 3
        return rgb[start:start + 3]

    def frame(label, check_pixels, timeout=20):
        def observe():
            try:
                data = runtime['logical_capture'](art, f'kiv-png-{label}.ppm')
            except ValueError:
                return False
            return check_pixels(runtime['parse_ppm'](data)[2])
        wait(label, observe, timeout)

    def quadrants(colors, label):
        points = ((425, 305), (575, 305), (425, 452), (575, 452))
        frame(label, lambda rgb: [pixel(rgb, x, y) for x, y in points] == colors)

    serial = art / 'serial.log'
    wait('boot', lambda: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
    click(32, 754)
    click(100, 410)
    click(300, 570)
    open_path('/pics/a.png', True)
    quadrants(COLORS, 'dynamic')
    keys('v')
    quadrants(COLORS[2:] + COLORS[:2], 'vertical')
    keys('f11')
    full_points = ((200, 100), (800, 100), (200, 650), (800, 650))
    frame('fullscreen-reverse', lambda rgb: [pixel(rgb, x, y) for x, y in full_points]
          == COLORS[2:] + COLORS[:2])
    keys('esc')
    quadrants(COLORS[2:] + COLORS[:2], 'return-from-fullscreen')
    keys('right')
    quadrants([bytes.fromhex(x) for x in ('7e4020', '78f018', '000000', '102040')], 'fixed-rgba')
    keys('right')
    quadrants([bytes.fromhex(x) for x in ('008000', 'ff0000', '000000', 'ffffff')], 'indexed')
    keys('right')
    grays = [bytes([sample]) * 3 for sample in (0, 0x12, 0xab, 255)]
    quadrants(grays, 'gray16')
    keys('right')
    quadrants([bytes.fromhex(x) for x in ('008000', 'ff0000', '000000', 'ffffff')], 'long-utf8-name')
    keys('left')
    quadrants(grays, 'return-from-long-name')
    open_path('/key.png')
    quadrants([bytes(3), *COLORS[1:]], 'transparent-key')
    open_path('/pics/d.png')
    quadrants(grays, 'before-errors')
    expected_error = runtime['glyph_line']('Could not open', bytes.fromhex('acbccd'),
                                           bytes.fromhex('182532'))
    for path, label in (('/badcrc.png', 'bad-crc'), ('/adler.png', 'bad-adler')):
        open_path(path)
        frame(label + '-status', lambda rgb: b''.join(pixel(rgb, x, y)
              for y in range(525, 541) for x in range(208, 320)) == expected_error)
        quadrants(grays, label)
    open_path('/adam.png')
    keys('f')
    frame('all-passes', lambda rgb: all(pixel(rgb, 507+x, 379+y) == adam_sample(x, y)
                                        for y in range(9) for x in range(9)))
    open_path('/adambad.png')
    frame('truncated-pass', lambda rgb: all(pixel(rgb, 507+x, 379+y) == adam_sample(x, y)
                                           for y in range(9) for x in range(9))
          and b''.join(pixel(rgb, x, y) for y in range(525, 541) for x in range(208, 320)) == expected_error)
    open_path('/adam4.png')
    keys('f')
    quadrants([bytes.fromhex(x) for x in ('008000', 'ff0000', '000000', 'ffffff')], 'packed-adam7')
    open_path('/adam.ico')
    quadrants([bytes.fromhex(x) for x in ('7fff7f', 'ff0000', 'ffffff', 'ffffff')], 'adam7-icon')
    print('PASS: dynamic/fixed/stored blocks, split IDAT, all five filters, alpha and 16-bit grayscale')
    print('PASS: all seven Adam7 passes, packed palette, ICO alpha and failed replacement rollback')

    if capture:
        from io import BytesIO
        from PIL import Image
        captured = shared['model']['Fat32'](disk.read_bytes()).read('/EASY.PNG')
        image = Image.open(BytesIO(captured)).convert('RGB')
        open_path('/easy.png')
        points = [(363, 273), (460, 295), (630, 430), (621, 481)]
        expected = [bytes(image.getpixel(((x - 360) * 1024 // 304, (y - 270) * 768 // 228)))
                    for x, y in points]
        frame('easyshot', lambda rgb: [pixel(rgb, x, y) for x, y in points] == expected, timeout=60)
        print('PASS: KIV displays a 1024x768 PNG generated by Easyshot')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('disk', type=Path)
    parser.add_argument('--prepare', action='store_true')
    parser.add_argument('--captured', type=Path)
    parser.add_argument('--art-dir', type=Path)
    args = parser.parse_args()
    if args.prepare:
        make_fixture(args.disk, args.captured)
    elif args.art_dir:
        check(args.art_dir, args.disk, args.captured)
    else:
        parser.error('--art-dir is required when checking a guest')
