#!/usr/bin/env python3
"""Compile both original demos/SDL programs with guest KTCC and compare SDLTest."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE/'check-setup.py'))
ktcc = runpy.run_path(str(HERE/'check-ktcc.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
animation = runpy.run_path(str(HERE/'check-sdltest.py'))['animation']
pixels = setup['DESKTOP']['pixels']
SDK = '/KOLIBRIOS/DEVELOP/TCC/'
NATIVE = '/SYS/DEMOS/SDLTEST'
LIB = SDK+'LIB/LIBSDL.A'


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/SYS/TERMINAL', SDK+'TCC', LIB, NATIVE)}
    manifest.update({p: v for p, v in files.items() if p.startswith(SDK+'INCLUDE/')})
    demos = []
    for name, source in [('sdltest', 'SDLTest.c'), ('sdlold', 'SDLTest_old.c')]:
        recipe = SDK+'BUILD/'+name.upper()+'.RSP'
        path = SDK+'SDLTEST/'+source.upper()
        manifest[recipe] = files[recipe]
        manifest[path] = files[path]
        assert Path(files[path]).read_bytes() == (ROOT/'user/sdltest/upstream'/source).read_bytes()
        demos.append((name, recipe, path))

    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work/'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True, memory=256):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)
        points = ((192, 248), (511, 248), (192, 447), (511, 447), (332, 364))
        background = ui.wait('desktop before SDL', lambda f: pixels(f, points))

        def restored():
            ui.wait('desktop restored after SDL', lambda f: pixels(f, points) == background)

        for name, recipe, source in demos:
            run(SDK.lower()+'tcc @'+recipe.lower()+' -MD -o /'+name)
            line('TCC: /'+name)
            line('[Program exited] Status 0')
            ui.key('esc')
            restored()
            fs = setup['FAT'](disk.read_bytes(), long_names=True)
            binary = fs.read('/'+name)
            assert binary.startswith(b'K64APP01') and binary != fs.read(NATIVE)
            deps = fs.read('/'+name+'.d').upper()
            for path in (recipe, source, SDK+'INCLUDE/SDL.H', LIB):
                assert path.encode() in deps, (path, deps)
            print('PASS guest KTCC', recipe, source, '-lSDL,', len(binary), 'bytes', flush=True)

        # The 8-bit example never draws. The visible result is a completely
        # black 320x200 client area. Pointer activity must not count as a key.
        def window(frame):
            return (pixels(frame, points) == ((0, 0, 0),)*len(points)
                    and pixels(frame, [(512, 448)])[0] != (0, 0, 0)
                    and all(frame[(1024*y+192)*3:(1024*y+512)*3] == bytes(320*3)
                            for y in range(248, 448)))

        for command, close in [('/sdltest', False), ('/sdltest', True), (NATIVE.lower(), True)]:
            run(command)
            ui.wait('320x200 SDL display', window)
            ui.click(300, 360)
            ui.move(930, 710)
            ui.wait('pointer click ignored by SDLTest', window)
            if close:
                ui.click(500, 236)
            else:
                ui.key('a')
            restored()
        print('PASS guest and installed SDLTest, 320x200 indexed window, mouse, key and close button')

        # Recover h from the blue channel and check both original quadratic
        # expressions at five coordinates in two separate fullscreen frames.
        for command in ('/sdlold', NATIVE.lower()+' old'):
            run(command)
            animation(ui)
            ui.key('esc')
            restored()
        print('PASS guest SDLTest_old and installed old mode, 640x480 RGB animation and exit')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-sdltest.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
