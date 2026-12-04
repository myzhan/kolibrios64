#!/usr/bin/env python3
"""Exercise IconEdit from the Graphics menu and decode its exported BMP."""

import argparse
from io import BytesIO
from pathlib import Path
import runpy
import struct
import tempfile
import time

from PIL import Image
from fixture_manifest import fixture_manifest

desktop = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
ROOT = desktop['ROOT']
Fat32 = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']
CLIENT_X, CLIENT_Y = 100, 124


def source():
    image = Image.new('RGB', (32, 32))
    image.putdata([(x * 7, y * 7, (x + y) * 4) for y in range(32) for x in range(32)])
    return image


def prepare(disk):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as temporary:
        scratch = Path(temporary)
        bottom_up = BytesIO()
        source().save(bottom_up, format='BMP')
        top_down = bytearray(bottom_up.getvalue())
        struct.pack_into('<i', top_down, 22, -32)
        top_down[54:] = b''.join(top_down[i:i + 96] for i in range(len(top_down) - 96, 53, -96))
        good = scratch / 'write.bmp'
        good.write_bytes(top_down)
        bad = scratch / 'bad.bmp'
        struct.pack_into('<I', top_down, 10, len(top_down) - 1)
        bad.write_bytes(top_down)
        manifest.update({'/WRITE.BMP': good, '/BAD.BMP': bad})
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def check(art, disk):
    ui = desktop['Desktop'](art)

    def click(x, y):
        ui.click(CLIENT_X + x, CLIENT_Y + y)

    def wait_pixels(label, points, colors):
        ui.move(915, 606)
        ui.wait(label, lambda frame: desktop['pixels'](frame, points) == tuple(colors))

    def preview(label, x, y, color):
        wait_pixels(label, [(CLIENT_X + 290 + x, CLIENT_Y + 12 + y)], [color])

    def type_path(value):
        ui.key('f4')
        for key in value:
            ui.key({'/': 'slash', '.': 'dot'}.get(key, key))
        ui.key('ret')

    ui.click(32, 754)
    ui.click(100, 414)                 # Graphics
    ui.click(300, 648)                 # IconEdit
    expected = source()
    preview('top-down BMP appears in the live icon preview', 3, 28, expected.getpixel((3, 28)))
    click(272, 204)
    click(8 + 8 * 5 + 2, 12 + 8 * 7 + 2)
    expected.putpixel((5, 7), (255, 255, 0))
    preview('palette color paints the enlarged grid and live icon', 5, 7, (255, 255, 0))
    ui.move(CLIENT_X + 8 + 8 * 6 + 2, CLIENT_Y + 12 + 8 * 8 + 2)
    for buttons in (2, 0):
        desktop['runtime']['monitor'](art, f'mouse_button {buttons}')
        time.sleep(.15)
    expected.putpixel((6, 8), (0, 0, 0))
    preview('right button erases a pixel', 6, 8, (0, 0, 0))
    click(300, 49 + 3 * 22 + 5)
    expected = expected.transpose(Image.Transpose.FLIP_TOP_BOTTOM)
    preview('vertical flip', 5, 24, (255, 255, 0))
    click(300, 49 + 4 * 22 + 5)
    expected = expected.transpose(Image.Transpose.FLIP_LEFT_RIGHT)
    preview('horizontal flip', 26, 24, (255, 255, 0))
    click(300, 49 + 5 * 22 + 5)
    expected = expected.transpose(Image.Transpose.ROTATE_180)
    preview('combined flip', 5, 7, (255, 255, 0))
    type_path('/bad.bmp')
    ui.key('f3')
    preview('invalid bitmap preserves the current icon', 5, 7, (255, 255, 0))
    type_path('/out.bmp')
    ui.key('f2')
    click(300, 49 + 2 * 22 + 5)
    preview('clear icon', 5, 7, (0, 0, 0))
    ui.key('f3')
    preview('saved bitmap reloads', 5, 7, (255, 255, 0))
    click(300, 49 + 6 * 22 + 5)
    point = (513, 500)
    wait_pixels('icon tiles the desktop', [point],
                [expected.getpixel(tuple(value % 32 for value in point))])
    with Image.open(BytesIO(Fat32(disk.read_bytes()).read('/OUT.BMP'))) as saved:
        assert saved.size == expected.size and saved.convert('RGB').tobytes() == expected.tobytes()
    print('PASS: IconEdit menu route, BMP loading, palette, flips, malformed input, clear, save/reload and tiled background')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('first', type=Path)
    parser.add_argument('disk', type=Path, nargs='?')
    parser.add_argument('--prepare', action='store_true')
    args = parser.parse_args()
    if args.prepare:
        prepare(args.first)
    else:
        check(args.first, args.disk)
