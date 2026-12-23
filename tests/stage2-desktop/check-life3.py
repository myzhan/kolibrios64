#!/usr/bin/env python3
"""Check the Life3 coordinate system, oscillator, aging and toolbar in QEMU."""
import argparse
from pathlib import Path
import runpy
import tempfile
import subprocess
import time

from fixture_manifest import fixture_manifest

helpers = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
run_command = runpy.run_path(str(Path(__file__).with_name('check-ac97snd.py')))['run_command']
root = helpers['ROOT']
pixels = helpers['pixels']
EMPTY = (255, 255, 208)
NEW = (255, 0, 0)


def prepare(disk):
    builder = runpy.run_path(str(root / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, root / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as work:
        pattern = Path(work) / 'blink.lif'
        pattern.write_bytes(b'#Life 1.05\r\n#N\r\n#P -1 0\r\n***\r\n#P -9 -6\r\n**\r\n**\r\n')
        manifest['/BLINK.LIF'] = pattern
        rle = Path(work) / 'glider.rle'
        rle.write_bytes(b'#N Glider\nx = 3, y = 3, rule = B3/S23\nbob$2bo$3o!\n')
        manifest['/GLIDER.RLE'] = rle
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def origin(zoom, dx=0, dy=0):
    # pole_paint rounds down to whole cells before applying the scale.
    return 50 + (238//zoom + dx)*zoom, 109 + (176//zoom + dy)*zoom


def matches(frame, vertical, center, zoom=3, dx=0, dy=0):
    x, y = origin(zoom, dx, dy)
    # Compare every pixel around the oscillator, including its empty border.
    for j in range(-2*zoom, 3*zoom):
        for i in range(-2*zoom, 3*zoom):
            a, b = i//zoom, j//zoom
            if vertical:
                a, b = b, a
            color = EMPTY
            if b == 0 and abs(a) <= 1:
                color = center if a == 0 else NEW
            k = ((y+j)*1024+x+i)*3
            if frame[k:k+3] != bytes(color):
                return False
    # The second #P block is a still life. It ages with the oscillator center.
    block = [(x+i*zoom, y+j*zoom) for i in (-9, -8) for j in (-6, -5)]
    return pixels(frame, block) == (center,)*4


def check(art,disk):
    rules = art/'life3-rules'
    subprocess.run(['cc', '-std=c11', '-O2', Path(__file__).with_name('life3-rules.c'),
                    '-o', rules], check=True)
    subprocess.run([rules], check=True, timeout=15)
    ui = helpers['Desktop'](art)
    run_command(ui, '/kolibrios/demos/life3 /blink.lif')
    ui.move(750, 520)
    ui.wait('signed Life 1.05 origins and CRLF rows', lambda f: matches(f, False, NEW))

    ui.click(490, 62)
    # A native resized canvas keeps one cell three pixels wide. A scaled
    # copy of the old client would enlarge the toolbar and the oscillator.
    def maximized(f):
        if pixels(f, [(20, 700), (995, 695)]) != (EMPTY, EMPTY):
            return False
        for y in range(380, 410):
            if pixels(f, [(x,y) for x in range(506,517)]) == (EMPTY,)+(NEW,)*9+(EMPTY,):
                return True
        return False
    ui.wait('native maximized Life3 viewport', maximized)
    ui.click(988, 12)
    ui.wait('restore Life3 and keep original pattern', lambda f: matches(f, False, NEW))

    def button(x):
        ui.click(50+x+10, 74+15)

    # The midpoint palette halves the even part of each channel, starting
    # with red and blue at indices 1 and 64. Follow its left branch to 2.
    high, aged = 64, (0, 0, 255)
    while high > 2:
        high = (high+1)//2
        aged = tuple(a//2 + b//2 for a, b in zip(NEW, aged))
    button(35)
    ui.wait('single step and age of survivors', lambda f: matches(f, True, aged))
    button(115)
    ui.wait('zoom centered on cell zero', lambda f: matches(f, True, aged, 4))
    button(170)
    ui.wait('pan up a quarter viewport', lambda f:
            matches(f, True, aged, 4, 0, 22) and pixels(f, [origin(4)]) == (EMPTY,))
    button(220)
    ui.wait('pan left', lambda f: matches(f, True, aged, 4, 29, 22))
    button(245)
    ui.wait('pan right', lambda f: matches(f, True, aged, 4, 0, 22))
    button(195)
    ui.wait('pan down', lambda f: matches(f, True, aged, 4))
    button(140)
    ui.wait('zoom out', lambda f: matches(f, True, aged))

    def state(frame):
        center = pixels(frame, [origin(3)])[0]
        if center in (EMPTY, NEW):
            return None
        for vertical in (False, True):
            if matches(frame, vertical, center):
                return vertical, center
        return None

    ui.move(415, 312)
    helpers['runtime']['monitor'](art, 'mouse_move 0 0 1')
    # Native scroll is positive down. Life3 maps a negative delta to zoom minus.
    ui.wait('wheel zoom out', lambda f: matches(f, True, aged, 2))
    helpers['runtime']['monitor'](art, 'mouse_move 0 0 -1')
    ui.wait('wheel zoom in', lambda f: matches(f, True, aged))
    button(60)
    first = ui.wait('run advances the field', lambda f:
                    (s := state(f)) and s[1] != aged and s)
    ui.wait('run continues across frames', lambda f: (s := state(f)) and s[0] != first[0])
    button(85)
    stopped = ui.wait('paused field', state)
    time.sleep(.55)
    assert ui.wait('capture paused field', state) == stopped
    button(35)
    ui.wait('manual step after pause', lambda f: (s := state(f)) and s[0] != stopped[0])
    button(5)
    ui.move(920,690)
    def picker_line(frame, value, x, y, fg, bg):
        text = helpers['runtime']['glyph_line'](value,bytes.fromhex(fg),bytes.fromhex(bg))
        n = len(value)*24
        start = 3*(1024*y+x)
        return all(frame[start+j*3072:start+j*3072+n]==text[j*n:(j+1)*n] for j in range(16))

    starts = ((192,224), (320,344))
    ui.wait('native file picker', lambda f:any(
        picker_line(f,'F3 Preview',x+12,y+281,'acbccd','182532') for x,y in starts))
    fat32 = runpy.run_path(str(root/'tests/stage2-fs/fat32_model.py'))['Fat32']
    entries = [e for e in fat32(disk.read_bytes()).root()
               if e.is_dir or e.name.lower().endswith(('.lif','.rle'))]
    index = next(i for i,e in enumerate(entries) if e.name=='GLIDER.RLE')
    for key in ['right']*(index//11) + ['down']*(index%11):
        ui.key(key)
    ui.wait('RLE filter and selection', lambda f:any(
        picker_line(f,'GLIDER.RLE',x+76,y+41+(index%11)*20,'e9edf2','304b65') for x,y in starts))
    ui.key('ret')
    def glider(frame, shift):
        x,y=origin(3)
        live={(0,-1),(1,0),(-1,1),(0,1),(1,1)}
        for j in range(-2,4):
            for i in range(-2,4):
                color=pixels(frame,[(x+i*3,y+j*3)])[0]
                if (color!=EMPTY) != ((i-shift,j-shift) in live):
                    return False
        return True
    ui.wait('RLE glider',lambda f:glider(f,0))
    for _ in range(4):
        button(35)
    ui.wait('glider translates after four steps',lambda f:glider(f,1))
    ui.key('esc')
    ui.wait('Life3 closed', lambda f:pixels(f, [(51,110), (520,450)]) != (EMPTY,EMPTY))
    print('PASS Life3 native resize, restore and RLE glider')
    print('PASS Life3 signed origins, age palette, single step, zoom, pan, run and pause')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('path', type=Path)
    parser.add_argument('disk', type=Path, nargs='?')
    parser.add_argument('--prepare', action='store_true')
    args = parser.parse_args()
    if args.prepare:
        prepare(args.path)
    else:
        check(args.path, args.disk or args.path/'disk.img')
