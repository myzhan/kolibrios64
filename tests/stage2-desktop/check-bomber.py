#!/usr/bin/env python3
"""Drive Soft landing's level, volume, flight, roll and drop controls."""
import argparse
import array
from pathlib import Path
import runpy
from zlib import crc32

HERE = Path(__file__).resolve().parent
helpers = runpy.run_path(str(HERE / 'demo-session.py'))
ac97 = runpy.run_path(str(HERE / 'check-ac97snd.py'))
FONT = (helpers['ROOT']/'user/charsets/fonts/cp866-6x9.raw').read_bytes()
X, Y = 100, 124
SKY, BLACK, GREEN, RED, SILVER = (bytes.fromhex(c) for c in
                                  ('9bcdfa', '000000', '008000', 'ff0000', 'c0c0c0'))
# Original BMP payloads, in the game's bottom-up storage order, with white
# replaced by SKY and BGR converted to RGB. Each tuple gives the first green
# (aircraft) or silver (bomb) pixel's location and the CRC of the whole tile.
PLANE = [(1, 9, 0xb8b13f2f)]
ROLL = [(14, 9, 0x4a950db8), (14, 3, 0x9a486c11), (14, 8, 0x87317be5),
        (9, 13, 0xcdcd382b), (14, 8, 0xbd58a9f7), (14, 3, 0x58c7b97a),
        (14, 9, 0xbe303c39)]
BOMB = [(8, 4, 0x7ee78529), (10, 6, 0x306088b3), (4, 8, 0x12f1b21e)]


def area(f, x, y, w, h):
    i = ((Y+y)*1024 + X+x)*3
    return b''.join(f[j:j+3*w] for j in range(i, i+3072*h, 3072))


def label(x, y, text, color=BLACK):
    pixels = b''.join(color if FONT[ord(c)*9+j] & (1 << i) else SKY
                      for j in range(9) for c in text for i in range(6))
    return lambda f: area(f, x, y, 6*len(text), 9) == pixels


def sprite(f, width, marker, frames, start_y, end_y):
    # The first marked pixel in each sprite locates it even when QEMU
    # advances several simulation ticks between screen captures.
    for y in range(start_y, end_y):
        row = area(f, 0, y, 800, 1)
        pos = row.find(marker)
        while pos >= 0:
            if pos % 3 == 0:
                for dx, dy, expected in frames:
                    x, top = pos//3-dx, y-dy
                    if crc32(area(f, x, top, width, width)) == expected:
                        return x, top
            pos = row.find(marker, pos+1)


def level_one(f):
    # Building 3 is six 20px tiles high, building 15 has eight and a gun.
    return (area(f, 5, 5, 100, 10) == GREEN*1000
            and area(f, 10, 510, 100, 1) == bytes.fromhex('808080')*100
            and area(f, 140, 379, 20, 1) == SKY*20
            and crc32(area(f, 140, 380, 20, 20)) == 0x5c0219cb
            and crc32(area(f, 380, 340, 20, 20)) == 0x5c0219cb
            and crc32(area(f, 380, 320, 20, 20)) in (0x6d203637, 0x6b243b8f))


def check(art):
    ui = helpers['Desktop'](art)
    ui.move(950, 700)
    desktop = ui.wait('desktop', lambda f: area(f, 320, 400, 160, 9))
    ac97['run_command'](ui, 'bomber')
    ui.move(950, 700)
    ui.wait('Soft landing', label(320, 60, '  S O F T   L A N D I N G'))
    ui.wait('start prompt', label(320, 400, 'Press SPACE for start game', RED))
    ui.wait('level one', label(425, 320, '1'))
    ui.wait('full volume', label(435, 370, '8'))
    for key, value in [('up', 2), ('down', 1), ('down', 1)]:
        ui.key(key)
        ui.wait(f'level {value}', label(425, 320, str(value)))
    for key, value in [('left', 7), ('right', 8), ('right', 8)]:
        ui.key(key)
        ui.wait(f'volume {value}', label(435, 370, str(value)))

    ui.key('spc')
    ui.wait('first skyline and health bar', level_one)
    aircraft = lambda f: sprite(f, 32, GREEN, PLANE, 20, 120)
    first = ui.wait('aircraft', aircraft)
    ui.wait('rightward flight', lambda f: (p := aircraft(f)) and p[0] > first[0])
    ui.key('spc')
    ui.wait('barrel roll', lambda f: sprite(f, 32, GREEN, ROLL, 20, 120), interval=.04)
    ui.wait('level flight resumes', aircraft)
    ui.key('ctrl')
    falling = lambda f: sprite(f, 16, SILVER, BOMB, 50, 320)
    drop = ui.wait('bomb released', falling, interval=.04)
    ui.wait('bomb descends and travels right',
            lambda f: (p := falling(f)) and p[1] > drop[1] and p[0] > drop[0], interval=.04)
    ui.key('esc')
    ui.wait('desktop restored', lambda f: area(f, 320, 400, 160, 9) == desktop)
    print('PASS Bomber intro, level, volume, city, flight, barrel roll, bomb and exit')


def audio(path):
    rate, pcm = ac97['recorded_samples'](path)
    # The engine is the fourth track. Compare both channels against its
    # first 4096 resampled frames independent of the desktop mixer gain.
    raw = (helpers['ROOT']/'user/bomber/sounds.pcm').read_bytes()
    start = (58518 + 41218 + 44376) * 2
    engine = array.array('h', raw[start:start+4096])
    expected = [engine[2*(i*11025//48000)+c] for i in range(4096) for c in (0,1)]
    offset = next((i for i in range(0, len(pcm), 2) if pcm[i] or pcm[i+1]), len(pcm))
    actual = pcm[offset:offset+len(expected)]
    assert rate == 48000 and len(actual) == len(expected)
    power = sum(x*x for x in actual) * sum(x*x for x in expected)
    similarity = sum(x*y for x,y in zip(actual,expected)) / max(1,power**0.5)
    assert similarity > .97, (rate, similarity)
    print('PASS Bomber stereo AC97 playback and source sample repetition')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--audio', action='store_true')
    parser.add_argument('path', type=Path)
    args = parser.parse_args()
    (audio if args.audio else check)(args.path.resolve())
