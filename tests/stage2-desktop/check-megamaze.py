#!/usr/bin/env python3
"""Exercise Mega Maze's puzzle selection, keyboard moves and mouse interaction."""
import argparse
from pathlib import Path
import runpy
from zlib import crc32

HERE = Path(__file__).resolve().parent
helpers = runpy.run_path(str(HERE/'demo-session.py'))
run_command = runpy.run_path(str(HERE/'check-ac97snd.py'))['run_command']
X, Y = 50, 34

# RGB board regions from the packed puzzle data. BlackBox randomizes its five
# atoms but does not reveal them before the first guess.
BOARDS = (
    ('Teseus & Minotaur', 242, 242, 0xf6c20d5f),
    ('1-2-3 Maze', 162, 162, 0x3b3166ae),
    ('Tilt Maze', 202, 202, 0x95925b79),
    ('Double Tilt', 202, 202, 0x4f2439f1),
    ('Full-house', 202, 202, 0x2ff3ca72),
    ('Loops', 162, 162, 0x1ba3d23b),
    ('Wriggle', 161, 122, 0x4b9f8018),
    ('BlackBox', 402, 402, 0xdf9285e2),
    ('Marble', 202, 202, 0xf7808bbd),
    ('Counter Step', 161, 122, 0x537282fa),
    ('Orientation', 161, 202, 0xee4d1a3b),
    ('No left turn', 602, 602, 0x7b221a1d),
    ('Colour-zone', 202, 202, 0x50e1aa56),
)


def area(frame, x, y, w=1, h=1):
    start = ((Y+y)*1024+X+x)*3
    return b''.join(frame[i:i+3*w] for i in range(start, start+h*3072, 3072))


def check(art):
    ui = helpers['Desktop'](art)
    ui.move(930, 720)
    original = ui.wait('desktop', lambda f: area(f, 10, 55, 220, 60))
    run_command(ui, 'megamaze')
    ui.move(930, 720)
    red, green = bytes.fromhex('ff0000'), bytes.fromhex('00ff00')

    def board(index):
        # The level buttons sit within one cursor height of the board.
        ui.move(930, 720)
        name, w, h, digest = BOARDS[index]
        ui.wait(name, lambda f: crc32(area(f, 10, 55, w, h)) == digest)

    board(0)
    ui.key('right')
    ui.wait('Teseus moves east and Minotaur takes two steps south', lambda f:
            area(f, 150, 235) == green and area(f, 150, 195) == red)
    ui.key('ret')
    board(0)
    ui.click(X+15, Y+45)
    ui.wait('wrap to last maze', lambda f: area(f, 150, 355) == green)
    ui.click(X+28, Y+45)
    board(0)
    ui.key('h')
    ui.wait('help text', lambda f: area(f, 10, 30, 300, 10).count(bytes.fromhex('0000ff')) > 50)
    ui.key('esc')
    board(0)
    for index in range(1, len(BOARDS)+1):
        ui.click(X+60, Y+30)
        board(index % len(BOARDS))
        if index == 4:
            ui.click(X+110, Y+155)
            ui.move(930, 720)
            ui.wait('Full-house starting tile', lambda f: area(f, 110, 155) == red)
            ui.key('right')
            ui.wait('slide stops before blocked cell', lambda f: area(f, 150, 150) == red)
            ui.key('backspace')
            ui.wait('undo the slide', lambda f: area(f, 110, 155) == red)
        if index == 7:
            ui.click(X+70, Y+115)
            ui.move(930, 720)
            ui.wait('BlackBox guess', lambda f: area(f, 70, 115) == bytes.fromhex('ffff00'))
    ui.key('esc')
    ui.wait('close', lambda f: area(f, 10, 55, 220, 60) == original)
    print('PASS Mega Maze 13 puzzle boards, keyboard, mouse, undo, level wrap, help and exit')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    check(parser.parse_args().art.resolve())
