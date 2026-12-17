#!/usr/bin/env python3
"""Check native fullscreen patterns, indexed images and animation on odd scanlines."""
import argparse
from pathlib import Path
import runpy
import tempfile
import time

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
DEMO = runpy.run_path(str(HERE / 'demo-session.py'))
NEWTON = runpy.run_path(str(HERE / 'check-newfract.py'))
ROOT = HW['REPO']
BLACK = bytes(3)
WHITE = b'\xff' * 3


def check(art, bin_dir):
    serial = art / 'serial.log'
    disk = ROOT / 'build/fs-v1/disk-desktop.img'
    with HW['machine'](art, bin_dir, disk, serial=f'file:{serial}', cpus=2, memory=256):
        wait = HW['wait_frame']
        wait(art, 'boot', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
        ui = DEMO['Desktop'](art)

        def launch(command):
            ui.key('meta_l-r')
            time.sleep(.5)
            for char in command:
                ui.key({' ': 'spc', '@': 'shift-2'}.get(char, char))
            ui.key('ret')
            time.sleep(.6)

        def inspect(name, probe):
            def sample(frame):
                w, h, rgb = HW['runtime']['parse_ppm'](frame, qemu_row_padding=True)
                sw, sh = min(w, h*width//height), min(h, w*height//width)
                left, top = (w-sw)//2, (h-sh)//2

                def pixel(x, y):
                    px = left + (x*sw+width-1)//width
                    py = top + (y*sh+height-1)//height
                    offset = 3*(py*w+px)
                    return rgb[offset:offset+3]
                return probe(pixel)
            wait(art, name, sample)

        width, height = 1367, 793
        launch('cropflat logical xs1367 ys793')
        launch('disptest')
        inspect('placement', lambda p: all(p(x, y) == WHITE for x, y in
                [(0, 1), (683, 1), (1366, 1), (1, 396), (1, 792)]) and p(1, 1) == BLACK)
        ui.key('spc')
        inspect('grid', lambda p: p(1280, 767) == p(1281, 768) == WHITE and p(1281, 767) == BLACK)
        ui.key('esc')
        launch('rainbow')
        ui.key('f5')
        inspect('rainbow', lambda p: p(0, 0) == p(1366, 792) == bytes.fromhex('f0f8ff'))
        ui.key('esc')
        time.sleep(.4)
        ui.key('esc')
        launch('newfract @ss')
        coords = [(0, 0), (250, 0), (70, 271), (-23, 212), (161, 87), (0, 396)]
        inspect('newton', lambda p: all(p(683+x, 396+y) == p(683+x, 396-y) ==
                NEWTON['expected'](x, -y) for x, y in coords))
        ui.key('esc')

        def animation(name, predicate):
            launch(name)
            grid = [(x, y) for y in range(0, height, 5) for x in range(0, width, 5)]
            inspect(name, lambda p: predicate({p(x, y) for x, y in grid}))
            ui.key('esc')
            inspect(name+'-exit', lambda p: p(15, 10) not in (BLACK, WHITE))

        animation('web', lambda colors: colors == {BLACK, WHITE})
        animation('spiral', lambda colors: BLACK in colors and len(colors) > 50 and
                  all(c == BLACK or (min(c) == 0 and max(c) == 255) for c in colors))
        animation('zeroline', lambda colors: BLACK in colors and len(colors) > 5 and
                  len(colors) < 1500)

        launch('cubeline')
        ui.key('f')

        def cube(p):
            # Sample the text overlay at its native coordinates and check
            # that the second depth-buffer band also contains RGB lines.
            font = (ROOT / 'user/charsets/fonts/cp866-8x16.raw').read_bytes()
            glyph = font[ord('T')*16:ord('T')*16+16]
            if any(p(8+x, 8+y) != (WHITE if row & (128 >> x) else BLACK)
                   for y, row in enumerate(glyph) for x in range(8)):
                return False
            return len({p(x, y) for y in range(512, 650, 2) for x in range(440, 920, 2)}) > 40
        inspect('cube', cube)
        ui.key('f')
        inspect('cube-window', lambda p: p(15, 10) not in (BLACK, WHITE))
        ui.key('esc')

        width, height = 800, 480
        launch('cropflat logical xs800 ys480')
        launch('crownscr')

        def crown(p):
            gray = {p(x, y) for y in range(0, height, 3) for x in range(159, 639, 3)}
            return (len(gray) > 8 and all(min(c) == max(c) for c in gray) and
                    all(p(x, y) == BLACK for y in range(0, height, 4)
                        for x in (*range(0, 159, 4), *range(639, width, 4))))
        inspect('crown', crown)
        ui.key('esc')
        inspect('restored', lambda p: p(15, 10) not in (BLACK, WHITE))
        launch('nsider')
        inspect('nsider-menu', lambda p: any(p(x, y) == bytes.fromhex('ff0000')
                for y in range(240, 252) for x in range(240, 336)))
        ui.key('ret')
        inspect('nsider-floor', lambda p: p(176, 400) == p(600, 400) == WHITE and
                p(159, 400) == p(640, 400) == BLACK)
    print('PASS: native DispTest, Rainbow, Newton, Web, Spiral, Zeroline, Crown, Cubeline and N-Sider')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-native-demos.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
