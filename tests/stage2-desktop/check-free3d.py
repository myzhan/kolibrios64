#!/usr/bin/env python3
"""Exercise the native Free3D v0.6 fixed-stride projector and first-person controls."""
import argparse
import hashlib
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
SETUP = runpy.run_path(str(HERE / 'check-setup.py'))
ROOT = SETUP['ROOT']
legacy = runpy.run_path(str(HERE / 'check-labyrinth.py'))
maze, sines = legacy['maze'], legacy['sines']
atlas = (ROOT / 'user/free3d/textures.idx').read_bytes()
assert hashlib.sha256(atlas).hexdigest() == '813577a5834c4e9ac78ec506b058b12d2b5633ddf263e4e9e6a9558332ad5551'
columns = range(6, 640, 19)
rows = (129, 171, 235, 239, 241, 244, 309, 351)
screen = [(50+x, 74+y) for x in columns for y in rows]


def nearest(n, d):
    # Upstream rounds up only for a remainder strictly above half.
    return (n + (d-1)//2) // d


def color(bank, tx, ty, dim):
    index = atlas[1024 + (bank*16384 + ty*128 + tx) % 131072]
    b, g, r = atlas[index*4:index*4+3]
    return tuple(max(0, c-max(0, dim)) for c in (r, g, b))


def view(heading, px, py):
    result = []
    for x in columns:
        dx = sines[(heading + 320 - x) % 3600] >> 4
        dy = sines[(heading + 1220 - x) % 3600] >> 4
        xx, yy = px, py
        floor = {}
        for length in range(1, 10001):
            h = nearest(32000, length)
            if h <= 111 and h not in floor:
                floor[h] = color(1, 2*((xx >> 10) % 64), (yy >> 10) % 64, 2*(81-h))
            xx, yy = xx+dx, yy+dy
            tile = maze[(yy >> 16)*32 + (xx >> 16)]
            if tile:
                break
        assert tile
        tx = 2*((xx >> 10) % 64 + (yy >> 10) % 64)
        for y in rows:
            if 238-h <= y <= 239+h:
                ty = nearest(128*(240+h-y), 2*h) % 128
                result.append(color(tile-1, tx, ty, 4*(51-h)))
            else:
                result.append(floor[abs(y-240)])
    return tuple(result)


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {path: files[path] for path in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/FREE3D.BIN')}
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    with SETUP['machine'](work / 'guest', bin_dir, disk) as ui:
        def samples(frame):
            return SETUP['DESKTOP']['pixels'](frame, screen)

        def state(label, heading, x, y):
            wanted = view(heading, x, y)
            ui.wait(label, lambda f: samples(f) == wanted)

        def motion(x, y):
            SETUP['RUNTIME']['monitor'](ui.art, f'mouse_move {x} {y}')

        desktop = ui.wait('desktop', samples)
        SETUP['AC97SND']['run_command'](ui, '/programs/free3d.bin')
        x = y = 0x1ffff
        step = sines[900]
        state('128px walls, floor and ceiling', 0, x, y)
        ui.key('w')
        state('W forward', 0, x, y+step)
        ui.key('s')
        state('S back', 0, x, y)
        ui.key('a')
        state('A strafe', 0, x+step, y)
        ui.key('d')
        state('D strafe', 0, x, y)
        ui.key('right')
        state('wrap right', 3550, x, y)
        ui.key('a')
        state('strafe at an angle', 3550, x+sines[850], y-sines[3550])
        ui.key('d')
        ui.key('left')
        state('return', 0, x, y)
        motion(0, 52)
        y -= 8*step
        state('accelerated backward', 0, x, y)
        motion(0, 36)
        ui.key('up')
        state('wall collision then forward', 0, x, y+step)
        ui.key('down')
        state('backward', 0, x, y)
        motion(-50, -18)
        x += 2*sines[50]
        y += 2*sines[950]
        state('diagonal mouse', 50, x, y)
        ui.key('spc')
        motion(70, 0)
        ui.key('spc')
        ui.key('right')
        state('recapture', 0, x, y)
        ui.key('esc')
        ui.wait('exit', lambda f: samples(f) == desktop)
    print('PASS Free3D v0.6 texture projection, shading, keyboard, mouse and collision')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-free3d.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
