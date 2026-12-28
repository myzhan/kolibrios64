#!/usr/bin/env python3
"""Exercise ScrV and FillScr through the native Run application."""

import argparse
from pathlib import Path
import runpy
import tempfile
import time

from fixture_manifest import fixture_manifest


DESKTOP = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
ROOT = DESKTOP['ROOT']
PIXELS = DESKTOP['pixels']


def prepare(disk):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    screen = bytearray(6912)
    screen[0] = screen[2048 + 256] = 0x80
    screen[6144] = 0x40 | (6 << 3) | 1
    screen[6144 + 8 * 32] = 0x80 | (3 << 3) | 2
    with tempfile.TemporaryDirectory() as directory:
        for name, data in {
            'SCREEN.S': screen,
            'WITH HEADER.$C': bytes(17) + screen,
            'BAD.SCR': screen + b'!' * 19,
        }.items():
            fixture = Path(directory) / name
            fixture.write_bytes(data)
            manifest['/' + name] = fixture
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def check(art):
    ui = DESKTOP['Desktop'](art)

    def run(command):
        ui.open_run()
        special = {' ': 'spc', '/': 'slash', '.': 'dot', '$': 'shift-4',
                   ',': 'comma', '"': 'shift-apostrophe'}
        for char in command:
            ui.key(special.get(char, char))
        ui.key('ret')
        ui.move(970, 650)

    points = [(420, 150), (600, 150), (420, 600), (600, 600)]
    # The four FillScr samples lie outside ScrV. Check inside its client as
    # well, including after the invalid-file message, to verify Escape.
    desktop = points + [(210, 160), (250, 200)]
    asset = (ROOT/'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    runtime = DESKTOP['runtime']
    # A temporary window at (320, 320) can cover both lower samples while
    # leaving wait_classic_desktop's icon and taskbar checks untouched.
    expected = tuple(tuple(asset[i:i+3][::-1]) for x, y in desktop for i in [4*(1024*y+x)])
    baseline = expected[:len(points)]

    def restored(image):
        return PIXELS(image, desktop) == expected

    runtime['wait_classic_desktop'](art, 'scrv-boot.ppm', asset)
    ui.wait('unobstructed desktop wallpaper', restored)

    def locate_screen(image):
        for y in range(24, 60):
            for x in range(13, 27):
                if PIXELS(image, [(x, y), (x + 1, y), (x, y + 65), (x+1, y+65)]) == (
                        (0, 0, 255), (255, 255, 0), (176, 0, 0), (176, 0, 176)):
                    return x, y

    run('scrv /screen.s')
    origin = ui.wait('raw ZX Spectrum pixels', locate_screen)

    def static_phase(image):
        assert locate_screen(image) == origin, 'ScrV changed its FLASH phase'
        return True

    for _ in range(5):
        time.sleep(.13)
        ui.wait('stable FLASH phase', static_phase)
    ui.key('esc')
    ui.wait('ScrV Escape', restored)

    run('scrv "/with header.$c"')
    assert ui.wait('Hobeta header skipped', locate_screen) == origin
    ui.key('esc')
    ui.wait('close Hobeta viewer', restored)

    run('scrv /bad.scr')
    message = runtime['glyph_line']('Open a 6912-', bytes(3), b'\xff' * 3)
    x, y = origin
    row_bytes = len('Open a 6912-') * 24
    offsets = [(1024 * (y + row) + x) * 3 for row in range(16)]
    ui.wait('invalid screen size', lambda image: b''.join(
        image[start:start+row_bytes] for start in offsets) == message)
    ui.key('esc')
    ui.wait('restored desktop', restored)

    colors = ((255, 0, 0), (0, 255, 0), (0, 0, 255), (255, 255, 255))
    run('/sys/media/fillscr 255,0,0, 0,255,0, 0,0,255, 255,255,255')
    ui.wait('stretched RGB tile', lambda image: PIXELS(image, points) == colors)
    run('fillscr 256,0,0')
    assert ui.wait('invalid component preserves tile', lambda image: PIXELS(image, points)) == colors
    run('fillscr rnd')
    ui.wait('random tile', lambda image: PIXELS(image, points) not in (baseline, colors)
            and len(set(PIXELS(image, points))) == len(points))
    print('PASS: ScrV raw and Hobeta screens, Escape and validation; FillScr RGB and random tiles')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('path', type=Path)
    parser.add_argument('--prepare', action='store_true')
    args = parser.parse_args()
    (prepare if args.prepare else check)(args.path)
