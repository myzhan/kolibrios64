#!/usr/bin/env python3
"""Dungeons of Augastes rendering and AKODE input on a native desktop."""
import argparse
from pathlib import Path
import runpy
from zlib import crc32

HERE = Path(__file__).resolve().parent
session = runpy.run_path(str(HERE/'demo-session.py'))
run_command = runpy.run_path(str(HERE/'check-ac97snd.py'))['run_command']


def area(frame, x, y, w, h):
    start = ((28+y)*1024+20+x)*3
    return b''.join(frame[i:i+3*w] for i in range(start,start+h*3072,3072))


def check(art):
    ui = session['Desktop'](art)
    ui.move(1000, 600)
    desktop = ui.wait('desktop', lambda f: area(f,0,0,150,100))
    run_command(ui, 'dungeons')
    ui.move(1000, 600)

    def scene(frame):
        return crc32(area(frame,48,120,208,360))

    def panel(frame):
        return crc32(area(frame,0,592,150,100)) == 0x27d26ad4

    def opening(frame):
        # Original Panel.png, vacant inventory, CP866 text and unlit corridor.
        if (panel(frame) and crc32(area(frame,570,607,240,90)) == 0x10f78eb3 and
                area(frame,165,622,330,60).count(bytes.fromhex('e4e2ad')) > 500 and
                area(frame,480,296,1,1)==bytes(3) and len(set(area(frame,48,120,208,360)))>32):
            return scene(frame)

    initial = ui.wait('Dungeons panel, first-person view and story', opening, timeout=80)
    ui.key('up')
    moved = ui.wait('advance into the corridor', lambda f:
                    scene(f) if panel(f) and scene(f)!=initial else None)
    ui.key('spc')
    ui.wait('interact away from a lever', lambda f: panel(f) and
            crc32(area(f,165,622,330,60)) == 0xbac53a5c)
    ui.key('a')
    ui.wait('rotate the camera left', lambda f: panel(f) and scene(f)!=moved)
    ui.key('esc')
    ui.wait('close Dungeons', lambda f: area(f,0,0,150,100)==desktop)
    print('PASS Dungeons AKODE world, original panel, movement, interaction and exit')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    check(parser.parse_args().art.resolve())
