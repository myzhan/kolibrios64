#!/usr/bin/env python3
"""Verify TinyGL texture rendering and screen transitions on the native desktop."""
import argparse
from pathlib import Path
import runpy
import tempfile

here = Path(__file__).resolve().parent
hw = runpy.run_path(str(here/'check-hardware-boot.py'))
ui = runpy.run_path(str(here/'demo-session.py'))
match = runpy.run_path(str(here/'check-mp3info.py'))['matches']
root = hw['REPO']


def check(art,bin_dir):
    logo = (root/'user/cubetext/logio.bmp').read_bytes()
    palette = {logo[i:i+3][::-1] for i in range(54,1078,4)}
    serial = art/'serial.log'
    with hw['machine'](art,bin_dir,root/'build/fs-v1/disk-desktop.img',
                       cpus=2,memory=256,serial=f'file:{serial}'):
        d = ui['Desktop'](art)
        d.wait('desktop',lambda _: serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
        def launch(command):
            d.key('meta_l-r')
            d.wait('Run',lambda f:any(match(f,x,y,'Open a program',bytes.fromhex('ade8f4'),
                   bytes.fromhex('182532')) for x,y in ((214,252),(342,372))))
            for c in command:
                d.key({' ':'spc','@':'shift-2','/':'slash','-':'minus'}.get(c,c))
            d.key('ret')

        def label(rgb,x,y,text):
            return match(rgb,x,y,text,b'\xff'*3,bytes(3))

        def texture(rgb,x,y,radius):
            sample = [rgb[i:i+3] for row in range(y-radius,y+radius,5)
                      for col in range(x-radius,x+radius,5) for i in [3*(row*1024+col)]]
            colors = set(sample)
            return sample if len(colors & palette)>16 and len(colors-palette-{bytes(3)})<4 else None

        def window(rgb):
            return label(rgb,108,126,'TinyGL in KolibriOS') and label(rgb,400,126,'FPS:') and texture(rgb,300,334,120)

        launch('cubetext')
        initial = d.wait('original logo and title',window)
        d.wait('rotating textured cube',lambda f: window(f) and window(f)!=initial)
        d.key('f')
        d.wait('full screen',lambda f: label(f,600,2,'ESC - exit') and texture(f,512,394,210))
        d.key('f')
        d.wait('restore window',window)
        d.key('esc')
        d.wait('window exit',lambda f:not label(f,108,126,'TinyGL in KolibriOS'))
        launch('/sys/demos/cubetext @ss')
        def saver(f):
            return f[:3]==bytes(3) and not label(f,8,2,'TinyGL in KolibriOS') and texture(f,512,384,210)
        first = d.wait('saver',saver)
        d.wait('saver keeps animating',lambda f: saver(f) and saver(f)!=first)
        d.move(518,387)
        d.wait('motion wakes saver',lambda f:f[:3]!=bytes(3))
        launch('term --exec /sys/@ss')
        terminal = runpy.run_path(str(here/'check-whois.py'))['terminal_text']
        d.wait('screen saver monitor rearmed',terminal('[Program exited] Status 0'))
    print('PASS CubeText logo, animation, fullscreen switch, restore, Escape and saver wake')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-cube.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
