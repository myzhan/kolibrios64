#!/usr/bin/env python3
"""Open native example source in Tinypad and run its assembled binary."""
import argparse
from pathlib import Path
import runpy

helpers = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
ROOT = helpers['ROOT']
runtime = helpers['runtime']


def check(art):
    d = helpers['Desktop'](art)
    pos = 460 + 1024 * 300
    bg = (ROOT/'kernel/desktop/assets/classic-base.bgrx').read_bytes()[4*pos:4*pos+3][::-1]
    d.wait('desktop', lambda rgb: rgb[3*pos:3*pos+3] == bg)
    d.click(32, 754)
    d.click(100, 466)
    d.click(300, 492)
    d.wait('Tinypad example document', lambda rgb: helpers['editor_title'](rgb, '/EXAMPLE.ASM'))
    d.key('esc')
    d.click(32, 754)
    d.click(100, 699)
    for k in (*'example','ret'):
        d.key(k)
    text=b'It looks like you have just compiled'
    font=(ROOT/'user/charsets/fonts/cp866-6x9.raw').read_bytes()
    points = [(120 + 6*i+x, 135+y) for y in range(9) for i in range(len(text)) for x in range(6)]
    expected = tuple((34,68,102) if font[ch*9+y] & (1<<x) else (255,255,255)
                     for y in range(9) for ch in text for x in range(6))
    d.wait('native example text', lambda rgb: helpers['pixels'](rgb, points)==expected)
    d.key('esc')
    print('PASS: development menu opens /EXAMPLE.ASM and the sample executable draws the original glyphs')


if __name__ == '__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir',type=Path)
    check(parser.parse_args().art_dir.resolve())
