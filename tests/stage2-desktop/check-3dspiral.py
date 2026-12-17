#!/usr/bin/env python3
"""Check the 3D spiral's independent geometric samples and animation."""
import argparse
import math
from pathlib import Path
import runpy

image = runpy.run_path(str(Path(__file__).with_name('check-virtdisk.py')))
desktop = image['desktop']
runtime = desktop['runtime']


def oscillate(index, start, low, high):
    length = high-low
    offset = (start-low+index) % (2*length)
    return low + min(offset, 2*length-offset)


def spiral(frame_index):
    center_x = oscillate(frame_index,200,55,250)
    center_y = oscillate(frame_index,200,195,205)
    b = oscillate(frame_index,20,10,60)
    a = 90-b
    phase = frame_index*math.pi/20
    points = set()
    for z in (0, 9, 27, 41, 63, 89, 101, 127, 149, 166, 187, 199):
        distance = 200/(200+z)
        axis = z*724//1024
        bend = round(60*math.sin(phase+z*math.pi/30))
        for x in (0, a//4, a//2, a, a+a//2, 2*a-a//4, 2*a):
            h = round(b*math.sqrt(1-((x-a)/a)**2))
            px = round(308+distance*(x+center_x+bend-308))+axis
            for y in (center_y+20-h,center_y+20+h):
                py = round(210+distance*(y-210))-axis
                points.add(3*((124+py)*1024+100+px))
    return points


def check(art):
    ui = image['ImageDesktop'](art)
    title = 'Open a program'
    width = len(title)*24
    glyphs = runtime['glyph_line'](title, bytes.fromhex('ade8f4'), bytes.fromhex('182532'))

    def dialog(frame):
        for x,y in ((214,252), (342,372)):
            i = 3*(1024*y+x)
            if all(frame[i+j*3072:i+j*3072+width] == glyphs[j*width:(j+1)*width] for j in range(16)):
                return x,y
        return None

    ui.key('meta_l-r')
    x,y = ui.wait('Run dialog', dialog)
    path = '/3d/3dspiral'
    ui.type_line(path)
    ui.text('spiral command', x+2, y+73, path, 'e9edf2', '263b4c')
    ui.key('ret')
    ui.move(810,620)
    models = [spiral(i) for i in range(200)]
    white = bytes.fromhex('ffffff')

    def rendered(frame):
        for i, model in enumerate(models):
            if sum(frame[p:p+3] == white for p in model) >= len(model)*.92:
                return i+1
        return None

    first = ui.wait('perspective-projected spiral', rendered)
    ui.wait('changing cross-section and wave', lambda frame: (rendered(frame) or 0) > first)
    ui.key('esc')
    ui.wait('3D spiral closed', lambda frame: desktop['pixels'](frame, [(200,180)])[0] != (0,0,0))
    print('PASS 3D spiral perspective, wave and ellipse animation, and Escape')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('path', type=Path)
    check(parser.parse_args().path.resolve())
