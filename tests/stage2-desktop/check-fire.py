#!/usr/bin/env python3
"""Exercise the native Fire and Fire2 demos through the desktop."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))
ROOT = HW['REPO']
FIRE_X, FIRE_Y = 100, 94
FIRE2_X, FIRE2_Y = 202, 197
RED_BUTTON = bytes.fromhex('9a0000')
ACTIVE_BUTTON = bytes.fromhex('365672')
FPS_DIGITS = {
    DESKTOP['runtime']['glyph_line'](digit, b'\xff' * 3, b'\x00' * 3)
    for digit in '123456789'
}


def area(rgb, x, y, width, height):
    return b''.join(rgb[start:start + width * 3]
                    for row in range(y, y + height)
                    for start in [(row * 1024 + x) * 3])


def fire_button(rgb, x):
    return area(rgb, FIRE_X + x, FIRE_Y + 5, 1, 1)


def fire_palette(rgb, channel):
    if fire_button(rgb, 31) != RED_BUTTON:
        return None
    flame = area(rgb, FIRE_X, FIRE_Y + 150, 480, 72)
    intensity = [sum(flame[offset::3]) for offset in range(3)]
    strongest = intensity[channel]
    if strongest > 30_000 and all(strongest > 2 * value
                                  for n, value in enumerate(intensity) if n != channel):
        return flame
    return None


def fire_controls(ui, launch):
    launch(ui, '/demos/fire')
    first = ui.wait('red flame', lambda frame: fire_palette(frame, 0))
    ui.wait('moving flame', lambda frame: (current := fire_palette(frame, 0))
            and current != first)
    for x, label in [(5, 'flame kernel'), (18, 'speed')]:
        for expected in [ACTIVE_BUTTON, RED_BUTTON]:
            ui.click(FIRE_X + x + 5, FIRE_Y + 11)
            ui.move(82, FIRE_Y + 11)
            ui.wait(label, lambda frame: fire_button(frame, x) == expected)
    for channel in (2, 1, 0):
        ui.click(FIRE_X + 36, FIRE_Y + 11)
        ui.move(82, FIRE_Y + 11)
        ui.wait('palette channel ' + str(channel), lambda frame: fire_palette(frame, channel))
    ui.key('esc')
    ui.wait('Fire exits on Escape', lambda frame: fire_button(frame, 31) != RED_BUTTON)


def fire2_pentagram(rgb):
    # Sample each of the five strokes seeded by the original generator.
    strokes = [
        [(64 + 2 * i, 4 + i) for i in range(12, 110, 7)],
        [(64 + i, 4 + 2 * i) for i in range(12, 90, 7)],
        [(160 + i, 196 - 2 * i) for i in range(12, 90, 7)],
        [(18 + 2 * i, 125 - i) for i in range(12, 110, 7)],
        [(18 + 2 * i, 125) for i in range(12, 130, 7)],
    ]
    for stroke in strokes:
        colors = DESKTOP['pixels'](rgb, [(FIRE2_X + x, FIRE2_Y + y) for x, y in stroke])
        if sum(r > 100 and g == b == 0 for r, g, b in colors) < len(stroke) // 2:
            return None
    return area(rgb, FIRE2_X, FIRE2_Y, 320, 200)


def fire2_controls(ui, launch):
    launch(ui, '/demos/fire2')
    first = ui.wait('red pentagram', fire2_pentagram)
    ui.wait('pentagram changes between frames',
            lambda frame: (current := fire2_pentagram(frame)) and current != first)
    ui.wait('nonzero FPS counter', lambda frame: area(frame, 416, 177, 8, 16) in FPS_DIGITS)
    ui.click(514, 161)
    ui.wait('Fire2 exits through title-bar close', lambda frame: not fire2_pentagram(frame))


def check(art, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    serial = art / 'serial.log'
    with HW['machine'](art, bin_dir, disk, serial=f'file:{serial}'):
        ui = DESKTOP['Desktop'](art)
        ui.wait('boot', lambda _: serial.exists() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        launch = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
        fire_controls(ui, launch)
        fire2_controls(ui, launch)
    print('PASS Fire animation, propagation, speed, palettes and Escape')
    print('PASS Fire2 pentagram, FPS display and title-bar close')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-fire.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve())
