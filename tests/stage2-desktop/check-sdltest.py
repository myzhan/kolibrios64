#!/usr/bin/env python3
"""Run the two SDL demos and exercise indexed palette and input changes."""
import argparse
from pathlib import Path
import runpy
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
tools = runpy.run_path(str(HERE/'check-cmm-tools.py'))
setup = tools['setup']
runtime = setup['RUNTIME']
ROOT = setup['ROOT']


def animation(ui):
    # The old test varies h every frame. Recover h from blue, then verify
    # both quadratic terms at points away from the cursor and frame edges.
    first = None
    deadline = time.monotonic()+30
    while time.monotonic() < deadline:
        try:
            w, h, rgb = runtime['parse_ppm'](runtime['capture'](ui.art, name='demo.ppm'))
        except (OSError, ValueError):
            continue
        if (w, h) != (2048, 1536):
            continue
        phase = rgb[2]
        for x,y in ((16, 32), (160, 112), (320, 192), (496, 416), (624, 464)):
            index = 3*((y*2)*w + x*2)
            a,b = x*5//8,y*5//8
            if tuple(rgb[index:index+3]) != ((a*a//256+3*b+phase)&255, (b*b//256+a+phase)&255, phase):
                break
        else:
            if first is not None and phase != first:
                return
            first = phase
    raise ValueError('no changing fullscreen SDLTest_old gradient')


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    disk = work/'test.img'
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/SDLTEST.BIN')}
    disk.write_bytes(builder['build_image'](40, manifest, include_roms=False)[0])
    with setup['machine'](work/'guest', bin_dir, disk) as ui:
        pixels = setup['DESKTOP']['pixels']
        samples = ((192,248),(511,248),(192,447),(511,447))
        initial = ui.wait('desktop', lambda f: pixels(f,samples))

        def restored():
            ui.wait('desktop restored', lambda f: pixels(f,samples)==initial)

        tools['launch'](ui,'sdltest')
        ui.wait('original SDLTest black 320x200 surface',
                lambda f: pixels(f,samples)==((0,0,0),)*4 and
                          pixels(f,[(512,448)])[0]!=(0,0,0))
        ui.key('a')
        restored()
        tools['launch'](ui,'sdltest palette')
        swatches = [(202+20*(i%16),254+200*(i//16)//16) for i in range(256)]

        def color(index):
            return ((index&15)*17,(index>>4)*17,255-index)

        colors = [color(i) for i in range(256)]
        ui.wait('all palette entries',lambda f: pixels(f,swatches)==tuple(colors))
        ui.key('spc')
        colors = colors[1:]+colors[:1]
        ui.wait('palette cycling',lambda f: pixels(f,swatches)==tuple(colors))
        ui.click(*swatches[51])
        ui.move(900,640)
        colors[51] = (255,255,255)
        ui.wait('mouse event changes one palette entry',lambda f: pixels(f,swatches)==tuple(colors))
        ui.click(500,236)
        restored()
        tools['launch'](ui,'sdltest old')
        animation(ui)
        ui.key('esc')
        restored()
    print('PASS SDLTest 8-bit surface, palette updates, mouse, key, close and SDLTest_old 32-bit fullscreen animation')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-sdl-', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
