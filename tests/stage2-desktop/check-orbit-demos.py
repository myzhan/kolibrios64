#!/usr/bin/env python3
"""Check the eye bitmap and gaze, full-screen point and line demos, the rotating wave and ray tracer."""
import argparse
import math
from pathlib import Path
import runpy

helpers = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
pixels = helpers['pixels']


def check(art):
    d = helpers['Desktop'](art)
    asset = (helpers['ROOT'] / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    xy = [(461, 82), (240, 260)]
    base = [asset[(y * 1024 + x)*4:(y * 1024 + x)*4+3][::-1] for x, y in xy]

    def desktop(rgb):
        return all(bytes(v) == ref for v, ref in zip(pixels(rgb, xy), base))

    d.wait('desktop', desktop)
    d.menu(1, 1)
    skin = (helpers['ROOT'] / 'user/eyes/eyes.raw').read_bytes()[25:]

    def eyes(mx, my):
        pts, colors = [], []
        for left in (482, 512):
            dx, dy = mx - (left + 15), my - 71
            div = max(1, math.isqrt(dx * dx + dy * dy) // 7)
            px, py = 13 + int(dx / div), 13 + int(dy / div)
            for y in range(30):
                for x in range(30):
                    if abs(mx-left-x) < 23 and abs(my-56-y) < 23:
                        continue
                    gray = skin[y * 30 + x]
                    color = (gray, gray, gray) if gray < 255 else (24, 37, 50)
                    pts.append((left + x, 56 + y))
                    colors.append((0, 0, 0) if px <= x < px+4 and py <= y < py+4 else color)
        return lambda rgb: pixels(rgb, pts) == tuple(colors)

    # Signed client positions outside both axes, above only and left only.
    # (-1, -1) must remain a valid zero-extended 0xffffffff result.
    for mx, my in ((150, 190), (447, 55), (549, 15), (270, 71), (800, 550)):
        d.move(mx, my)
        d.wait('eyes follow desktop pointer', eyes(mx, my))
    d.click(496, 71)
    d.wait('click eye to close', desktop)
    d.menu(1, 4)
    grid = [(x, y) for y in range(5, 768, 5) for x in range(5, 1024, 5)]

    def spiral(rgb):
        colors = pixels(rgb, grid)
        if not all(c == (0, 0, 0) or (min(c) == 0 and max(c) == 255) for c in colors):
            return None
        return colors if len(set(colors)) > 150 else None

    first = d.wait('Spiral HSV lines', spiral)
    d.wait('Spiral hue cycle', lambda rgb: (v := spiral(rgb)) and
           v != first and all((a == (0, 0, 0)) == (b == (0, 0, 0)) for a, b in zip(v, first)))
    d.key('spc')
    d.wait('exit fullscreen', desktop)
    d.menu(2, 6)
    grid = [(x, y) for y in range(124, 508, 2) for x in range(100, 612, 2)]

    def wave(rgb):
        colors = pixels(rgb, grid)
        if set(colors) != {(255, 255, 255), (0, 0, 0)}:
            return None
        count = colors.count((255, 255, 255))
        return colors if 200 < count < 6000 else None

    first = d.wait('Waved area white samples', wave)
    d.wait('rotating wave', lambda rgb: (v := wave(rgb)) and v != first)
    d.key('esc')
    d.wait('desktop', desktop)
    d.menu(2, 0)
    field = [(x, y) for y in range(143, 623, 3) for x in range(271, 751, 3)]
    border = [(x, y) for y in range(12, 768, 40) for x in range(12, 1024, 40)
              if x < 271 or x >= 751 or y < 143 or y >= 623]

    def crown(rgb):
        if any(r or g or b for r, g, b in pixels(rgb, border)):
            return None
        colors = pixels(rgb, field)
        if all(r == g == b for r, g, b in colors) and len(set(colors)) > 12:
            return colors
        return None

    first = d.wait('Crown grayscale particles', crown)
    d.wait('rotating Crown', lambda rgb: (v := crown(rgb)) and v != first)
    d.key('esc')
    d.wait('desktop after Crown', desktop)

    d.menu(2, 3)
    field = [(x, y) for y in range(128, 620, 7) for x in range(104, 596, 7)]

    def ray(rgb):
        colors = pixels(rgb, field)
        # The sky contains black rays. The lit surfaces span hundreds of shades.
        if colors.count((0, 0, 0)) > 200 and len(set(colors)) > 400:
            return colors
        return None

    first = d.wait('ray traced spheres and plane', ray)
    d.wait('moving scene lighting', lambda rgb: (v := ray(rgb)) and v != first)
    d.click(587, 111)
    d.wait('Ray title-bar close', desktop)
    print('PASS: Eyes, Spiral, Waved area, Crown and Ray tracing animation and return to desktop')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    check(parser.parse_args().art_dir.resolve())
