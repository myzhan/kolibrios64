#!/usr/bin/env python3
"""Crop scrolled image pixels and animation frames in the native C-- editor."""
import argparse
from io import BytesIO
from pathlib import Path
import runpy
import tempfile
import time

from PIL import Image

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
SETUP = runpy.run_path(str(HERE / 'check-setup.py'))
ROOT = SETUP['ROOT']
FS = runpy.run_path(str(HERE.parent / 'stage2-fs/fat32_model.py'))
DARK = bytes.fromhex('1d1d1d')
EDGE = bytes.fromhex('18a2cc')


def pixel(frame, x, y):
    start = 3 * ((138 + y) * 1024 + 275 + x)
    return frame[start:start + 3]


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    source = Image.new('RGBA', (700, 560), (4, 5, 6, 127))
    for y in range(120):
        for x in range(120):
            source.putpixel((x, y), (x, y, 77, (x + y) % 256))
    source.save(work / 'crop.png')
    first = Image.new('RGB', (32, 16), (240, 10, 20))
    second = Image.new('RGB', first.size, (20, 80, 220))
    first.save(work / 'pair.gif', save_all=True, append_images=[second], duration=250)
    manifest['/CROP.PNG'] = work / 'crop.png'
    manifest['/PAIR.GIF'] = work / 'pair.gif'
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    guest = work / 'vm'
    with SETUP['machine'](guest, bin_dir, disk) as ui:
        run = SETUP['AC97SND']['run_command']
        run(ui, 'imgedit /crop.png')
        ui.wait('source image', lambda f: pixel(f, 0, 0) == bytes((0, 0, 77)))
        ui.key('right')
        ui.key('down')
        ui.wait('scrolled origin', lambda f: pixel(f, 0, 0) == bytes((25, 25, 77)))
        ui.click(171, 346)
        ui.drag((336, 181), (286, 146))
        ui.move(955, 672)
        ui.wait('reverse drag', lambda f: pixel(f, 11, 8) == pixel(f, 61, 43) == EDGE)
        ui.key('esc')
        ui.wait('cancel retains original', lambda f: pixel(f, 11, 8) == bytes((36, 33, 77)))
        ui.key('ctrl-k')
        ui.click(286, 146)
        ui.key('right')
        ui.move(311, 181)
        for button in (2, 0):
            SETUP['RUNTIME']['monitor'](guest, f'mouse_button {button}')
            time.sleep(.15)
        ui.move(955, 672)
        ui.wait('extend after pan', lambda f: SETUP['MATCH'](
            f, 338, 109, '36,33  51x36', bytes.fromhex('bebebe'), bytes.fromhex('242424')))
        ui.key('ret')
        ui.wait('crop applied', lambda f: pixel(f, 0, 0) == bytes((36, 33, 77))
                and pixel(f, 50, 35) == bytes((86, 68, 77))
                and pixel(f, 51, 35) == pixel(f, 50, 36) == DARK)
        ui.key('ctrl-s')
        ui.click(365, 116)
        ui.click(550, 116)
        ui.wait('save dialog', lambda f: any(SETUP['RUNTIME']['caption_at'](
            f, 'Save file', x, y) for x, y in ((200, 204), (328, 324), (328, 320))))
        ui.key('ret')

        def exported(_):
            try:
                return FS['Fat32'](disk.read_bytes(), long_names=True).read('/CROP_IEP.PNG')
            except FS['Fat32Error']:
                return None

        with Image.open(BytesIO(ui.wait('saved crop', exported))) as saved:
            assert saved.size == (51, 36)
            assert saved.convert('RGBA').tobytes() == source.crop((36, 33, 87, 69)).tobytes()
        assert FS['Fat32'](disk.read_bytes()).read('/CROP.PNG') == (work / 'crop.png').read_bytes()
        ui.key('esc')
        ui.wait('editor closed', lambda f: pixel(f, 0, 0) != bytes((36, 33, 77)))

        run(ui, 'imgedit /pair.gif')
        ui.wait('first frame', lambda f: pixel(f, 0, 0) == bytes((240, 10, 20)))
        ui.key('pgdn')
        ui.wait('second frame', lambda f: pixel(f, 0, 0) == bytes((20, 80, 220)))
        ui.key('ctrl-k')
        ui.click(283, 142)
        ui.click(682, 116)
        ui.wait('one-pixel second frame', lambda f: pixel(f, 0, 0) == bytes((20, 80, 220))
                and pixel(f, 1, 0) == pixel(f, 0, 1) == DARK)
        ui.key('pgup')
        ui.wait('one-pixel first frame', lambda f: pixel(f, 0, 0) == bytes((240, 10, 20))
                and pixel(f, 1, 0) == pixel(f, 0, 1) == DARK)
        ui.key('esc')
    print('PASS ImgEdit crop, cancel, pan, alpha export, one-pixel multi-frame selection')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-imgedit.', dir='/tmp') as tmp:
        check(Path(tmp), options.bin_dir.resolve())
