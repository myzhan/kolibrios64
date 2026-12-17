#!/usr/bin/env python3
"""Check GIFVIEW's original layout, frame delays, file input, clipping and interlace."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
GIF = runpy.run_path(str(HERE / 'check-kiv-gif.py'))
RED, BLUE, GREEN = (GIF[k] for k in ('RED', 'BLUE', 'GREEN'))


def pixel(rgb, x=0, y=0):
    index = ((99+y)*1024 + 55+x)*3
    return rgb[index:index+3]


def check(work, bin_dir):
    run = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
    desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk, serial = work / 'desktop.img', work / 'serial.log'
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/GIFVIEW.BIN', '/PROGRAMS/FILES.BIN')}
    header, frame = GIF['screened'], GIF['frame_data']
    movie = (header(2, 2) + frame(0, 0, 2, 2, [1]*4) + frame(1, 0, 1, 1, [2], disposal=3)
             + frame(0, 1, 2, 1, [2, 0], transparent=True, local=GIF['BLACK']+RED+GREEN+BLUE) + b';')
    wide = header(727, 9) + frame(0, 0, 727, 9, [p for y in (0, 8, 4, 2, 6, 1, 3, 5, 7)
                                                  for p in [1 + y%2]*32 + [2 - y%2]*695]) + b';'
    wide = wide[:42] + b'\x40' + wide[43:]
    for name, data in (('/SYS/MEOS.GIF', movie), ('/W.GIF', wide), ('/B.GIF', wide[:48])):
        path = work / Path(name).name
        path.write_bytes(data)
        manifest[name] = path
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    with HW['machine'](work, bin_dir, disk, serial=f'file:{serial}') as _:
        ui = desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        run(ui, 'gifview')
        ui.wait('first frame', lambda f: pixel(f) == RED)
        ui.wait('second frame', lambda f: pixel(f, 1) == BLUE)
        ui.wait('restore and transparent pixel', lambda f: pixel(f, 1) == RED and
                pixel(f, 0, 1) == GREEN and pixel(f, 1, 1) == RED)
        ui.wait('loop without extension', lambda f: pixel(f, 0, 1) == RED and pixel(f, 1) == RED)
        ui.click(593, 82)
        for key in ('slash', 'w', 'dot', 'g', 'i', 'f', 'ret'):
            ui.key(key)
        ui.wait('interlace at original origin', lambda f: all(pixel(f, 0, y) == (RED, BLUE)[y%2]
                                                             for y in range(9)))
        ui.key('right')
        ui.wait('pan 32 pixels', lambda f: pixel(f) == BLUE and pixel(f, 694) == BLUE)
        for key in ('ret', 'slash', 'b', 'dot', 'g', 'i', 'f', 'ret'):
            ui.key(key)
        ui.wait('truncated file keeps image', lambda f: pixel(f) == BLUE and pixel(f, 0, 1) == RED)
        ui.key('f3')
        ui.wait('Open file', lambda f: any(HW['runtime']['caption_at'](f, 'Open file', x, y)
                                            for x, y in ((200,204),(328,324))))
        ui.key('esc')
        ui.key('esc')
        run(ui, 'gifview /w.gif')
        ui.wait('launch path', lambda f: pixel(f) == RED and pixel(f, 0, 1) == BLUE)
        ui.key('esc')
    print('PASS GIFVIEW timed animation, frame disposal, interlace, panning, input and picker')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-gifview-test-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
