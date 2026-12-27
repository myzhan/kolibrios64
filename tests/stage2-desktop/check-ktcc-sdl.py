#!/usr/bin/env python3
"""Compile the upstream SDL sample and exercise the KTCC video bridge."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
animation = runpy.run_path(str(HERE / 'check-sdltest.py'))['animation']
pixels = setup['DESKTOP']['pixels']


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or
                p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN',
                      '/KOLIBRIOS/DEVELOP/TCC/LIB/LIBSDL.A')}
    manifest['/S.C'] = files['/KOLIBRIOS/DEVELOP/TCC/SAMPLES/SDLTEST.C']
    manifest['/P.C'] = HERE / 'ktcc-sdl.c'
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)
        points = ((192, 248), (511, 248), (192, 447), (511, 447), (240, 296))
        initial = ui.wait('desktop before SDL', lambda f: pixels(f, points))

        def restored():
            ui.wait('desktop restored after SDL_Quit', lambda f: pixels(f, points) == initial)

        for name in ('s', 'p'):
            library = ' -lSDL' if name == 's' else ''
            run(f'tcc -Werror -o /{name}.bin /{name}.c'+library)
            line(f'TCC: /{name}.bin')
            line('[Program exited] Status 0')
            ui.key('esc')
            restored()
        run('/s.bin')
        # SDLTest_old and the upstream KTCC demo use the same two polynomials.
        animation(ui)
        ui.key('a')
        restored()
        print('PASS guest KTCC SDL 640x480 changing gradient, fullscreen scaling and exit')

        run('/p.bin')
        red, green, blue, white = (255, 0, 0), (0, 255, 0), (0, 0, 255), (255, 255, 255)
        ui.wait('SDL clipped RGB565 blit', lambda f: pixels(f, points) == (red,) * 4 + (green,))
        ui.key('shift-a')
        ui.wait('SDL queued Shift+A and partial update',
                lambda f: pixels(f, points) == (red,) * 4 + (blue,))
        ui.click(192 + 128, 248 + 96)
        ui.move(900, 640)
        ui.wait('SDL mouse and physical palette', lambda f: pixels(f, points) == (white,) * 5)
        ui.click(500, 236)
        restored()
        print('PASS guest SDL window, palette, clipped blit, partial update, keyboard and mouse')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-sdl.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
