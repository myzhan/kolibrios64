#!/usr/bin/env python3
"""Verify Color Slider's original path, rails, and packed RGB display."""
import argparse
from pathlib import Path
import runpy
import time

image = runpy.run_path(str(Path(__file__).with_name('check-virtdisk.py')))
desktop = image['desktop']
runtime = desktop['runtime']


def check(art):
    ui = image['ImageDesktop'](art)
    title = 'Open a program'
    glyphs = runtime['glyph_line'](title, bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
    width = len(title) * 24

    def run_dialog(frame):
        for x,y in ((214,252), (342,372)):
            start = 3*(1024*y+x)
            if all(frame[start+j*3072:start+j*3072+width] == glyphs[j*width:(j+1)*width]
                   for j in range(16)):
                return x,y
        return None

    def swatch(color):
        def matches(frame):
            return desktop['pixels'](frame, [(260,230),(275,245)]) == (color,color)
        return matches

    ui.key('meta_l-r')
    x,y = ui.wait('Run dialog', run_dialog)
    path = '/kolibrios/develop/examples/cslide'
    ui.type_line(path)
    ui.text('original Color Slider path', x+2, y+73, path, 'e9edf2', '263b4c')
    ui.key('ret')
    ui.wait('initial gray swatch', swatch((128,128,128)))
    ui.click(122,159)
    ui.wait('R at the upper limit', swatch((255,128,128)))
    ui.click(212,300)
    ui.wait('B at the lower limit', swatch((255,128,0)))
    ui.move(167,229)
    runtime['monitor'](art, 'mouse_button 1')
    time.sleep(.15)
    ui.move(167,204)
    ui.wait('G follows a held pointer between limits', swatch((255,177,0)))
    runtime['monitor'](art, 'mouse_button 0')
    ui.text('packed RGB as a decimal integer', 234,196,str(0xffb100),'000000','ffffff')
    ui.key('esc')
    ui.wait('Color Slider closed', lambda frame: not swatch((255,177,0))(frame))
    print('PASS Color Slider original path, RGB endpoints, drag and decimal value')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('path', type=Path)
    check(parser.parse_args().path.resolve())
