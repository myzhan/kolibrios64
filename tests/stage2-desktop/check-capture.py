#!/usr/bin/env python3
"""Capture and decode an actual guest BMP and PNG from the FAT32 image."""

import argparse
from io import BytesIO
from pathlib import Path
import runpy
import time

from PIL import Image

runtime = runpy.run_path(str(Path(__file__).with_name('check-runtime.py')))
native = runpy.run_path(str(Path(__file__).with_name('check-native.py')))
monitor = runtime['monitor']
crop = runtime['crop']
glyph_line = runtime['glyph_line']
BACK = bytes.fromhex('182532')
TITLE = bytes.fromhex('ade8f4')
MUTED = bytes.fromhex('acbccd')


def check(art, disk):
    def wait(label, probe, timeout=20):
        until = time.monotonic() + timeout
        while time.monotonic() < until:
            result = probe()
            if result:
                return result
            time.sleep(0.15)
        raise ValueError(f'missing expected output in {label}')

    serial = art / 'serial.log'
    wait('boot', lambda: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
    wait('scanout', lambda: runtime['parse_ppm'](
        runtime['capture'](art, name='capture-scanout.ppm'))[:2] == (2048, 1536))
    initial = runtime['logical_capture'](art, 'capture-initial.ppm')

    mouse_x, mouse_y = 517, 387

    def click(x, y):
        nonlocal mouse_x, mouse_y
        while (mouse_x, mouse_y) != (x, y):
            dx = min(127, max(-127, x - mouse_x))
            dy = min(127, max(-127, y - mouse_y))
            monitor(art, f'mouse_move {dx} {dy}')
            mouse_x += dx
            mouse_y += dy
            time.sleep(0.05)
        for button in (1, 0):
            monitor(art, f'mouse_button {button}')
            time.sleep(0.18)

    def key(name):
        monitor(art, f'sendkey {name} 30')
        time.sleep(0.16)

    def has_text(image, x, y, value, ink):
        return crop(image, x, y, len(value) * 8, 16) == glyph_line(value, ink, BACK)

    def frame(name, probe, timeout=20):
        return wait(name, lambda: probe(runtime['logical_capture'](art, f'capture-{name}.ppm')),
                    timeout=timeout)

    font=(runtime['REPO']/'user/charsets/fonts/Unicode-8x16.raw').read_bytes()
    def easy_status(image,value):
        # Original C-- window at (screen.w-400, screen.h/3), 24px title.
        pixels=crop(image,642,333,len(value)*8,16)
        bg=pixels[:3]
        return all((pixels[i*3:i*3+3]!=bg)==bool(on) for i,on in enumerate(
            font[16*c+y]&(1<<x) for y in range(16) for c in value.encode() for x in range(8)))

    def open_app(row, title):
        click(32, 754)
        click(100, 570)
        click(300, row)
        if title=='EasyShot':
            frame(title, lambda image: easy_status(image,'Ready.'))
        else:
            frame(title, lambda image: has_text(image, 216, 242, title, TITLE))

    open_app(648, 'Screenshooter')
    key('down')
    key('ret')
    frame('preview', lambda image: has_text(image, 216, 260, 'Preview ready. Press F2 to save.', MUTED)
          and crop(image, 216 + 8, 286 + 6, 1, 1) == crop(initial, 32, 24, 1, 1))
    key('f2')
    frame('bmp-saved', lambda image: has_text(image, 216, 260, '/SHOT0001.BMP', MUTED), timeout=60)
    key('esc')
    frame('bmp-closed', lambda image: not has_text(image, 216, 242, 'Screenshooter', TITLE))
    print('PASS: Screenshooter hides itself, captures a preview and saves a numbered BMP')

    open_app(674, 'EasyShot')
    key('ret')
    frame('png-saved', lambda image: easy_status(image,'/EASY0001.PNG'), timeout=60)
    key('f2')
    frame('record-enable', lambda image: easy_status(image,'Recording desktop frames'))
    frame('record-save', lambda image: easy_status(image,'/EASY0002.PNG'), timeout=60)
    key('f2')
    frame('record-disable', lambda image: easy_status(image,'Ready.'))
    click(858,311)
    frame('settings', lambda image: crop(image,730,440,80,1)==bytes.fromhex('ffffff')*80)
    click(930,446)
    def picker(image):
        rgb=runtime['parse_ppm'](image)[2]
        return any(runtime['caption_at'](rgb,'Choose folder',x,y)
                   for x,y in ((200,204),(328,324),(328,320)))
    frame('folder-picker',picker)
    key('f4')
    frame('folder-chosen',lambda image:not picker(image) and easy_status(image,'Ready.'))
    click(673,445)
    key('end')
    key('z')
    key('ret')
    frame('missing-path',lambda image:easy_status(image,'Saving directory not found'))
    key('backspace')
    for ch in 'programs':
        key(ch)
    click(830,391)  # reduce delay to zero
    click(684,312)
    frame('custom-path', lambda image: easy_status(image,'/programs/scr_1.png'),timeout=60)
    key('ret')
    frame('next-path', lambda image: easy_status(image,'/programs/scr_2.png'),timeout=60)
    key('esc')

    volume = native['Fat32'](disk.read_bytes())
    for path in ('/PROGRAMS/SCR_1.PNG','/PROGRAMS/SCR_2.PNG'):
        with Image.open(BytesIO(volume.read(path))) as image:
            assert image.size==(1024,768)
            image.verify()
    for file, kind in (('/SHOT0001.BMP', 'BMP'), ('/EASY0001.PNG', 'PNG'), ('/EASY0002.PNG', 'PNG')):
        blob = volume.read(file)
        with Image.open(BytesIO(blob)) as image:
            if image.format != kind or image.size != (1024, 768):
                raise ValueError(f'invalid image header for {file}')
            image.verify()
        with Image.open(BytesIO(blob)) as image:
            rgb = image.convert('RGB')
            points = [(32, 24), (25, 23), (55, 20), (990, 690), (15, 420)]
            if file != '/EASY0002.PNG':
                points.append((680, 308) if kind=='PNG' else (400, 300))  # the manual capture must hide its own window
            for x, y in points:
                if bytes(rgb.getpixel((x, y))) != crop(initial, x, y, 1, 1):
                    raise ValueError(f'{file} differs from the logical desktop at ({x}, {y})')
    native['check_mirrors'](volume)
    print('PASS: EasyShot manual and periodic PNGs, decoded full-size pixels, FAT mirrors')

    # Non-aligned width forces BMP row padding. The final PNG block can
    # contain a partial batch, and both files must retain the right and bottom edges.
    def launch(command):
        key('meta_l-r')
        time.sleep(.4)
        for char in command:
            key('spc' if char == ' ' else char)
        key('ret')
        time.sleep(.7)

    def saved(path):
        try:
            return native['Fat32'](disk.read_bytes()).read(path)
        except native['Fat32Error']:
            return None

    for index, (width, height) in enumerate(((801, 601), (1367, 793)), start=2):
        launch(f'cropflat logical xs{width} ys{height}')
        launch('scrshoot')
        key('down')
        key('ret')
        time.sleep(.8)
        key('f2')
        bmp = wait('odd BMP', lambda: saved(f'/SHOT{index:04}.BMP'), timeout=60)
        key('esc')
        launch('easyshot')
        key('ret')
        png = wait('odd PNG', lambda: saved(f'/EASY{index+1:04}.PNG'), timeout=60)
        key('esc')
        for blob, kind in ((bmp, 'BMP'), (png, 'PNG')):
            with Image.open(BytesIO(blob)) as image:
                if image.size != (width, height) or image.format != kind:
                    raise ValueError(f'wrong {kind} dimensions or format: {image.size}')
                image.verify()
        with Image.open(BytesIO(bmp)) as a, Image.open(BytesIO(png)) as b:
            # Exclude live task buttons, clock and CPU meter.
            for rect in ((0, 0, width, height-28), (0, height-28, 72, height)):
                if a.crop(rect).tobytes() != b.crop(rect).tobytes():
                    raise ValueError(f'odd PNG and BMP differ in {rect}')
        native['check_mirrors'](native['Fat32'](disk.read_bytes()))
        print(f'PASS: {width}x{height} BMP padding, PNG final row and decoded pixels')


    key('ctrl-print')
    direct=wait('direct hotkey',lambda: saved('/EASY0005.PNG'),timeout=60)
    with Image.open(BytesIO(direct)) as image:
        assert image.size==(1367,793)
        image.verify()
    print('PASS: Ctrl+Print Screen direct PNG at current resolution')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    parser.add_argument('disk', type=Path)
    args = parser.parse_args()
    try:
        check(args.art_dir.resolve(), args.disk.resolve())
    except (OSError, ValueError, native['Fat32Error']) as error:
        parser.exit(1, f'FAIL: {error}\n')
