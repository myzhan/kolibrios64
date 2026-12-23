#!/usr/bin/env python3
"""Check localized EasyShot controls against the system Unicode bitmap."""
from io import BytesIO
from pathlib import Path
import runpy
import sys

from PIL import Image

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
root = h['ROOT']
font = (root/'user/charsets/fonts/Unicode-8x16.raw').read_bytes()
fat = runpy.run_path(str(root/'tests/stage2-fs/fat32_model.py'))


def label(text, x=642, y=333, white=False):
    bits = [bool(font[16*ord(c)+row] & (1 << col))
            for row in range(16) for c in text for col in range(8)]
    width = len(text)*8
    def visible(frame):
        start = 3*(y*1024+x)
        bg = frame[start:start+3]
        for i, ink in enumerate(bits):
            p = start + 3*(1024*(i//width)+i%width)
            color = frame[p:p+3]
            if (color == b'\xff'*3 if white else color != bg) != ink:
                return False
        return True
    return visible


def check(art):
    ui = h['Desktop'](art)
    ui.click(32,754)
    ui.click(100,699)
    for key in 'easyshot':
        ui.key(key)
    ui.key('ret')
    ui.wait('Ready', label('Ready.'))
    ui.key('f6')
    ui.wait('Russian status', label('Готов.'))
    ui.wait('Screenshot', label('Скриншот',661,306,True))
    ui.click(858,311)
    ui.move(992,556)
    ui.wait('Delay', label('Задержка в секундах',642,386))
    ui.wait('Folder', label('Путь сохранения скриншота',642,416))
    ui.click(673,445)
    ui.key('end')
    for key in 'programs':
        ui.key(key)
    ui.key('f2')
    ui.wait('Stop', label('Остановить запись',665,306,True))
    ui.key('f6')
    ui.wait('Stop in English', label('Stop recording',677,306,True))
    ui.wait('Custom path', label('/programs/scr_1.png'), timeout=60)
    ui.key('f2')
    ui.wait('Stopped', label('Ready.'))
    ui.key('esc')
    volume = fat['Fat32']((art/'disk.img').read_bytes(),long_names=True)
    with Image.open(BytesIO(volume.read('/programs/scr_1.png'))) as shot:
        assert shot.format=='PNG' and shot.size==(1024,768)
        shot.verify()
    print('PASS EasyShot Russian captions, settings and recording across language changes')


if __name__ == '__main__':
    check(Path(sys.argv[1]))
