#!/usr/bin/env python3
"""Verify KIV editing and file export through the guest UI."""

import argparse
from io import BytesIO
from pathlib import Path
import runpy
import struct
import tempfile
import time

from PIL import Image

common = runpy.run_path(str(Path(__file__).with_name('check-kiv.py')))
ROOT = common['ROOT']
runtime = common['runtime']
monitor = common['monitor']
builder = common['builder']
RED, GREEN, BLUE, WHITE, BLACK, YELLOW = [
    bytes.fromhex(value) for value in ('ff0000', '00ff00', '0000ff', 'ffffff', '000000', 'ffff00')]
ORIGINAL = [RED, GREEN, BLUE, WHITE, BLACK, YELLOW]
CLOCKWISE = [WHITE, RED, BLACK, GREEN, YELLOW, BLUE]
COUNTERCLOCKWISE = [BLUE, YELLOW, GREEN, BLACK, RED, WHITE]
BAND_SIZE = (320, 257)
BAND_ROWS = [bytes((row % 256, (row * 3) % 256, (row * 7) % 256)) * BAND_SIZE[0]
             for row in range(BAND_SIZE[1])]
WIDE_ROW = (RED + GREEN + BLUE + WHITE) * 2048
ICON_ROWS = [
    [RED, GREEN, WHITE, bytes([127, 127, 255]), GREEN, WHITE, BLUE, WHITE, WHITE, YELLOW, BLACK],
    [WHITE, RED, WHITE, WHITE, WHITE, WHITE, RED, GREEN, WHITE, RED, BLUE],
]


def icon_file(entries, kind=1):
    offset = 6 + 16 * len(entries)
    directory, payload = bytearray(), bytearray()
    for width, height, field1, field2, image in entries:
        directory.extend(struct.pack('<BBBBHHII', width % 256, height % 256, 0, 0,
                                     field1, field2, len(image), offset))
        payload.extend(image)
        offset += len(image)
    return struct.pack('<HHH', 0, kind, len(entries)) + directory + payload


def icon_png(width, height, pixels):
    stream = BytesIO()
    Image.frombytes('RGBA', (width, height), b''.join(pixels)).save(stream, format='PNG')
    return stream.getvalue()


def icon_info(width, doubled_height, bits, compression=0):
    return struct.pack('<IiiHHIIIIII', 40, width, doubled_height, 1, bits, compression,
                       0, 0, 0, 0, 0)


def icon_fixture():
    core = (struct.pack('<IHHHH', 12, 2, 4, 1, 1) + RED[::-1] + GREEN[::-1]
            + bytes.fromhex('80000000 40000000 80000000 00000000'))
    png = icon_png(2, 1, [BLUE + b'\x80', GREEN + b'\xff'])
    png2 = icon_png(2, 2, [color + b'\xff' for color in (YELLOW, BLACK, RED, BLUE)])
    legacy = (icon_info(2, 4, 32)
              + b''.join(color[::-1] + b'\0' for color in (RED, GREEN, BLUE, YELLOW))
              + bytes.fromhex('00000000 40000000'))
    bad = icon_info(2, 4, 24) + bytes(16)   # Complete pixels, missing AND mask.
    strip = icon_file([(2, 2, 1, 1, core), (2, 2, 1, 24, bad), (2, 1, 1, 32, png),
                       (2, 2, 1, 32, legacy), (2, 2, 1, 32, png2)])
    cursor = (icon_info(1, -4, 32) + RED[::-1] + b'\xff' + BLUE[::-1] + b'\x80')
    rgb565 = (icon_info(2, 2, 16, 3) + struct.pack('<3I', 0xf800, 0x07e0, 0x001f)
              + struct.pack('<2H', 0x07e0, 0xf81f) + bytes(4))
    return {
        '/ICONS/A.ICO': strip,
        '/ICONS/B.CUR': icon_file([(1, 2, 0, 1, cursor)], kind=2),
        '/ICONS/C.ICO': icon_file([(2, 1, 1, 16, rgb565)]),
        '/BROKEN.ICO': icon_file([(2, 2, 1, 32, png[:-1]), (2, 2, 1, 24, bad)]),
        '/COLLIDE.TGA': common['tga'](2, 24, b''.join(color[::-1] for color in ORIGINAL),
                                     width=3, height=2),
    }


def fixture(disk):
    image = Image.frombytes('RGB', (3, 2), b''.join(ORIGINAL))
    archive = {
        '/TURN.BMP': common['bmp24']([ORIGINAL[:3], ORIGINAL[3:]]),
        '/BUSY.BMP': b'keep existing bytes',
        '/WIDE.PPM': b'P6\n8192 1\n255\n' + WIDE_ROW,
        **icon_fixture(),
    }
    stream = BytesIO()
    Image.frombytes('RGB', BAND_SIZE, b''.join(BAND_ROWS)).save(stream, format='PNG')
    archive['/BANDS.PNG'] = stream.getvalue()
    stream = BytesIO()
    image.save(stream, format='PNG')
    archive['/TURN.PNG'] = stream.getvalue()
    stream = BytesIO()
    Image.new('RGB', (1024, 768), (0, 0, 255)).save(stream, format='PNG')
    archive['/LARGE.PNG'] = stream.getvalue()
    colored = Image.new('P', (3, 2))
    colored.putpalette(b''.join(ORIGINAL) + bytes(3 * (256 - len(ORIGINAL))))
    colored.putdata([5, 4, 3, 2, 1, 0])
    start = colored.copy()
    start.putdata(list(range(6)))
    stream = BytesIO()
    start.save(stream, format='GIF', save_all=True, append_images=[colored],
               duration=1250, loop=0, optimize=False)
    archive['/TURN.GIF'] = stream.getvalue()
    manifest = builder['load_manifest'](ROOT / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as folder:
        for index, (name, binary) in enumerate(archive.items()):
            file = Path(folder) / str(index)
            file.write_bytes(binary)
            manifest[name] = file
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def check(art, disk):
    mx, my = 517, 387

    def click(x, y):
        nonlocal mx, my
        while (mx, my) != (x, y):
            dx, dy = (max(-127, min(127, step)) for step in (x - mx, y - my))
            monitor(art, f'mouse_move {dx} {dy}')
            time.sleep(0.04)
            mx += dx
            my += dy
        monitor(art, 'mouse_button 1')
        time.sleep(0.1)
        monitor(art, 'mouse_button 0')
        time.sleep(0.1)

    def keys(*names):
        for name in names:
            monitor(art, f'sendkey {name} 35')
            time.sleep(0.10)

    def drag(x, y, end_x, end_y):
        nonlocal mx, my
        while (mx, my) != (x, y):
            dx, dy = (max(-127, min(127, step)) for step in (x - mx, y - my))
            monitor(art, f'mouse_move {dx} {dy}')
            time.sleep(0.05)
            mx += dx
            my += dy
        monitor(art, 'mouse_button 1')
        time.sleep(0.13)
        while (mx, my) != (end_x, end_y):
            dx, dy = (max(-127, min(127, step)) for step in (end_x - mx, end_y - my))
            monitor(art, f'mouse_move {dx} {dy}')
            time.sleep(0.10)
            mx += dx
            my += dy
        monitor(art, 'mouse_button 0')
        time.sleep(0.13)

    def enter_path(path, mode=None):
        if mode:
            keys(mode)
        symbols = {'/': 'slash', '.': 'dot'}
        keys(*(symbols.get(char, char) for char in path), 'ret')

    def wait(label, condition, timeout=20):
        deadline = time.monotonic() + timeout
        while time.monotonic() < deadline:
            if condition():
                return
            time.sleep(0.12)
        raise ValueError(f'missing expected output in {label}')

    def pixel(rgb, x, y):
        offset = (y * 1024 + x) * 3
        return rgb[offset:offset + 3]

    def frame(label, probe):
        def sample():
            try:
                data = runtime['logical_capture'](art, f'edit-{label}.ppm')
            except ValueError:
                return False
            return probe(runtime['parse_ppm'](data)[2])
        wait(label, sample)

    def image(label, pixels, rotated=False, full=False):
        if full:
            xs, ys = (380, 630), (100, 369, 651)
        elif rotated:
            xs, ys = (460, 545), (295, 375, 455)
        else:
            xs, ys = (380, 500, 635), (320, 437)
        frame(label, lambda rgb: [pixel(rgb, x, y) for y in ys for x in xs] == pixels)

    def stored(path):
        volume = common['model']['Fat32'](disk.read_bytes())
        try:
            return volume.read(path)
        except common['model']['Fat32Error']:
            return None

    def saved(name, size, pixels):
        expected_format = name.rsplit('.', maxsplit=1)[-1]

        def correct():
            data = stored(name)
            if data is None:
                return False
            with Image.open(BytesIO(data)) as image:
                return (image.format == expected_format and image.size == size
                        and image.convert('RGB').tobytes() == b''.join(pixels))

        wait(f'image file {name}', correct)

    serial = art / 'serial.log'
    wait('boot', lambda: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
    click(32, 754)
    click(100, 410)
    click(300, 570)
    enter_path('/turn.bmp')
    image('original', ORIGINAL)
    click(686, 243)
    image('clockwise', CLOCKWISE, rotated=True)
    keys('f11')
    image('full-rotation', CLOCKWISE, full=True)
    keys('esc', 'l')
    image('restored', ORIGINAL)
    keys('l')
    image('counterclockwise', COUNTERCLOCKWISE, rotated=True)
    click(743, 243)
    enter_path('/spin.bmp')
    saved('/SPIN.BMP', (2, 3), COUNTERCLOCKWISE)
    enter_path('/busy.bmp', 'f2')
    expected = runtime['glyph_line']('Could not save', bytes.fromhex('acbccd'), bytes.fromhex('182532'))
    frame('collision', lambda rgb: b''.join(pixel(rgb, x, y) for y in range(525, 541)
                                           for x in range(208, 320)) == expected)
    assert stored('/BUSY.BMP') == b'keep existing bytes'
    assert stored('/TURN.BMP') == common['bmp24']([ORIGINAL[:3], ORIGINAL[3:]])
    print('PASS: clockwise and counterclockwise rotation, full screen, exact BMP export and collision safety')

    enter_path('/turn.png', 'f3')
    keys('v')
    flipped = ORIGINAL[3:] + ORIGINAL[:3]
    image('flipped-png', flipped)
    enter_path('/flip.bmp', 'f2')
    saved('/FLIP.BMP', (3, 2), flipped)
    enter_path('/flip.pgm', 'f2')
    wait('binary PGM with grayscale luma', lambda: stored('/FLIP.PGM')
         == b'P5\n3 2\n255\n' + bytes([255, 0, 226, 76, 150, 29]))
    enter_path('/flip.raw', 'f2')
    wait('headerless RGB', lambda: stored('/FLIP.RAW') == b''.join(flipped))
    enter_path('/flip.png', 'f2')
    saved('/FLIP.PNG', (3, 2), flipped)
    enter_path('/bad.txt', 'f2')
    frame('unsupported-extension', lambda rgb: b''.join(pixel(rgb, x, y) for y in range(525, 541)
                                                       for x in range(208, 320)) == expected)
    assert stored('/BAD.TXT') is None
    keys('r')
    image('combined-rotation', [RED, WHITE, GREEN, BLACK, BLUE, YELLOW], rotated=True)
    enter_path('/turn.gif', 'f3')
    image('gif-first', ORIGINAL)
    keys('r')
    image('gif-rotated', CLOCKWISE, rotated=True)
    image('gif-next-frame', [BLUE, YELLOW, GREEN, BLACK, RED, WHITE], rotated=True)
    print('PASS: BMP, PNG, PGM and RAW export follow flips, unsupported extensions fail and rotated GIF animates')

    enter_path('/large.png', 'f3')
    frame('large-source', lambda rgb: pixel(rgb, 420, 300) == BLUE)
    keys('r')
    refusal = runtime['glyph_line']('Could not rotate', bytes.fromhex('acbccd'), bytes.fromhex('182532'))
    frame('workspace-limit', lambda rgb: b''.join(pixel(rgb, x, y) for y in range(525, 541)
                                                 for x in range(208, 336)) == refusal
          and pixel(rgb, 420, 300) == BLUE)
    print('PASS: exceeding the rotation workspace leaves the source image visible')

    enter_path('/turn.png', 'f3')
    image('before-crop', ORIGINAL)
    drag(660, 460, 490, 246)
    border = bytes.fromhex('ffe066')
    frame('selection', lambda rgb: pixel(rgb, 490, 270) == border
          and pixel(rgb, 660, 460) == border)
    keys('esc')
    image('cancelled-crop', ORIGINAL)
    frame('cancelled-outline', lambda rgb: pixel(rgb, 490, 270) == GREEN)
    drag(660, 460, 490, 246)
    click(793, 243)
    square = ((425, 303), (575, 303), (425, 452), (575, 452))
    frame('crop', lambda rgb: [pixel(rgb, x, y) for x, y in square] == [GREEN, BLUE, BLACK, YELLOW])
    enter_path('/crop.bmp', 'f2')
    saved('/CROP.BMP', (2, 2), [GREEN, BLUE, BLACK, YELLOW])
    keys('r', 'h')
    frame('rotated-crop', lambda rgb: [pixel(rgb, x, y) for x, y in square] == [GREEN, BLACK, BLUE, YELLOW])
    drag(425, 288, 480, 467)
    keys('ret')
    enter_path('/stripe.bmp', 'f2')
    saved('/STRIPE.BMP', (1, 2), [GREEN, BLUE])
    keys('f11')
    frame('cropped-fullscreen', lambda rgb: pixel(rgb, 500, 200) == GREEN
          and pixel(rgb, 500, 568) == BLUE and pixel(rgb, 100, 200) == BLACK)
    keys('esc')
    print('PASS: drag selection, clipping, cancellation, repeat crop, rotated/flipped export and full screen')

    enter_path('/bands.png', 'f3')
    keys('v')
    enter_path('/reverse.png', 'f2')
    reversed_rows = BAND_ROWS[::-1]
    saved('/REVERSE.PNG', BAND_SIZE, reversed_rows)
    enter_path('/reverse.png', 'f3')
    enter_path('/verify.raw', 'f2')
    wait('reopened PNG with reversed rows', lambda: stored('/VERIFY.RAW') == b''.join(reversed_rows))

    enter_path('/wide.ppm', 'f3')
    enter_path('/single.png', 'f2')
    saved('/SINGLE.PNG', (8192, 1), [WIDE_ROW])
    print('PASS: multi-band reverse PNG, guest reopen, and one maximum-width stored block')

    enter_path('/icons/a.ico', 'f3')
    enter_path('/icons.bmp', 'f2')
    saved('/ICONS.BMP', (11, 2), ICON_ROWS[0] + ICON_ROWS[1])
    enter_path('/broken.ico', 'f3')
    bad_icon = runtime['glyph_line']('Could not open', bytes.fromhex('acbccd'), bytes.fromhex('182532'))
    frame('broken-icon', lambda rgb: b''.join(pixel(rgb, x, y) for y in range(525, 541)
                                             for x in range(208, 320)) == bad_icon)
    keys('r')
    enter_path('/icons.png', 'f2')
    rotated = [color for col in zip(*ICON_ROWS) for color in col[::-1]]
    saved('/ICONS.PNG', (2, 11), rotated)
    keys('right')
    enter_path('/cursor.raw', 'f2')
    wait('top-down CUR with transparency',
         lambda: stored('/CURSOR.RAW') == RED + bytes([127, 127, 255]))
    keys('right')
    enter_path('/fields.bmp', 'f2')
    saved('/FIELDS.BMP', (2, 1), [GREEN, bytes([255, 0, 255])])
    enter_path('/collide.tga', 'f3')
    image('tga-cursor-signature', ORIGINAL)
    print('PASS: ICO strip, indexed and bitfield DIB, embedded PNG offsets, CUR alpha and malformed input')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('disk', type=Path)
    parser.add_argument('--prepare', action='store_true')
    parser.add_argument('--art-dir', type=Path)
    args = parser.parse_args()
    if args.prepare:
        fixture(args.disk)
    elif args.art_dir:
        check(args.art_dir.resolve(), args.disk.resolve())
    else:
        parser.error('--art-dir is required when checking a guest')
