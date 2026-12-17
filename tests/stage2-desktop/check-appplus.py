#!/usr/bin/env python3
"""Exercise the additional software panel with and without a distribution directory."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
h = runpy.run_path(str(here / 'demo-session.py'))
ftp = runpy.run_path(str(here / 'check-ftpc.py'))
root = h['ROOT']


def prepare(path, choose=False):
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, root/'user/desktop-manifest.json')
    # This case starts without a distribution and binds the selected folder.
    manifest = {name: source for name, source in manifest.items()
                if not name.upper().startswith('/KOLIBRIOS/')}
    if not choose:
        path.write_bytes(builder['build_image'](manifest=manifest)[0])
        return
    with tempfile.TemporaryDirectory() as tmp:
        ini = Path(tmp)/'extra.ini'
        ini.write_text('[Config]\ntitle=External software\nwin_width=600\ncell_w=73\ncell_h=71\n'
                       '[Programs]\nSample=/k/PROGRAMS/EXAMPLE.BIN,54\n'
                       'Editor=/kolibrios/PROGRAMS/TINYPAD.BIN|/EXAMPLE.ASM,9\n')
        manifest['/SETTINGS/APP_PLUS.INI'] = str(ini)
        manifest['/000DIR/IGNORE.TXT'] = str(ini)
        manifest['/000DIR/SUB/IGNORE.TXT'] = str(ini)
        path.write_bytes(builder['build_image'](manifest=manifest)[0])


def check(art, choose, volume):
    d = h['Desktop'](art)
    def shortcut():
        d.click(237,94)
        d.click(237,94)
        d.move(815,522)
    def icon(number, x, y, label):
        # Obtain the exact original icon pixels independently of panel layout.
        icons = (root/'user/syspanel/gameicons.bgrx').read_bytes()
        index = (root/'user/syspanel/games.inc').read_text().split('icon_offsets:\n')[1].splitlines()
        tile = int(index[number].split()[1]) * 4096
        expected = tuple(tuple(icons[tile+i:tile+i+3][::-1]) for i in range(0,4096,4))
        points = [(x+i,y+j) for j in range(32) for i in range(32)]
        d.wait(label,lambda f:h['pixels'](f,points)==expected)
    shortcut()
    if volume:
        icon(46,162,282,'stock panel directly after discovering volume 1')
        d.key('home');d.key('ret')
        d.wait('launch external native binary',lambda f:h['pixels'](f,[(122,135),(120,135)])==
               ((34,68,102),(255,255,255)))
        print('PASS: APP+ detects /kolibrios on the second FAT32 volume and executes its native file')
        return
    # Both buttons' fills differ from the desktop and the stock panel.
    d.wait('distribution missing',lambda f:h['pixels'](f,[(257,344),(257,381)])==
           ((181,215,241),(216,216,216)))
    if choose:
        d.key('ret')       # open the stock folder picker, then select volume root
        d.wait('folder chooser',lambda f:h['pixels'](f,[(322,347),(322,393)])==((24,37,50),(48,75,101)))
        text = runpy.run_path(str(here/'check-runod.py'))['text']
        d.key('alt-f2')
        d.key('ret')
        d.wait('name order', text('000DIR',396,385,'e9edf2','304b65'))
        d.key('ret')
        d.wait('folder before regular file', text('SUB',396,385,'e9edf2','304b65'))
        d.key('end')
        d.wait('only folders selectable', text('SUB',396,385,'e9edf2','304b65'))
        d.key('alt-f3')
        d.wait('folder filter', text('Folders only',520,414,'e9edf2','304b65'))
        d.key('esc')
        d.key('backspace')
        d.wait('return to volume root', text('000DIR',396,385,'e9edf2','304b65'))
        d.key('f4')
        icon(54,162,282,'custom panel after binding root')
        d.key('home');d.key('ret')
        d.wait('launch native program through /k',lambda f:h['pixels'](f,[(122,135),(120,135)])==
               ((34,68,102),(255,255,255)))
        d.key('esc')
        d.key('right');d.key('ret')
        d.wait('launch editor through /kolibrios with argument',
               lambda f:h['editor_title'](f,'/EXAMPLE.ASM'))
        d.key('esc');d.key('esc')
        shortcut()
        icon(54,162,282,'binding remains available on APP+ relaunch')
    else:
        d.key('tab');d.key('ret')
        icon(46,162,282,'stock zSea icon at configured 73-pixel cell width')
        icon(62,527,282,'stock EasyShot icon in sixth cell')
        d.key('end');d.key('ret')
        message = 'Left/Right Drive'
        glyphs = h['runtime']['glyph_line'](message, bytes.fromhex('acbccd'), bytes.fromhex('182532'))
        points = [(344+x, 470+y) for y in range(16) for x in range(len(message)*8)]
        pixels = tuple(tuple(glyphs[i:i+3]) for i in range(0, len(glyphs), 3))
        d.wait('CD Tray controls', lambda f:h['pixels'](f, points) == pixels)
        d.key('esc')
        d.key('end');d.key('left');d.key('ret')
        d.wait('FTPC login',lambda f:ftp['rendered'](f,ftp['login'],3,7,'Username:',0x333333,0xe6e6e6))
    print('PASS: APP+ '+('folder chooser, both aliases, native program argument and relaunch' if choose
                           else 'stock warning, compact catalog, original icons, CD Tray and FTPC launch'))


if __name__ == '__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('path',type=Path)
    parser.add_argument('--prepare',action='store_true')
    parser.add_argument('--choose',action='store_true')
    parser.add_argument('--volume',action='store_true')
    args=parser.parse_args()
    if args.prepare: prepare(args.path, args.choose)
    else: check(args.path,args.choose,args.volume)
