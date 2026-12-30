#!/usr/bin/env python3
"""Check the APP+ Globe texture, meridians, camera and reversible zoom."""
import argparse
from pathlib import Path
import runpy
from zlib import crc32

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))


def check(art, original=False):
    d = h['Desktop'](art)
    if original:
        run = runpy.run_path(str(Path(__file__).with_name('check-ac97snd.py')))['run_command']
        run(d, '/kolibrios/3d/textures1')
    else:
        h['open_additional_panel'](d)
        h['launch_additional_app'](d, 'Globe')
    d.move(900, 690)

    def stats(frame):
        if h['pixels'](frame, [(200, 60), (400, 60)]) != ((255, 255, 255),)*2:
            return None
        body = b''.join(frame[i:i+1350] for y in range(84, 484) for i in [3*(y*1024+50)])
        if body.count(b'\xff\xff\x00')<150:
            return None
        rgb = body[40*1350:]
        area = len(rgb)//3-rgb[2::3].count(0)
        if area<90000 or len(set(rgb[::3]))<32:
            return None
        return crc32(rgb), area, rgb.count(b'\x00\x00\xff')

    def observe(label, condition):
        return d.wait(label, lambda f: (s:=stats(f)) and condition(s) and s)

    first = observe('textured globe with meridians', lambda s: s[2]>2000)
    # Check the north Pacific and Australia on opposite sides of the equator.
    def oriented(frame):
        ocean, land = h['pixels'](frame, [(400, 194), (400, 374)])
        return ocean[2]>ocean[1]>ocean[0] and land[1]>max(land[0], land[2])
    d.wait('north Pacific above Australia', oriented)
    d.click(95, 69)
    d.move(900, 690)
    plain = observe('smooth globe', lambda s: s[2]<first[2]//4)
    for key, undo in [('left', 'right'), ('up', 'down')]:
        d.key(key)
        observe(key, lambda s: s[0]!=plain[0])
        d.key(undo)
        observe(undo, lambda s: s==plain)
    d.click(125, 69)
    observe('zoom in', lambda s: s[1]>plain[1]*1.07)
    d.key('minus')
    observe('keyboard zoom out', lambda s: s==plain)
    d.click(155, 69)
    observe('zoom out', lambda s: s[1]<plain[1]*.94)
    d.key('equal')
    observe('keyboard zoom in', lambda s: s==plain)
    d.click(65, 69)
    observe('meridians restored', lambda s: s==first)
    d.key('esc')
    if original:
        base = (h['ROOT'] / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
        offset = 4 * (285 * 1024 + 145)
        bg = tuple(base[offset:offset+3][::-1])
        d.wait('desktop restored', lambda f: h['pixels'](f, [(145,285)]) == (bg,))
    else:
        d.wait('return to APP+', lambda f: h['pixels'](f, [(145,285)]) == ((240,240,240),))
    print('PASS Globe texture, meridians, rotation, toolbar and keyboard zoom')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    check(parser.parse_args().art)
