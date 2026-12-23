#!/usr/bin/env python3
"""Exercise the three CodeMaster programs in one guest session."""
import argparse
from pathlib import Path
import runpy
import struct
import subprocess
import zlib

HERE = Path(__file__).resolve().parent
h = runpy.run_path(str(HERE/'demo-session.py'))
run_command = runpy.run_path(str(HERE/'check-ac97snd.py'))['run_command']


def bitmaps(name, count):
    data = zlib.decompress((h['ROOT']/'user/codemaster'/(name+'.z')).read_bytes())
    pos = 0
    for _ in range(count):
        assert data[pos:pos+2] == b'BM'
        # The original media's bfSize omits headers or palettes on some files.
        offset, _, w, height, planes, depth = struct.unpack_from('<IIIIHH', data, pos+10)
        assert planes == 1 and depth in (8, 24)
        stride = (w*depth+31)//32*4
        start = pos+offset
        pos = start+height*stride
        assert pos <= len(data)
        if depth == 24:
            rows = []
            for y in reversed(range(height)):
                i = start+stride*y
                row = data[i:i+w*3]
                rgb = bytearray(row)
                rgb[0::3], rgb[2::3] = row[2::3], row[0::3]
                rows.append(bytes(rgb))
            yield rows
        else:
            yield None


def crop(frame, x, y, w, height):
    return [frame[i:i+3*w] for j in range(height) for i in [3*((y+j)*1024+x)]]


def close(ui, x, y, icon):
    ui.key('esc')
    ui.wait('closed', lambda f: crop(f, x, y, 32, 32) != icon)


def binary(ui):
    x, y = (1024-360)//2, (768-492)//2
    zero, one, _, _, icon = bitmaps('binary', 5)
    run_command(ui, 'binary_master')
    ui.wait('Binary Master title byte', lambda f: crop(f, x+50, y+300, 32, 48) == one
            and crop(f, x+82, y+300, 32, 48) == zero)
    ui.key('spc')
    ui.wait('first empty byte', lambda f: crop(f, x+4, y+404, 32, 48) == zero)
    # Check the change before release, even when 128 is the target.
    ui.move(x+33, y+445)
    h['runtime']['monitor'](ui.art, 'mouse_button 1')
    try:
        ui.wait('toggle high bit', lambda f: crop(f, x+4, y+404, 25, 40)
                == [row[:75] for row in one[:40]])
    finally:
        h['runtime']['monitor'](ui.art, 'mouse_button 0')
    ui.move(920, 710)
    ui.key('p')
    ui.wait('pause', lambda f: crop(f, x+50, y+300, 32, 48) == one
            and crop(f, x+4, y+404, 24, 40) == [bytes(72)]*40)
    ui.key('p')
    ui.wait('resume', lambda f: crop(f, x+36, y+404, 32, 48) == zero
            and crop(f, x+324, y+4, 32, 32) == icon)
    close(ui, x+324, y+4, icon)


def hang(ui):
    x, y = (1024-720)//2, (768-512)//2
    _, _, icon = bitmaps('hang', 3)
    run_command(ui, 'hang_programmer')
    ui.wait('Hang Programmer title', lambda f: crop(f, x+663, y+28, 32, 32) == icon)
    ui.key('spc')

    def ink(frame, left, width, color):
        # The indexed chalk glyphs are alpha blended over the board texture.
        rows = crop(frame, x+left, y+308, width, 40)
        return sum(all(abs(row[i+k]-color[k]) <= 25 for k in range(3))
                   for row in rows for i in range(0, width*3, 3)) > 20

    white, green = bytes.fromhex('ffffff'), bytes.fromhex('409040')
    ui.wait('unused A and B', lambda f: ink(f, 255, 28, white) and ink(f, 287, 27, white))
    ui.click(x+265, y+317)
    ui.move(920, 710)
    ui.wait('A selected by mouse', lambda f: ink(f, 255, 28, green) and ink(f, 287, 27, white))
    ui.key('b')
    ui.wait('B selected by keyboard', lambda f: ink(f, 255, 28, green) and ink(f, 287, 27, green))
    close(ui, x+663, y+28, icon)


def puzzle(ui):
    x, y = (1024-640)//2, (768-640)//2
    original, _, _, _, icon = bitmaps('puzzle', 5)
    # Read a central tile away from borders and check all pixels of its interior.
    tile = [[row[i:i+3] for i in range(3*193, 3*255, 3)] for row in original[193:255]]
    faces = []
    for _ in range(4):
        faces.append([b''.join(row) for row in tile])
        tile = list(zip(*reversed(tile)))
    assert len({b''.join(face) for face in faces}) == 4

    def current(frame):
        return crop(frame, x+257, y+257, 62, 62)

    run_command(ui, 'kolibri_puzzle')
    ui.wait('puzzle preview', lambda f: current(f) == faces[0]
            and crop(f, x+600, y+8, 32, 32) == icon)
    ui.click(x+80, y+80)
    angle = ui.wait('shuffled tile', lambda f: next(
        (i for i in range(1, 4) if current(f) == faces[i]), None))
    for turn in range(1, 5):
        ui.click(x+280, y+280)
        ui.move(x+340, y+280)
        ui.wait('clockwise quarter turn', lambda f: current(f) == faces[(angle+turn)%4])
    close(ui, x+600, y+8, icon)


def check(art):
    for name in ('binary', 'hang', 'puzzle'):
        exe = art/(name+'-rules')
        subprocess.run(['cc', '-std=c11', '-O2', HERE/(exe.name+'.c'), '-o', exe], check=True)
        subprocess.run([exe], check=True, timeout=20)
    ui = h['Desktop'](art)
    binary(ui)
    hang(ui)
    puzzle(ui)
    print('PASS CodeMaster binary bit and pause, mouse and keyboard letters, four puzzle rotations')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    check(parser.parse_args().art.resolve())
