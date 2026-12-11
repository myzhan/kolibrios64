#!/usr/bin/env python3
"""Check the native password generator, including clipboard and absent RNG."""
import argparse
from pathlib import Path
import runpy


desktop = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
glyph_line = desktop['runtime']['glyph_line']
PAPER = bytes.fromhex('f0f0f0')
CONTROL = bytes.fromhex('d8dce3')
INK = bytes.fromhex('202020')


def region(frame, x, y, width):
    start = 3 * (1024*y + x)
    return b''.join(frame[start+3072*row:start+3072*row+3*width] for row in range(16))


def find(frame, value, fg, bg):
    glyphs = glyph_line(value, fg, bg)
    stride = len(value)*24
    row = next(i for i in range(16) if fg in glyphs[i*stride:(i+1)*stride])
    pattern = glyphs[row*stride:(row+1)*stride]
    start = frame.find(pattern)
    while start >= 0:
        y, x = divmod(start//3, 1024)
        if start % 3 == 0 and x + len(value)*8 <= 1024 and row <= y < 752:
            if region(frame, x, y-row, len(value)*8) == glyphs:
                return x, y-row
        start = frame.find(pattern, start+1)


def check(art, no_rng):
    ui = desktop['Desktop'](art)

    def keys(*names):
        for name in names:
            ui.key(name)

    def run(word):
        ui.click(32,754)
        ui.click(100,699)
        keys(*word, 'ret')
        ui.move(990,700)

    def shown(label, value, fg=INK, bg=PAPER):
        return ui.wait(label, lambda frame: find(frame, value, fg, bg))

    if no_rng:
        run('passwordgen')
    else:
        ui.click(237,94)
        ui.click(237,94)
        shown('APP+ panel', 'KolibriOS Additional Software', bytes.fromhex('121212'),
              bytes.fromhex('dce0e7'))
        keys('end', 'left', 'left', 'ret')
        ui.move(990,700)
    x, y = shown('PasswordGen opens', 'Password length:')
    x -= 15
    y -= 39
    if no_rng:
        keys('ret')
        shown('generation fails cleanly without the CPU feature', 'CPU random source unavailable.')
        print('PASS: PasswordGen reports unavailable hardware randomness')
        return

    ui.click(x+115,y+75)
    ui.click(x+175,y+75)
    keys('ret')
    digits = {glyph_line(value, INK, CONTROL) for value in '0123456789'}
    ui.wait('ten digits and no other characters', lambda frame: all(
        region(frame,x+174+i*8,y+107,8) in digits for i in range(10))
        and region(frame,x+254,y+107,8) == CONTROL*(8*16))

    ui.click(x+165,y+45)
    keys(*'254', 'ret')
    shown('length validation', 'Enter a length from 1 to 253.')
    keys('ctrl-a', *'253')
    ui.click(x+235,y+75)
    keys('ret')
    shown('empty charset validation', 'Choose at least one character set.')
    ui.click(x+295,y+75)
    keys('ret')
    symbols = {glyph_line(value,INK,CONTROL) for value in '!@#$%^&*_'}
    ui.wait('selected symbol set only', lambda frame: all(
        region(frame,x+174+i*8,y+107,8) in symbols for i in range(24)))
    ui.click(x+327,y+150)
    shown('copy confirmed', 'Copied to clipboard.')
    keys('esc')
    run('clipview')
    title_x, title_y = shown('Clipboard Viewer opens', 'Clipboard Viewer', bytes.fromhex('ade8f4'),
                             bytes.fromhex('182532'))
    size = glyph_line('253',bytes.fromhex('e9edf2'),bytes.fromhex('182532'))
    ui.wait('clipboard contains all 253 bytes', lambda frame:
            region(frame,title_x+64,title_y+40,24) == size)
    print('PASS: APP+ launch, length validation, character sets, 253-byte generation and clipboard transfer')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    parser.add_argument('--no-rng', action='store_true')
    args = parser.parse_args()
    check(args.art_dir, args.no_rng)
