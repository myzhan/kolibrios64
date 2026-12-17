#!/usr/bin/env python3
"""Open the classic Game Center and launch Game 15 from the Logical group."""
import argparse
from fixture_manifest import fixture_manifest
from pathlib import Path
import runpy
import tempfile

helpers = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))


def prepare_custom(disk):
    root = helpers['ROOT']
    builder = runpy.run_path(str(root / 'tools/build-fat32-image.py'))
    entries = fixture_manifest(builder, root / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as tmp:
        ini = Path(tmp) / 'games.ini'
        ini.write_bytes(b'[Config]\r\ntitle=Custom Game Center\r\ndefault_icon=35\r\n'
                        b'[Favorites]\r\nRead example=/PROGRAMS/TINYPAD.BIN|/EXAMPLE.ASM,34\r\n'
                        b'Numbers=games/numbers,25\r\nFoxHunt=games/foxhunt,14\r\n')
        entries['/SETTINGS/GAMES.INI'] = str(ini)
        image, _ = builder['build_image'](manifest=entries)
        disk.write_bytes(image)


def check_custom(art):
    d = helpers['Desktop'](art)
    d.click(32, 754)
    d.click(100, 596)
    palette = ((240, 240, 240),)
    d.wait('custom panel', lambda rgb: helpers['pixels'](rgb, [(145, 285)]) == palette)
    for key, name, xy, colors in (
        ('end', 'FoxHunt', [(105, 154), (115, 164)], ((0, 0, 51), (221, 221, 255))),
        ('left', 'FindNumbers', [(300, 213), (302, 216)], ((12, 255, 12), (175, 255, 175))),
    ):
        d.key(key)
        d.key('ret')
        d.wait(name + ' relative path', lambda rgb: helpers['pixels'](rgb, xy) == colors)
        d.key('esc')
        d.wait(name + ' closed', lambda rgb: helpers['pixels'](rgb, xy) != colors)
    d.key('home')
    d.key('ret')
    d.wait('INI program and argument', lambda rgb: helpers['editor_title'](rgb, '/EXAMPLE.ASM'))
    print('PASS: custom FAT32 catalogue, short scrollbar and native path with an argument')


def check(art):
    d = helpers['Desktop'](art)
    reference = (helpers['ROOT'] / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    sample = [(30, 400), (380, 270), (420, 280)]
    base = tuple(tuple(reference[i:i+3][::-1]) for x,y in sample for i in [(1024*y+x)*4])
    desktop = lambda rgb: helpers['pixels'](rgb, sample) == base
    d.wait('desktop', desktop)
    d.click(32,754)
    d.click(100,596)
    icon = (helpers['ROOT'] / 'user/syspanel/gameicons.bgrx').read_bytes()[:4096]
    pixels = tuple(tuple(icon[i:i+3][::-1]) for i in range(0,4096,4))
    xy = [(137+31+x,216+66+y) for y in range(32) for x in range(32)]
    d.wait('first Game Center icon', lambda rgb: helpers['pixels'](rgb,xy) == pixels)
    d.key('end')
    for _ in range(8):
        d.key('left')
    d.key('ret')
    d.wait('Game 15 launched from Logical section', lambda rgb:
           helpers['pixels'](rgb,[(219,235),(408,424)]) == ((40,195,20),(170,187,204)))
    d.click(462,211)
    d.key('esc')
    d.wait('desktop after both windows close', desktop)
    print('PASS: Game Center menu, original artwork, scrolling and launching 15')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    parser.add_argument('--prepare-custom', action='store_true')
    parser.add_argument('--custom', action='store_true')
    args = parser.parse_args()
    fn = prepare_custom if args.prepare_custom else check_custom if args.custom else check
    fn(args.art_dir.resolve())
