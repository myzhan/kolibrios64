#!/usr/bin/env python3
"""Bootstrap TinyPy in a guest with no installed interpreter, then exercise its VM."""
import argparse
import json
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']
SDK = suite['SDK']
PROJECT = SDK+'TINYPY/'
RECIPE = SDK+'BUILD/TINYPY.RSP'
EXAMPLES = '/KOLIBRIOS/DEVELOP/TINYPY/'

SCRIPT = b"""import sys
import math
import bitwise
import random
import re
import calc
print(sys.version)
print('arg', ARGV[1])
print('factorial', calc.fact(10))
print('bits', bitwise.add(8,3), bitwise.mul(7,3))
print('sqrt', math.sqrt(169))
print('numbers', -17, 0x1e, 1e-4, number('-4294967297'))
random.seed(42)
r = random.random()
random.seed(42)
assert(0 <= r and r < 1 and r == random.random())
print('repeatable')
print('match', re.search('[0-9]+','k64app').group(0))
class Box:
    def __init__(self,n):
        self.value = n
    def add(self,n):
        self.value += n
box = Box(17)
for i in range(5):
    box.add(i)
print('class', box.value)
try:
    raise 'inside'
except:
    print('caught exception')
"""
MODULE = b"""def fact(n):
    if n <= 1: return 1
    return n * fact(n-1)
"""
IO = b"""import file
f = file.open('/bytes.datZ'[:-1], 'w')
f.writelines(['a',chr(0),'c'])
assert(f.size == 3 and f.pos == 3)
f.close()
f = file.open('/bytes.dat','a')
f.write('d')
f.close()
f = file.open('/bytes.dat')
s = f.read()
assert(len(s)==4 and s[1]==chr(0) and f.pos == 4 and f.size == 4)
assert(len(f.read())==0)
f.close()
try:
    f.read()
except:
    print('closed file')
"""
DRAW = b"""import pygame
pygame.init()
surface = pygame.display.set_mode((320,200))
surface.set_at((9,9),(199,43,72))
pygame.display.flip()
alive = 1
while alive:
    for e in pygame.event.get():
        if e.type == pygame.locals.KEYDOWN:
            surface.set_at((9,9),(38,71,212))
            pygame.display.update((9,9,1,1))
        if e.type == pygame.locals.QUIT:
            alive = 0
"""


def graphics(work, bin_dir, files, binary, cache):
    # Use only the newly compiled executable and cached module. The Python
    # source of calc is intentionally absent from this second volume.
    payloads = {'/TP.BIN': binary, '/CALC.TPC': cache,
                '/DRAW.PY': b'import calc\nassert(calc.fact(6)==720)\n'+DRAW}
    manifest = {'/CLICKER.PY': files[EXAMPLES+'CLICKER.PY'],
                '/PROGRAMS/RUN.BIN': files['/PROGRAMS/RUN.BIN']}
    for name, payload in payloads.items():
        path = work/name[1:]
        path.write_bytes(payload)
        manifest[name] = path
    disk = work/'gui.img'
    disk.write_bytes(suite['builder']['build_image'](manifest=manifest, include_roms=False)[0])
    art = work/'gui'
    with suite['setup']['machine'](art, bin_dir, disk, pcie=True, memory=256):
        ui, run, _, _ = suite['ktcc']['compiler_session'](art, disk)
        original = runpy.run_path(str(HERE/'check-tinypy.py'))
        def click(x, y):
            # The script does not handle keys. A pending key must not
            # prevent the next mouse press and release from reaching it.
            ui.key('a')
            ui.move(x, y)
            monitor = original['SESSION']['session']['runtime']['monitor']
            pos = (165*1024+185)*3
            edge = ui.wait('button ready', lambda f: f[pos:pos+3])
            monitor(art, 'mouse_button 1')
            try:
                ui.wait('button down', lambda f: f[pos:pos+3] == bytes(c^255 for c in edge))
            finally:
                monitor(art, 'mouse_button 0')
        # The guest-built interpreter compiles both scripts from source
        # before drawing. Keep the normal event deadlines after first paint.
        original['check_clicker'](ui, run, '/tp.bin /clicker.py', click, startup_timeout=90)
        print('PASS guest-built TinyPy, original Clicker, ksys window, two clicks and exit')
        run('/tp.bin /draw.py')
        pos = ((248+9)*1024+192+9)*3
        ui.wait('cached import and SDL flip', lambda f: f[pos:pos+3] == bytes([199,43,72]), timeout=90)
        ui.key('a')
        ui.wait('pygame update', lambda f: f[pos:pos+3] == bytes([38,71,212]))
        ui.click(500,236)
        ui.wait('pygame close', lambda f: f[pos:pos+3] != bytes([38,71,212]))
        print('PASS TinyPy bytecode-only import and pygame SDL flip, key, update and quit')


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {k:v for k,v in files.items() if k.startswith(PROJECT) or k in (RECIPE, SDK+'LIB/LIBSDL.A')}
    vm = Path(extra[PROJECT+'VM.C']).read_text()
    scanner = vm.split('static const char scanner[] =',1)[1].split(';',1)[0]
    source = ''.join(json.loads(line) for line in scanner.splitlines() if line.strip())
    assert source.startswith('import tokenize\n') and source in (ROOT/'user/tinypy/bootstrap.py').read_text()
    for name in ('HELLO.PY','RW_FILE.PY'):
        extra['/'+name] = files[EXAMPLES+name]
    for name, payload in [('test.py',SCRIPT),('calc.py',MODULE),('io.py',IO),
                          ('bad.py',b"print('before')\nraise 'guest error'\n")]:
        path = work/name
        path.write_bytes(payload)
        extra['/'+name.upper()] = path
    commands = ['@'+RECIPE.lower()+' -MD -o /tp.bin',
                '!/tp.bin /hello.py', '!/tp.bin /test.py native64',
                '!/tp.bin /rw_file.py', '!/tp.bin /io.py', '!/tp.bin /bad.py']
    results = suite['run_batch'](work, bin_dir, extra, commands, memory=256)
    for code, log in results[:-1]:
        assert code == 0, (code, log[-700:])
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    binary = fs.read('/TP.BIN')
    assert binary.startswith(b'K64APP01')
    deps = fs.read('/TP.D').upper()
    for name in (b'TPMAIN.C', b'TINYPY.C', b'BC.C', b'MODULES.C', b'LIBSDL.A', b'SETJMP.O'):
        assert name in deps, (name, deps)
    assert b'6 720' in results[1][1]
    for line in (b'tinypy 1.2+SVN', b'arg native64', b'factorial 3628800', b'bits 11 3',
                 b'sqrt 13', b'numbers -17 30 0.000100 -4294967297', b'repeatable', b'match 64', b'class 27', b'caught exception'):
        assert line in results[2][1], (line, results[2])
    assert b'I love KolibriOS' in results[3][1] and fs.read('/MY.TXT') == b'I love KolibriOS'
    assert b'closed file' in results[4][1] and fs.read('/BYTES.DAT') == b'a\0cd'
    status, trace = results[5]
    assert status and b'guest error' in trace and b'line 2' in trace, results[5]
    cache = fs.read('/CALC.TPC')
    assert cache and cache != MODULE
    print('PASS KTCC TinyPy, script compiler, imports, modules, exceptions and file I/O')
    graphics(work, bin_dir, files, binary, cache)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-build-tinypy.') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
