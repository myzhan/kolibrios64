#!/usr/bin/env python3
"""Check the complete 100-million-sample Buddhabrot render and F8 wallpaper."""
import argparse
import hashlib
from pathlib import Path
import runpy

helpers = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
# Blue plane of an independent single-precision reference with the original XORWOW seeds.
EXPECTED = '332a8d0325568c354bd21b32b3e52ce5e946b3acd5114b73471bf097ff79ac75'


def check(art):
    d = helpers['Desktop'](art)
    asset = (helpers['ROOT'] / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    p = 460 + 300 * 1024
    d.wait('desktop', lambda rgb: rgb[p*3:p*3+3] == asset[p*4:p*4+3][::-1])
    d.menu(1, 10)

    def result(rgb):
        image = b''.join(rgb[3*((74+y)*1024+50):3*((74+y)*1024+650)] for y in range(600))
        if any(image[0::3]) or any(image[1::3]):
            return None
        blue = image[2::3]
        return blue if hashlib.sha256(blue).hexdigest() == EXPECTED else None

    native = d.wait('100-million-sample image', result, timeout=900, interval=1)
    d.key('f8')
    d.key('esc')
    points = [(x, y) for x in range(320, 795, 17) for y in range(130, 713, 19)]
    expected = tuple((0, 0, native[(y*600//768)*600 + x*600//1024]) for x, y in points)
    d.wait('600x600 stretched wallpaper', lambda rgb: helpers['pixels'](rgb, points) == expected)
    print('PASS: all 360000 Buddhabrot pixels, 600x600 client, F8 wallpaper and close')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    check(parser.parse_args().art_dir.resolve())
