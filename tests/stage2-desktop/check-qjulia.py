#!/usr/bin/env python3
"""Compare an original-path QJulia launch with independent scalar ray samples."""
import argparse
import math
from pathlib import Path
import runpy

image = runpy.run_path(str(Path(__file__).with_name('check-virtdisk.py')))
desktop = image['desktop']
runtime = desktop['runtime']
CAMERA = (1.2, 1.4, 1.2)
LIGHTS = ((10, 8, -6), (-12, 19, 6))


def add(a, b):
    return tuple(x + y for x, y in zip(a, b))


def scale(vector, factor):
    return tuple(v * factor for v in vector)


def dot(a, b):
    return sum(x * y for x, y in zip(a, b))


def cross(a, b):
    return (a[1]*b[2] - a[2]*b[1], a[2]*b[0] - a[0]*b[2], a[0]*b[1] - a[1]*b[0])


def unit(vector):
    return scale(vector, 1 / math.sqrt(dot(vector, vector)))


def distance(point):
    x, y, z = point
    v, w = (y, z, 0), x
    dv, dw = (0, 0, 0), 1
    for _ in range(10):
        dv, dw = (scale(add(add(scale(v, dw), scale(dv, w)), cross(v, dv)), 2),
                  2 * (w*dw - dot(v, dv)))
        v, w = add(scale(v, 2*w), (.2, 0, 0)), w*w - dot(v, v) - 1
        norm_squared = dot(v, v) + w*w
        if norm_squared > 16:
            break
    norm = math.sqrt(norm_squared)
    derivative = math.sqrt(dot(dv, dv) + dw*dw)
    fractal = .5 * norm * math.log(norm) / derivative if derivative and norm else math.inf
    return min(fractal, y + 1)


def intensity(x, y):
    z_axis = unit(scale(CAMERA, -1))
    x_axis = unit(cross((0, 1, 0), z_axis))
    y_axis = unit(cross(z_axis, x_axis))
    direction = unit(add(add(scale(x_axis, (x / 800 - .5) * 2 * 1.777),
                             scale(y_axis, (y / 600 - .5) * 2)), scale(z_axis, 1.5)))
    travel = 0
    while travel < 40:
        point = add(CAMERA, scale(direction, travel))
        gap = distance(point)
        if gap < .001:
            break
        travel += gap
    else:
        return 0

    def offset(point, axis, amount):
        return tuple(v + amount if i == axis else v for i, v in enumerate(point))

    normal = unit(tuple(distance(offset(point, i, .001)) - distance(offset(point, i, -.001))
                        for i in range(3)))
    occlusion = 0
    for i in range(5):
        radius = .01 + .015*i*i
        occlusion += (radius - distance(add(point, scale(normal, radius)))) * 10 / 2**i

    def visibility(direction):
        travel, soft = .01, 1
        while travel < 10:
            gap = distance(add(point, scale(direction, travel)))
            if gap < .0005:
                return 0
            soft = min(soft, 128 * gap / travel)
            travel += gap
        return soft

    level = 0
    for light, weight in zip(LIGHTS, (.7, .3)):
        direction = unit(add(light, scale(point, -1)))
        level += weight * max(0, .4 + .6 * dot(normal, direction) * visibility(direction))
    return int(255 * max(0, min(1, (1 - max(0, min(1, occlusion))) * level)))


def check(art):
    ui = image['ImageDesktop'](art)
    title = 'Open a program'
    glyphs = runtime['glyph_line'](title, bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
    width = len(title) * 24

    def run_dialog(rgb):
        for x, y in ((214, 252), (342, 372)):
            offset = (1024*y+x)*3
            if all(rgb[offset+j*3072:offset+j*3072+width] == glyphs[j*width:(j+1)*width]
                   for j in range(16)):
                return x, y
        return None

    ui.key('meta_l-r')
    x, y = ui.wait('Run dialog', run_dialog)
    path = '/kolibrios/demos/qjulia'
    ui.type_line(path)
    ui.text('original QJulia path', x+2, y+73, path, 'e9edf2', '263b4c')
    ui.key('ret')

    # The samples include illuminated ground, the Julia surface and shadows.
    points = [(40, 20), (170, 140), (270, 250), (370, 290), (470, 345),
              (560, 360), (650, 430), (540, 540), (740, 570)]
    expected = tuple(intensity(*point) for point in points)
    locations = [(50+x, 74+y) for x, y in points]

    def rendered(rgb):
        pixels = desktop['pixels'](rgb, locations)
        return all(r == g == b and abs(r-want) <= 10 for (r, g, b), want in zip(pixels, expected))

    ui.wait('QJulia ray samples and grayscale output', rendered, timeout=180, interval=1)
    ui.key('esc')
    ui.wait('desktop after Escape', lambda rgb: not rendered(rgb))
    print('PASS QJulia original path, primary rays, shadowed lighting and Escape')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('path', type=Path)
    check(parser.parse_args().path.resolve())
