#!/usr/bin/env python3
"""Exercise native MP3 Info through Run and the Files picker."""

import argparse
from pathlib import Path
import runpy
import struct

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
runtime = runpy.run_path(str(HERE / 'check-runtime.py'))
desktop = runpy.run_path(str(HERE / 'demo-session.py'))
hardware = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = desktop['ROOT']
INK = bytes.fromhex('202020')
BACK = bytes.fromhex('f0f0f0')


def fixture(art):
    build = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(build, ROOT / 'user/desktop-manifest.json')
    first_frame = bytearray(bytes.fromhex('fffb9000') + bytes(413))
    first_frame[36:52] = b'Xing' + struct.pack('>III', 3, 3, 1251)
    # The first audio header straddles the scan page. A plausible header
    # in the preamble has no matching next frame and must be ignored.
    encoded_tag_size = bytes((0, 0, 39, 8))
    id3_header = b'ID3\x04\x00\x10' + encoded_tag_size
    id3_footer = b'3DI' + id3_header[3:]
    id3v1 = (b'TAG' + b'Native MP3'.ljust(30) + b'Frame Author'.ljust(30)
             + b'Kolibri Album'.ljust(30) + b'2026' + b'Test note'.ljust(28)
             + bytes((0, 7, 17)))
    prefix = id3_header + bytes(5000) + id3_footer + first_frame[:4] + bytes(4091)
    assets = {
        '/VBR.MP3': prefix + first_frame + (first_frame[:4] + bytes(413)) * 2 + id3v1,
        '/LOW.MP3': (bytes.fromhex('ffe31864') + bytes(68)) * 4,
        '/BAD.MP3': b'ID3\x04\x00\x00\x00\x00\x80\x00' + first_frame[:4],
    }
    test_files = {}
    for path, data in assets.items():
        file = art / path.lstrip('/')
        file.write_bytes(data)
        # Keep host names short while exercising the full UTF-8 picker reply.
        guest = '/VBR ' + 'я' * 132 + '.MP3' if path == '/VBR.MP3' else path
        test_files[guest] = str(file)
    image = art / 'disk.img'
    image.write_bytes(build['build_image'](manifest=test_files | files)[0])
    return image


def matches(rgb, x, y, label, ink=INK, background=BACK):
    expected = runtime['glyph_line'](label, ink, background)
    width = len(label) * 8 * 3
    start = 3 * (1024 * y + x)
    return all(rgb[start + row * 3072:start + row * 3072 + width] ==
               expected[row * width:(row + 1) * width] for row in range(16))


def check(art, bin_dir):
    art.mkdir(parents=True, exist_ok=True)
    image = fixture(art)
    with hardware['machine'](art, bin_dir, image):
        ui = desktop['Desktop'](art)
        ui.wait('desktop', lambda frame: desktop['pixels'](frame, [(14, 744)]) == ((0, 100, 0),))

        def run(argument):
            ui.click(32, 754)
            ui.click(100, 699)
            ui.wait('Run', lambda frame: matches(frame, 214, 252, 'Open a program',
                                                bytes.fromhex('ade8f4'), bytes.fromhex('182532')))
            keys = {'/': 'slash', '.': 'dot', ' ': 'spc'}
            for char in 'mp3info ' + argument:
                ui.key(keys.get(char, char))
            ui.key('ret')

        def text_at(x, y, value):
            ui.wait(value, lambda frame: matches(frame, 220 + x, 252 + y, value))

        run('/low.mp3')
        for x, y, field in ((162, 46, '2.5'), (162, 66, '3'), (162, 86, 'Joint stereo'),
                            (162, 106, '8000'), (162, 126, '8'), (162, 166, '288'),
                            (162, 186, '72'), (162, 206, '4')):
            text_at(x, y, field)
        ui.key('esc')

        run('/bad.mp3')
        text_at(18, 66, 'No complete MPEG audio frames.')
        ui.key('f3')
        ui.wait('Files picker', lambda frame: matches(frame, 396, 425, 'VBR',
                                                     bytes.fromhex('e9edf2'), bytes.fromhex('182532')))
        ui.click(420, 432)
        ui.key('ret')
        for x, y, field in ((162, 46, '1'), (162, 126, '128'), (226, 126, '(VBR)'),
                            (162, 166, '78'), (162, 206, '3'), (162, 226, '9115'),
                            (280, 46, 'ID3v1.1'), (360, 66, '7'), (360, 86, 'Native MP3'),
                            (360, 106, 'Frame Author'), (360, 146, '2026'),
                            (360, 166, '17'), (360, 186, 'Test note'), (360, 226, '2.4.0')):
            text_at(x, y, field)
        ui.key('esc')
    print('PASS: native MP3 Info, MPEG 2.5, truncated file, Files picker, Xing and both ID3 headers')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    check(args.art.resolve(), args.bin_dir.resolve())
