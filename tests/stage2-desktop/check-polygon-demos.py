#!/usr/bin/env python3
"""Drive the 2D and 3D menu pages of a running native desktop through QEMU."""
import argparse
from pathlib import Path
import runpy
helpers = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
ROOT = helpers['ROOT']
pixels = helpers['pixels']


def fractal(x, y, cx, cy, scale):
    def signed(v):
        return ((v + 32768) & 65535) - 32768

    i = j = 0
    for n in range(256):
        new_i = signed(((signed(i - j) * signed(i + j)) >> (scale + 1)) + x + cx - 512)
        if new_i >= 2048:
            return (n * 8) & 255
        j = signed(((i * j) >> scale) + y + cy - 256)
        i = new_i
    return 0


def check(art):
    session = helpers['Desktop'](art)
    click, key, wait, menu = session.click, session.key, session.wait, session.menu
    desktop = (ROOT / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    pos = 200 * 1024 + 250

    def restored(rgb):
        return rgb[3 * pos:3 * pos + 3] == desktop[4 * pos:4 * pos + 3][::-1]

    def close():
        key('esc')
        wait('restored desktop', restored)

    wait('desktop', restored)
    menu(1, 8)
    grid = [(x, y) for y in range(95, 493, 2) for x in range(101, 699, 3)]

    def fire(rgb):
        colors = pixels(rgb, grid)
        if any(g != b or r < g or (r | g) & 3 for r, g, b in colors):
            return None
        return colors if len(set(colors)) >= 4 else None

    first = wait('Firework red particle trails', fire)
    wait('Firework movement', lambda rgb: (v := fire(rgb)) and first != v)
    close()
    menu(1, 6)
    grid = [(x, y) for y in range(145, 315, 3) for x in range(107, 415, 3)]

    def triangles(rgb):
        colors = pixels(rgb, grid)
        return colors if (len(set(colors)) > 12 and
                          sum(a == b for a, b in zip(colors, colors[1:])) > len(colors) // 2
                          and (0, 0, 0) in pixels(rgb, [(100, 323)])) else None

    first = wait('TranTest flat-shaded spans', triangles)
    wait('TranTest next batch', lambda rgb: (v := triangles(rgb)) and v != first)
    close()
    menu(2, 2)
    grid = [(x, y) for y in range(140, 320, 3) for x in range(102, 417, 3)]
    cube_colors = {(127, 63, 159), (255, 63, 31), (0, 192, 0), (63, 63, 255),
                   (255, 255, 31), (0, 0, 0), (255, 255, 255)}

    def cube(rgb):
        colors = pixels(rgb, grid)
        return colors if len(set(colors)) >= 3 and set(colors) <= cube_colors else None

    first = wait('Cube face palette', cube)
    wait('Cube rotation', lambda rgb: (v := cube(rgb)) and v != first)
    click(260, 300)
    initial_area = sum(v != (255, 255, 255) for v in first)
    wait('mouse depth projection', lambda rgb: (v := cube(rgb)) and
         sum(c != (255, 255, 255) for c in v) < initial_area // 3)
    close()
    menu(1, 7)
    grid = [(x, y) for y in range(0, 768, 5) for x in range(0, 1024, 5)]

    def web(rgb):
        colors = pixels(rgb, grid)
        return colors if set(colors) == {(255, 255, 255), (0, 0, 0)} else None

    first = wait('Web fullscreen lines', web)
    wait('Web animation', lambda rgb: (v := web(rgb)) and v != first)
    close()
    menu(1, 0)
    points = [(x, y) for x in range(13, 512, 37) for y in range(9, 256, 29)]

    def expected(cx, cy, scale, channel):
        return tuple(tuple(fractal(x, y, cx, cy, scale) if i == channel else 0
                           for i in range(3)) for x, y in points)

    window = [(50 + x, 74 + y) for x, y in points]

    def image(cx, cy, scale, ch):
        ref = expected(cx, cy, scale, ch)
        wait('Tinyfrac image', lambda rgb: pixels(rgb, window) == ref)

    image(200, 120, 5, 2)
    key('right')
    image(300, 120, 5, 2)
    key('equal')
    image(400, 120, 6, 2)
    key('r')
    image(400, 120, 6, 0)
    key('o')
    wait('Tinyfrac color cycle', lambda rgb: any(g and b for _, g, b in pixels(rgb, window)))
    image(400, 120, 6, 0)
    key('w')
    key('esc')
    tile = [(512 + x, 256 + y) for x, y in points if x < 300]
    ref = tuple((fractal(x - 512, y - 256, 400, 120, 6), 0, 0) for x, y in tile)
    wait('full-size tiled wallpaper', lambda rgb: pixels(rgb, tile) == ref)
    print('PASS: Firework, TranTest, Cube and pointer zoom, fullscreen Web, Tinyfrac input and wallpaper')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    check(parser.parse_args().art_dir.resolve())
