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
Fat32 = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))['Fat32']
COLORS = {'a': (239, 42, 26), 'b': (25, 221, 73), 'c': (36, 96, 244)}
CLIENT_X, CLIENT_Y = 192, 224
WALL_ROW = bytes(value for x in range(8) for value in (32*x, 255-16*x, x))
FIXTURES = {'a': ('ppm', 64, 96, 3), 'b': ('ppm', 64, 48, 1), 'c': ('pnm', 64, 64, 2)}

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
        wall = Path(folder) / 'wide.ppm'
        wall.write_bytes(b'P6\n8 3\n255\n' + WALL_ROW*3)
        manifest['/WALL/WIDE.PPM'] = wall
        tall = Path(folder) / 'tall.ppm'
        tall.write_bytes(b'P6\n4 8\n255\n' + b''.join(WALL_ROW[i:i+3]*4 for i in range(0, 24, 3)))
        manifest['/WALL/TALL.PPM'] = tall
        # Allow space for replacement of a full BGRA wallpaper cache.
        data = bytearray(builder['build_image'](size_mib=42, manifest=manifest)[0])
        fat = Fat32(data)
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

    def full_image(key, name):
        # Use ratios with exact integer bounds in both the native mode
        # and its low-memory 1024x768 fallback. Include both letterbox bars.
        _, w, h, _ = FIXTURES[name]
        width = 768*w//h
        border = bytes(3*((1024-width)//2))
        expected = (border + bytes(COLORS[name])*width + border)*768
        ui.key(key)
        ui.wait(f'fullscreen {key} shows {name}', lambda frame: frame == expected)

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
    full_image('home', 'a')
    full_image('pgdn', 'b')
    full_image('end', 'c')
    full_image('pgup', 'b')
    ui.key('ret')
    pixels('Enter restores the window', (middle, edge), (COLORS['b'], COLORS['b']))
    ui.key('backslash')
    panel_text('100%', 470, 280, 'e9edf2', '182532')
    ui.key('kp_add')
    panel_text('125%', 470, 280, 'e9edf2', '182532')
    ui.key('kp_subtract')
    panel_text('100%', 470, 280, 'e9edf2', '182532')
    full_image('kp_enter', 'b')
    ui.key('kp_enter')
    pixels('keypad Enter restores 100 percent', (middle, edge), (COLORS['b'], well))
    ui.key('kp_multiply')
    pixels('keypad multiply fits to the window', (middle, edge), (COLORS['b'], COLORS['b']))
    ui.key('kp_divide')
    pixels('keypad divide restores 100 percent', (middle, edge), (COLORS['b'], well))
    ui.key('0')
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

    def open_image(filename, shortcut, folder='filter'):
        ui.key(shortcut)
        for key in ('slash', *folder, 'slash', *filename.split('.')[0], 'dot',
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

    ui.key('f3')
    panel_text('Image path', 16, 267, 'ade8f4')
    ui.key('esc')
    panel_text('B.PPM', 16, 58, 'e9edf2')
    open_image('pan.ppm', 'ctrl-o')
    ui.key('slash')
    left = (CLIENT_X + 16, CLIENT_Y + 160)
    pixels('100 percent starts at the first source pixel', (left,), (COLORS['a'],))
    ui.key('right')
    pixels('configured arrow step pans by eleven source pixels', (left,), (COLORS['b'],))

    open_image('mix.png', 'ctrl_r-o')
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
    open_image('wide.ppm', 'f3', 'wall')
    panel_text('/wall/wide.ppm', 16, 280, 'ade8f4', '182532')

    def wall_label(x=100):
        panel_text('Set as background:', x+14-CLIENT_X, 129-CLIENT_Y, 'ffffff', '909090')

    def wallpaper():
        ui.key('w')
        wall_label()

    def closed():
        panel_text('Open', 19, 12, 'e9edf2')

    def saved(width, height, mode, raster, recipe=None):
        closed()
        panel_text('Desktop background saved.', 16, 301, 'acbccd', '182532')
        volume = Fat32((art/'disk.img').read_bytes(), long_names=True)
        raw = volume.read('/K64BG.BIN')
        assert raw[:12] == struct.pack('<4sHHI', b'KBG1', width, height, mode), raw[:12]
        assert raw[12:] == raster, 'wallpaper pixels'
        ini = volume.read('/SETTINGS/SYSTEM.INI')
        if recipe:
            assert b'bg_param=' + recipe + b'__/wall/wide.ppm' in ini
        else:
            assert b'/wall/' not in ini, 'KIV would overwrite the composed frame'

    row = [WALL_ROW[i:i+3][::-1] + b'\0' for i in range(0, len(WALL_ROW), 3)]
    wallpaper()
    panel_text('Tiled', 122-CLIENT_X, 151-CLIENT_Y, '000000', 'ffff80')
    # Drag the independent window. Focusing the viewer and reopening
    # the tool must activate that same window, not spawn another one.
    ui.drag((155,112),(545,112))
    ui.move(910,500)
    wall_label(490)
    ui.click(248,210)
    panel_text('Wall', 580, 12, 'e9edf2')
    ui.key('w')
    wall_label(490)
    # The moved OK button is inside the main window's rectangle.
    # It must be above the main toolbar after W reactivates the worker.
    panel_text('OK', 524-CLIENT_X, 240-CLIENT_Y, '000000', 'dddddd')
    ui.click(778,112)
    ui.move(910,500)
    panel_text('Wall', 580, 12, 'e9edf2')
    wallpaper()
    ui.key('esc')
    panel_text('/wall/wide.ppm', 16, 280, 'ade8f4', '182532')
    closed()
    assert not any(e.name == 'K64BG.BIN' for e in Fat32((art/'disk.img').read_bytes()).root())
    ui.click(CLIENT_X+600, CLIENT_Y+18)
    wall_label()
    ui.key('ret')
    saved(8, 3, 1, b''.join(row)*3, b'\\T')
    wallpaper()
    ui.key('down')
    ui.key('ret')
    saved(8, 3, 3, b''.join(row)*3, b'\\S')
    wallpaper()
    ui.key('down')
    ui.key('tab')
    ui.key('right')
    ui.key('ret')
    saved(1024, 768, 3, b''.join(c*256 for c in row[4:])*768)
    wallpaper()
    ui.click(310,183)
    ui.click(139,246)
    saved(1024, 768, 3, b''.join(c*256 for c in row[:4])*768)
    wallpaper()
    ui.click(150,216)
    ui.key('c')
    pixels('ColorDialog hue strip', ((215,204),), ((255,0,0),))
    ui.click(215,204)
    ui.key('ret')
    pixels('custom inscribe fill', ((334,244),), ((255,0,0),))
    ui.key('ret')
    bars = bytes((0,0,255,0))*(1024*192)
    saved(1024, 768, 3, bars + b''.join(c*128 for c in row)*384 + bars)
    # Browse while the worker is still open. OK must act on the newly
    # displayed picture and use the bottom three lines of this tall image.
    wallpaper()
    ui.click(610,210)
    ui.key('pgup')
    panel_text('TALL.PPM', 16, 58, 'e9edf2')
    ui.key('w')
    wall_label()
    ui.click(142,195)
    ui.click(330,204)
    ui.key('ret')
    saved(1024, 768, 3, b''.join(c*(1024*256) for c in row[-3:]))
    print('PASS: zSea menu, file information, four sort modes, zoom, fullscreen, options, filtering and wallpaper modes')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('path', type=Path)
    parser.add_argument('--prepare', action='store_true')
    args = parser.parse_args()
    if args.prepare:
        prepare(args.path)
    else:
        check(args.path)
