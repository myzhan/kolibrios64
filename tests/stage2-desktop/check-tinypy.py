#!/usr/bin/env python3
"""Run TinyPy's own compiler and VM in a terminal on a private FAT32 volume."""
import argparse
import os
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest, snapshot_manifest

HERE = Path(__file__).resolve().parent
SETUP = runpy.run_path(str(HERE/'check-setup.py'))
SESSION = runpy.run_path(str(HERE/'check-ktcc.py'))
ROOT = SETUP['ROOT']
SCRIPT = b"""import file
import calc
import mathproof
import bitwise
import sys
print(sys.version)
print('argv',ARGV[1])
print('bits',bitwise.add(8,3),bitwise.mul(7,3),bitwise.add(-1,0))
print('factorial',calc.fact(10))
numbers = [7,2,3,5]
numbers.sort()
print('list',numbers[0],numbers[-1])
print('float',2.5**2)
print('exponent',1e-4,2.5E+2,0x1e)
try:
    numbers[-50] = 101
except:
    print('caught index')
class Box:
    def __init__(self,n):
        self.value = n
    def add(self,n):
        self.value += n

box = Box(17)
for i in range(5):
    box.add(i)
data = {'answer':box.value}
print('value',data['answer'])
try:
    import math
    print(math.sqrt(-1))
except:
    print('caught domain')
try:
    print(1%0)
except:
    print('caught modulo')
fw = file.open('/test.txt','w')
fw.write('TinyPy')
fw.write(chr(0) + str(data['answer']))
fw.close()
fr = file.open('/test.txt','r')
print('read',fr.read(6),len(fr.read()))
fr.close()
"""
MODULE = b"""def fact(n):
    if n < 2:
        return 1
    return n * fact(n-1)
"""


PYGAME = b"""import pygame
import pygame.locals
from pygame.locals import K_UP
if K_UP != pygame.locals.K_UP:
    raise 'bad key constant'
pygame.init()
start = pygame.time.get_ticks()
s = pygame.display.set_mode((160,120),0,32)
s.set_at((2.9,3.1),(27,182,91))
s.set_at((9,9),(199,43,72))
s.set_at((160,0),(1,2,3))
pygame.display.update((-2,-1,5,5))
clicked = 0
pressed = 0
while True:
    for e in pygame.event.get():
        if e.type == pygame.locals.QUIT:
            raise 'unexpected close'
        if e.type == pygame.locals.MOUSEBUTTONDOWN and e.button == 1:
            clicked = 1
        if e.type == pygame.locals.MOUSEBUTTONUP and clicked:
            if pygame.time.get_ticks() > start:
                pygame.display.flip()
        if e.type == pygame.locals.KEYDOWN and e.key == pygame.locals.K_UP:
            pressed = 1
        if e.type == pygame.locals.KEYUP and e.key == pygame.locals.K_UP and pressed:
            s.set_at((9,9),(38,71,212))
            pygame.display.flip()
    if pressed and pygame.mouse.get_pos()[0] < 0:
        break
"""


def check_pygame(ui, run):
    def pixel(frame,x,y):
        at = ((336+y)*1024+432+x)*3
        return frame[at:at+3]

    run('/programs/tinypy.bin --gui /py/draw.py')
    ui.wait('pygame clipped update', lambda f: pixel(f,2,3)==bytes([27,182,91])
            and pixel(f,9,9)==bytes(3))
    ui.click(512,396)
    ui.wait('pygame click and flip', lambda f: pixel(f,9,9)==bytes([199,43,72]))
    ui.key('up')
    ui.wait('pygame key release', lambda f: pixel(f,9,9)==bytes([38,71,212]))
    ui.move(200,300)
    ui.wait('pygame mouse exit', lambda f: pixel(f,9,9)!=bytes([38,71,212]))

    run('/programs/tinypy.bin --gui /kolibrios/develop/tinypy/julia.py')
    def julia(f):
        start = (396*1024+508)*3
        return f[start:start+3] == bytes([16,24,32])
    ui.wait('Julia first frame', julia)
    ui.click(565,324)
    ui.wait('Julia close', lambda f: not julia(f))


def check_vines(ui, run):
    run('/programs/tinypy.bin --gui /kolibrios/develop/tinypy/vines.py')

    def painted(f):
        # At startup the random vine occupies only a few pixels on black.
        count = sum(800 - f[i:i+2400].count(bytes(3))
                    for i in range(3*(96*1024+112), 3*(696*1024+112), 3072))
        return 0 < count < 240000

    ui.wait('Vines drawing', painted)
    ui.key('esc')
    ui.wait('Vines exit', lambda f: not painted(f))


def check_clicker(ui, run, command='/programs/tinypy.bin --gui /kolibrios/develop/tinypy/clicker.py',
                  click=None, *, startup_timeout=30):
    # Stock script draws a triple-size counter at client (15,100).
    # A set bit fills a 3x3 cell. Diagonal smoothing fills partial cells.
    def counter(digit):
        mask = SESSION['session']['runtime']['glyph_line'](digit, b'1', b'0')

        def visible(frame):
            for i, bit in enumerate(mask):
                x = 25 + (i % 8) * 3
                y = 164 + (i // 8) * 3
                start = (y * 1024 + x) * 3
                filled = all(frame[pos:pos+9] == bytes(9)
                             for pos in (start, start+3072, start+6144))
                if filled != (bit == ord("1")):
                    return False
            return True
        return visible

    run(command)
    ui.wait('TinyPy counter 0', counter('0'), timeout=startup_timeout)
    for digit, x in [('1', 235), ('2', 215)]:
        (click or ui.click)(x, 183)
        ui.wait('TinyPy counter ' + digit, counter(digit))
    ui.click(400, 52)
    two = counter('2')
    ui.wait('TinyPy window closed', lambda frame: not two(frame))


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    # Respect the suite's pinned inputs. Standalone runs can reuse the
    # packaged desktop after unrelated build intermediates were cleaned.
    source = ROOT/'user/desktop-manifest.json'
    if 'K64_TEST_DESKTOP_MANIFEST' in os.environ:
        manifest = fixture_manifest(builder, source)
    else:
        base = ROOT/'build/fs-v1/disk-desktop.img'
        manifest = builder['load_manifest'](snapshot_manifest(base, work/'base-files', ROOT))
        for target, path in builder['load_manifest'](source).items():
            if target == '/PROGRAMS/TINYPY.BIN' or target.startswith('/KOLIBRIOS/DEVELOP/TINYPY/'):
                manifest[target] = ROOT/path
    manifest['/PY/MATHPROOF.PY'] = ROOT/'user/tinypy/test_math.py'
    for name in ('regex', 'testsuite', 'rng', 'extra', 'network'):
        manifest[f'/PY/{name.upper()}.PY'] = ROOT/f'user/tinypy/tests/{name}.py'
    for name, source in [('/PY/DRAW.PY', PYGAME), ('/PY/TEST.PY', SCRIPT), ('/PY/CALC.PY', MODULE),
                         ('/BAD.PY', b'print("before")\nraise "guest error"\n')]:
        path = work/Path(name).name
        path.write_bytes(source.replace(b'\n', b'\r\n'))
        manifest[name] = path
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    art = work/'vm'
    with SETUP['machine'](art, bin_dir, disk):
        ui, run, line, _ = SESSION['compiler_session'](art,disk)
        run('/programs/tinypy.bin /py/network.py')
        line('UDP loopback OK')
        line('TCP loopback OK')
        line('[Program exited] Status 0')
        ui.key('esc')
        check_clicker(ui, run)
        check_pygame(ui, run)
        check_vines(ui, run)
        run('/programs/tinypy.bin /py/extra.py')
        for text in ['random boundaries OK', 'regex boundaries OK', 'random suite OK',
                     '#OK: re tests passed', 'retained match OK', '[Program exited] Status 0']:
            line(text)
        ui.key('esc')
        run('/programs/tinypy.bin /py/test.py guest')
        line('tinypy 1.2')
        for text in ['argv guest', 'bits 11 3 4294967295', 'factorial 3628800', 'list 2 7', 'float 6.250000', 'exponent 0.000100 250 30',
                     'caught index', 'value 27', 'caught domain', 'caught modulo', 'read TinyPy 3', '[Program exited] Status 0']:
            line(text)
        fs = SETUP['FAT'](disk.read_bytes(), long_names=True)
        assert fs.read('/TEST.TXT') == b'TinyPy\x0027'
        assert not any(e.name.upper().endswith('.TPC') for e in fs.readdir('/PY'))
        ui.key('esc')
        run('/programs/tinypy.bin /bad.py')
        line('before')
        line('guest error')
        line('[Program exited] Status 1')
        ui.key('esc')
    print('PASS TinyPy UDP loopback, TCP loopback, pygame, Julia, Vines, ksys Clicker, native compiler, imports, math, bitwise, random, re, classes, recursion, files, exceptions and argv')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-tinypy.',dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
