#!/usr/bin/env python3
"""Exercise the h2d2b edit field with the emulated USB mouse and keyboard."""
import argparse
from functools import lru_cache
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
glyphs = lru_cache(maxsize=128)(setup['RUNTIME']['glyph_line'])
APP = '/SYS/DEVELOP/H2D2B'
TEXT, BACK, TITLE, PANEL, SELECTED = (bytes.fromhex(c) for c in
                                     ('e9edf2', '182532', 'ade8f4', '263b4c', '365672'))


def matches(frame, x, y, text, fg=TEXT, bg=BACK):
    pattern = glyphs(text, fg, bg)
    w = len(text)*24
    return all(frame[i:i+w] == pattern[r*w:r*w+w]
               for r in range(16) for i in [(1024*(y+r)+x)*3])


def exercise(ui):
    setup['AC97SND']['run_command'](ui, APP.lower())

    def window(frame):
        return next(((x, y) for x, y in ((192, 224), (320, 344))
                     if matches(frame, x+24, y+18, 'Base Converter', TITLE)), None)

    x, y = ui.wait('base converter', window)
    left, top = x+32, y+174

    def keys(*names):
        for key in names:
            ui.key(key)

    def field(text, caret, anchor=None, overwrite=False):
        lo, hi = sorted((caret, caret if anchor is None else anchor))
        parts = ((0, text[:lo], PANEL), (lo, text[lo:hi], SELECTED),
                 (hi, text[hi:]+' ', PANEL))

        def expected(frame):
            i = ((top+16)*1024+left+8*caret)*3
            return (frame[i:i+21] == TITLE*7 and
                    matches(frame, x+584, top, 'OVR' if overwrite else '   ', TITLE, PANEL)
                    and all(matches(frame, left+8*offset, top, s, TEXT, bg)
                            for offset, s, bg in parts if s))

        ui.wait(f'input {text!r}, caret {caret}, selection {lo}..{hi}, overwrite {overwrite}',
                expected)

    def point(column):
        return left+8*column, top+6

    def drag(start, end):
        ui.drag(point(start), point(end))
        ui.move(940, 690)

    keys(*'123456')
    drag(1, 4)
    field('123456', 4, 1)
    keys('ctrl-c', 'end', 'ctrl-v')
    field('123456234', 9)
    drag(5, 2)
    field('123456234', 2, 5)
    keys('ctrl-x')
    field('126234', 2)
    keys('ctrl-v')
    field('123456234', 5)
    print('PASS h2d2b drag in both directions, copy, cut and paste')

    # Move beyond the client on each side, then type after releasing the
    # mouse. Subsequent motion must not continue changing the selection.
    drag(3, -6)
    field('123456234', 0, 3)
    drag(3, 78)
    field('123456234', 9, 3)
    keys('4')
    field('1234', 4)
    ui.click(*point(2))
    ui.click(*point(2))
    ui.move(940, 690)
    field('1234', 4, 0)
    keys('1', 'a', 'h', 'kp_enter')
    field('1AH', 3)
    ui.wait('hex conversion via keypad Enter', lambda f: matches(f, x+96, y+78, '26 '))
    print('PASS h2d2b drag beyond client bounds, double-click and keypad Enter')

    keys('home', 'insert', '2')
    field('2AH', 1, overwrite=True)
    keys('shift-right', 'f')
    field('2FH', 2, overwrite=True)
    keys('insert', '0')
    field('2F0H', 3)
    keys('shift-home')
    field('2F0H', 0, 3)
    keys('ctrl-v')
    field('345H', 3)
    keys('shift-end', 'delete', 'ret')
    field('345', 3)
    ui.wait('decimal after removing suffix', lambda f: matches(f, x+96, y+126, '0000000000000159'))
    keys('ctrl-a', 'backspace')
    field('', 0)
    ui.key('esc')
    ui.wait('converter exits', lambda f: not window(f))
    print('PASS h2d2b overwrite, insert, Shift selection, replacement, delete and exit')


def check(work, bin_dir, app):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', APP)}
    if app is not None:
        manifest[APP] = app.resolve()
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    with setup['machine'](work / 'vm', bin_dir, disk, pcie=True) as ui:
        exercise(ui)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--app', type=Path, help='test a separately assembled h2d2b.bin')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-h2d.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.app)
