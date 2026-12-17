#!/usr/bin/env python3
"""Check the original zSea menu, directory keys, zoom and fullscreen."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile
import zlib

from fixture_manifest import fixture_manifest

DESKTOP = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
ROOT = DESKTOP['ROOT']
COLORS = {'a': (239, 42, 26), 'b': (25, 221, 73), 'c': (36, 96, 244)}
CLIENT_X, CLIENT_Y = 192, 224
FIXTURES = {'a': ('ppm', 64, 87, 3), 'b': ('ppm', 64, 48, 1), 'c': ('pnm', 64, 60, 2)}

def png_chunk(kind, data):
    payload = kind + data
    return struct.pack('>I', len(data)) + payload + struct.pack('>I', zlib.crc32(payload))


def prepare(disk):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as folder:
        for name, (extension, width, height, _) in FIXTURES.items():
            image = Path(folder) / f'{name}.{extension}'
            image.write_bytes(f'P6\n{width} {height}\n255\n'.encode()
                              + bytes(COLORS[name]) * (width * height))
            manifest[f'/ZSEA/{image.name.upper()}'] = image
        mix = Path(folder) / 'mix.png'
        mix.write_bytes(b'\x89PNG\r\n\x1a\n'
                        + png_chunk(b'IHDR', struct.pack('>IIBBBBB', 2, 2, 8, 2, 0, 0, 0))
                        + png_chunk(b'IDAT', zlib.compress(bytes((0, 0, 0, 0, 240, 0, 0,
                                                                  0, 0, 240, 0, 0, 0, 240))))
                        + png_chunk(b'IEND', b''))
        manifest['/FILTER/MIX.PNG'] = mix
        pan = Path(folder) / 'pan.ppm'
        pan.write_bytes(b'P6\n640 12\n255\n'
                        + (bytes(COLORS['a']) * 11 + bytes(COLORS['b']) * 629) * 12)
        manifest['/FILTER/PAN.PPM'] = pan
        data = bytearray(builder['build_image'](manifest=manifest)[0])
        fat = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32'](data)
        directory = fat.resolve('/ZSEA')
        dates = {f'{name.upper():8}{ext.upper()}'.encode(): day
                 for name, (ext, _, _, day) in FIXTURES.items()}
        for cluster in fat.cluster_chain(directory.cluster):
            start = fat.cluster_off(cluster)
            for entry in range(start, start + fat.cluster_bytes, 32):
                day = dates.get(bytes(data[entry:entry + 11]))
                if day:
                    struct.pack_into('<H', data, entry + 24, (46 << 9) | (1 << 5) | day)
        disk.write_bytes(data)


def check(art):
    ui = DESKTOP['Desktop'](art)
    ui.click(32, 754)
    ui.click(100, 414)
    ui.click(300, 597)
    for key in ('slash', *'zsea', 'slash', 'b', 'dot', *'ppm', 'ret'):
        ui.key(key)
    ui.move(960, 640)

    def pixels(label, points, colors):
        ui.wait(label, lambda frame: DESKTOP['pixels'](frame, points) == colors)

    def panel_text(text, x, y, ink, paper='263b4c'):
        glyphs = DESKTOP['runtime']['glyph_line'](text, bytes.fromhex(ink), bytes.fromhex(paper))
        expected = tuple(tuple(glyphs[i:i + 3]) for i in range(0, len(glyphs), 3))
        points = [(CLIENT_X + x + col, CLIENT_Y + y + row)
                  for row in range(16) for col in range(len(text) * 8)]
        ui.wait(text, lambda frame: DESKTOP['pixels'](frame, points) == expected)

    middle = (CLIENT_X + 320, CLIENT_Y + 160)
    edge = (CLIENT_X + 282, CLIENT_Y + 160)
    well = (17, 25, 31)
    pixels('opens and fits the middle image', (middle, edge), (COLORS['b'], COLORS['b']))
    ui.key('i')
    panel_text('File info', 28, 56, 'ade8f4')
    panel_text('9229', 140, 112, 'e9edf2')
    panel_text('64', 140, 138, 'e9edf2')
    panel_text('48', 140, 164, 'e9edf2')
    panel_text('24', 140, 190, 'e9edf2')
    ui.key('esc')
    pixels('Esc restores the preview', (middle, edge), (COLORS['b'], COLORS['b']))
    ui.key('home')
    pixels('Home uses the original Type order', (middle,), (COLORS['c'],))
    ui.key('s')
    panel_text('Directory sorting mode:', 28, 56, 'ade8f4')
    ui.key('up')
    ui.key('ret')
    ui.key('home')
    pixels('Home opens the first image by Name', (middle,), (COLORS['a'],))
    ui.key('end')
    pixels('End opens the last image', (middle,), (COLORS['c'],))
    ui.key('pgup')
    pixels('Page Up opens the previous image', (middle,), (COLORS['b'],))
    ui.key('slash')
    pixels('Slash switches to 100 percent', (middle, edge), (COLORS['b'], well))
    ui.key('shift-equal')
    pixels('Plus increases the zoom', (middle, edge), (COLORS['b'], COLORS['b']))
    ui.key('minus')
    pixels('Minus steps back to 100 percent', (middle, edge), (COLORS['b'], well))
    ui.key('minus')
    panel_text('87%', 470, 280, 'e9edf2', '182532')
    ui.key('minus')
    panel_text('75%', 470, 280, 'e9edf2', '182532')
    ui.key('0')
    pixels('Zero restores fit', (middle, edge), (COLORS['b'], COLORS['b']))
    ui.key('ret')
    pixels('Enter opens fullscreen', ((512, 384), (130, 64)), (COLORS['b'], COLORS['b']))
    ui.key('ret')
    pixels('Enter restores the window', (middle, edge), (COLORS['b'], COLORS['b']))
    ui.key('s')
    ui.key('down')
    ui.key('down')
    ui.key('ret')
    ui.key('home')
    pixels('newest FAT modification time first', (middle,), (COLORS['a'],))
    ui.key('pgdn')
    pixels('Page Down uses FAT modification time', (middle,), (COLORS['c'],))
    ui.key('end')
    pixels('oldest FAT modification time last', (middle,), (COLORS['b'],))
    ui.key('s')
    ui.click(CLIENT_X + 64, CLIENT_Y + 165)
    ui.click(CLIENT_X + 60, CLIENT_Y + 206)
    ui.key('home')
    pixels('largest image first', (middle,), (COLORS['a'],))
    ui.key('pgdn')
    pixels('Page Down uses file size', (middle,), (COLORS['c'],))
    ui.key('s')
    ui.key('up')
    ui.key('esc')
    ui.key('end')
    pixels('Esc preserves the active mode', (middle,), (COLORS['b'],))

    def open_image(filename):
        ui.key('f3')
        for key in ('slash', *'filter', 'slash', *filename.split('.')[0], 'dot',
                    *filename.split('.')[1], 'ret'):
            ui.key(key)

    ui.key('o')
    panel_text('Options', 28, 56, 'ade8f4')
    ui.click(CLIENT_X + 341, CLIENT_Y + 126)
    ui.click(CLIENT_X + 48, CLIENT_Y + 154)
    ui.key('esc')
    pixels('Esc discards option changes', ((CLIENT_X + 16, CLIENT_Y + 58),), (well,))
    ui.key('o')
    ui.click(CLIENT_X + 265, CLIENT_Y + 101)
    ui.click(CLIENT_X + 341, CLIENT_Y + 126)
    ui.click(CLIENT_X + 48, CLIENT_Y + 154)
    ui.key('down')
    ui.key('spc')
    panel_text('[x]', 284, 171, 'ade8f4', '182532')
    ui.click(CLIENT_X + 54, CLIENT_Y + 220)
    ui.move(960, 640)
    panel_text('B.PPM', 16, 58, 'e9edf2')

    open_image('pan.ppm')
    ui.key('slash')
    left = (CLIENT_X + 16, CLIENT_Y + 160)
    pixels('100 percent starts at the first source pixel', (left,), (COLORS['a'],))
    ui.key('right')
    pixels('configured arrow step pans by eleven source pixels', (left,), (COLORS['b'],))

    open_image('mix.png')
    ui.key('0')
    blended = (CLIENT_X + 206 + 57, CLIENT_Y + 46 + 57)
    pixels('PNG bilinear filtering blends four source pixels', (blended,), ((60, 60, 60),))
    ui.key('v')
    pixels('vertical flip preserves the fraction at the midpoint', (blended,), ((60, 60, 60),))
    pixels('vertical flip reads the bottom scanline first', ((CLIENT_X + 206, CLIENT_Y + 47),),
           ((0, 238, 0),))
    ui.key('v')
    ui.key('ret')
    pixels('fullscreen also filters the scaled rows', ((320, 192),), ((60, 60, 60),))
    ui.key('ret')
    ui.key('o')
    ui.click(CLIENT_X + 48, CLIENT_Y + 177)
    ui.key('ret')
    pixels('disabling filtering restores nearest-neighbour scaling', (blended,), ((0, 0, 0),))
    ui.key('esc')
    ui.click(32, 754)
    ui.click(100, 414)
    ui.click(300, 597)
    for key in ('slash', *'filter', 'slash', *'mix', 'dot', *'png', 'ret'):
        ui.key(key)
    ui.move(960, 640)
    ui.key('o')
    panel_text('490', 284, 93, 'ade8f4', '182532')
    panel_text('11', 284, 119, 'ade8f4')
    panel_text('[x]', 284, 145, 'ade8f4')
    panel_text('[ ]', 284, 171, 'ade8f4')
    ui.key('esc')
    # MIX.PNG is smaller than PAN.PPM and last in the saved size order.
    ui.key('home')
    pixels('saved size mode puts PAN first', (middle,), (COLORS['b'],))
    ui.key('s')
    for key in ('up','up','up','ret','home'):
        ui.key(key)
    pixels('name order restores MIX before slideshow', (blended,), ((0, 0, 0),))
    ui.click(CLIENT_X + 540, CLIENT_Y + 18)
    panel_text('Slideshow active.', 16, 301, 'acbccd', '182532')
    pixels('slideshow keeps the first image while its delay is pending', (blended,), ((0, 0, 0),))
    pixels('slideshow advances after the configured delay', (middle,), (COLORS['b'],))
    ui.key('spc')
    panel_text('PgUp/PgDn Browse', 16, 301, 'acbccd', '182532')
    print('PASS: zSea menu, file information, four sort modes, zoom, fullscreen, options and filtering')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('path', type=Path)
    parser.add_argument('--prepare', action='store_true')
    args = parser.parse_args()
    if args.prepare:
        prepare(args.path)
    else:
        check(args.path)
