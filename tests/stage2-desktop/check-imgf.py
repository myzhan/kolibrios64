#!/usr/bin/env python3
"""Exercise the Image Filtering menu route and verify both output formats."""

import argparse
from io import BytesIO
from pathlib import Path
import runpy
import tempfile

from PIL import Image
from fixture_manifest import fixture_manifest

desktop = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
ROOT = desktop['ROOT']
Fat32 = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']
adam_rgb = runpy.run_path(str(Path(__file__).with_name('check-kiv-png.py')))['adam_rgb']
CLIENT_X, CLIENT_Y = 192, 224
SIZE = (11, 8)


def sample():
    return [(x * 20, y * 30, x * 5 + y * 11) for y in range(8) for x in range(11)]


def prepare(disk):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as directory:
        source = Path(directory) / 'sample.bmp'
        image = Image.new('RGB', SIZE)
        image.putdata(sample())
        image.save(source)
        manifest['/SAMPLE.BMP'] = source
        adam = Path(directory) / 'sample.png'
        pixels = list(map(bytes, sample()))
        adam.write_bytes(adam_rgb([pixels[i:i+SIZE[0]] for i in range(0, len(pixels), SIZE[0])]))
        manifest['/SAMPLE.PNG'] = adam
        photo = Path(directory) / 'sample.jpg'
        Image.new('RGB', SIZE, (73, 139, 196)).save(photo, progressive=True)
        manifest['/SAMPLE.JPG'] = photo
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def check(art, disk):
    ui = desktop['Desktop'](art)

    def click(x, y):
        ui.click(CLIENT_X + x, CLIENT_Y + y)

    def preview(label, x, y, color):
        point = (CLIENT_X + 56 + x * 29 + 14, CLIENT_Y + 44 + y * 29 + 14)
        ui.move(916, 605)
        ui.wait(label, lambda frame: desktop['pixels'](frame, [point]) == (color,))

    def path(key, value):
        ui.key(key)
        for ch in value:
            ui.key({'/': 'slash', '.': 'dot'}.get(ch, ch))
        ui.key('ret')

    def select(index):
        click(442 + index // 8 * 98, 48 + index % 8 * 22)
        click(230, 18)

    def verify_file(name, expected):
        with Image.open(BytesIO(Fat32(disk.read_bytes()).read(name))) as image:
            assert image.size == SIZE and list(image.convert('RGB').getdata()) == expected

    ui.click(32, 754)
    ui.click(100, 414)                  # Graphics
    ui.click(300, 674)                  # Image Filtering
    path('f4', '/sample.bmp')
    original = sample()
    index = 3 + 4 * SIZE[0]
    preview('BMP preview', 3, 4, original[index])
    path('f4', '/sample.png')
    preview('Adam7 PNG preview', 3, 4, original[index])
    gray = [((77*r + 150*g + 29*b + 128) >> 8,) * 3 for r, g, b in original]
    select(6)
    preview('grayscale preview', 3, 4, gray[index])
    path('f2', '/gray.png')
    verify_file('/GRAY.PNG', gray)

    inverted = [tuple(255 - channel for channel in pixel) for pixel in original]
    select(1)
    preview('reset before inversion uses the original', 3, 4, inverted[index])
    click(407, 18)                    # apply subsequent filters to the result
    select(8)
    mirrored = [inverted[y * 11 + 10 - x] for y in range(8) for x in range(11)]
    preview('mirror chains onto the inverted result', 3, 4, mirrored[index])
    path('f2', '/chain.bmp')
    verify_file('/CHAIN.BMP', mirrored)
    click(325, 18)
    preview('reset restores the original', 3, 4, original[index])
    path('f4', '/gray.png')
    preview('PNG reload reproduces the saved pixels', 3, 4, gray[index])
    photo = Fat32(disk.read_bytes()).read('/SAMPLE.JPG')
    with Image.open(BytesIO(photo)) as image:
        photo_pixels = list(image.convert('RGB').getdata())
    path('f4', '/sample.jpg')
    preview('progressive JPEG preview', 3, 4, photo_pixels[index])
    select(1)
    inverted_photo = [tuple(255 - channel for channel in pixel) for pixel in photo_pixels]
    preview('JPEG inversion', 3, 4, inverted_photo[index])
    path('f2', '/photo.png')
    verify_file('/PHOTO.PNG', inverted_photo)
    print('PASS: Image Filtering menu, BMP/PNG/JPEG, reset and chained filters, exact exported pixels')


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
