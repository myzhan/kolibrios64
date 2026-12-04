#!/usr/bin/env python3
"""Exercise the indexed animations through the classic 2D Demos menu."""
import argparse
import math
from pathlib import Path
import runpy
import struct
import time

ROOT = Path(__file__).resolve().parents[2]
runtime = runpy.run_path(str(ROOT / 'tests/stage2-desktop/check-runtime.py'))


def plasma_phase(rgb):
    palette = ([(0, 0, i + 1) for i in range(64)] +
               [(0, i, 63) for i in range(64)] +
               [(i, 63, 63) for i in range(64)] + [(63, 63, 63)] * 64)
    phases = set(range(255))
    for x, y in ((0, 0), (639, 399), (10, 8), (5, 7), (78, 14), (95, 42),
                 (131, 83), (240, 311), (321, 256), (217, 387), (470, 227)):
        offset = ((134 + y) * 1024 + x + 110) * 3
        color = tuple(rgb[offset:offset + 3])
        value = 127 + 63.5 * (math.sin(math.radians(3 * x)) + math.sin(math.radians(5 * y)))
        if abs(value % 1 - .5) < .001:
            continue
        index = round(value) + 1
        phases = {p for p in phases if palette[1 + (index - 1 + p) % 255] == color}
    return phases


def water_sample(rgb):
    # Include both corners and a block of wavefronts on the top edge.
    rows = [rgb[((94 + y) * 1024 + 100) * 3:((94 + y) * 1024 + 690) * 3]
            for y in (0, 1, 2, 3, 4, 399)]
    sample = b''.join(rows)
    if any(sample[0::3]) or any(sample[1::3]) or len(set(sample[2::3])) < 4:
        return None
    return sample[2::3]


# Corners also check that the renderer reaches the last row and column.
POINTS = ((0, 0), (589, 389), (103, 71), (341, 92), (490, 360),
          (73, 233), (423, 111), (253, 268), (160, 176), (315, 345))


def sample_colors(rgb, points):
    colors = []
    for x, y in points:
        offset = ((124 + y) * 1024 + x + 100) * 3
        colors.append(int.from_bytes(rgb[offset:offset + 3], 'big'))
    return tuple(colors)


def moveback_frames(points):
    frames = set()
    for phase in range(256):
        dx = round(128 * math.sin(2 * phase * math.tau / 256))
        dy = round(128 * math.sin(phase * math.tau / 256))
        frame = tuple(((((589 - x + dx) ^ (399 - y + dy)) & 255) >> 2) * 0x010101
                      for x, y in points)
        frames.add(frame)
    return frames


def tube_frames():
    step = struct.unpack('<f', bytes.fromhex('2900c33c'))[0]
    levels = [0] * len(POINTS)
    frames = set()
    for phase in range(1, 513):
        sine, cosine = math.sin(phase * step), math.cos(phase * step)
        for i, (x, y) in enumerate(POINTS):
            x -= 295
            y -= 195
            a = y * cosine - x * sine
            rotated_x = x * cosine + y * sine
            b = 295 * sine + rotated_x * cosine
            c = 295 * cosine - rotated_x * sine
            u = round(41 * math.atan2(b, a))
            v = round(41 * c / math.hypot(a, b))
            uv = ((v & 65535) << 8) | (u & 255)
            texture = (phase << 8) * 10 + uv
            drop = 5
            if (texture + (texture >> 8)) & 64:
                texture = (phase << 8) * 10 + 4 * uv
                drop = 48 if (texture - (texture >> 8)) & 128 else 16
            previous = (levels[i] + 128) % 256 - 128
            levels[i] = ((previous >> 2) - drop) & 255
        frames.add(tuple(level << 4 for level in levels))
    return frames


def check(art):
    monitor = runtime['monitor']
    cursor = [517, 387]

    def click(x, y):
        while cursor != [x, y]:
            dx, dy = (max(-127, min(127, dest - pos)) for dest, pos in zip((x, y), cursor))
            monitor(art, f'mouse_move {dx} {dy}')
            cursor[0] += dx
            cursor[1] += dy
            time.sleep(.05)
        for state in (1, 0):
            monitor(art, f'mouse_button {state}')
            time.sleep(.15)

    def wait(label, check_frame):
        deadline = time.monotonic() + 25
        while time.monotonic() < deadline:
            try:
                frame = runtime['logical_capture'](art, 'indexed-demos.ppm')
                result = check_frame(runtime['parse_ppm'](frame)[2])
                if result:
                    return result
            except (OSError, ValueError):
                pass
            time.sleep(.1)
        raise ValueError('timed out waiting for ' + label)

    def open_demo(row):
        click(32, 754)
        click(100, 362)
        click(300, 466 + 26 * row)

    wallpaper = (ROOT / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    pos = 1024 * 200 + 250

    def restored(rgb):
        return rgb[pos * 3:pos * 3 + 3] == wallpaper[pos * 4:pos * 4 + 3][::-1]

    wait('desktop', restored)
    open_demo(3)
    first = wait('Plasma sine texture', plasma_phase)
    wait('Plasma palette rotation', lambda rgb: plasma_phase(rgb) - first)
    monitor(art, 'sendkey esc 35')
    wait('desktop after Plasma exit', restored)
    open_demo(9)
    water = wait('UnvWater blue wavefront', water_sample)
    wait('UnvWater animation', lambda rgb: (sample := water_sample(rgb)) and sample != water)
    monitor(art, 'sendkey esc 35')
    wait('desktop after UnvWater exit', restored)
    def check_animation(name, row, points, frames, exit_key):
        open_demo(row)

        def expected(rgb):
            colors = sample_colors(rgb, points)
            return colors if colors in frames else None

        first = wait(name + ' reference frame', expected)
        wait(name + ' next frame', lambda rgb: (frame := expected(rgb)) and frame != first)
        monitor(art, f'sendkey {exit_key} 35')
        wait('desktop after ' + name, restored)

    points = (*POINTS, (589, 399))
    check_animation('MoveBack', 5, points, moveback_frames(points), 'esc')
    check_animation('Tube', 2, POINTS, tube_frames(), 'spc')
    print('PASS: four classic menu demos, animated reference pixels, and keyboard exits')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    check(parser.parse_args().art_dir.resolve())
