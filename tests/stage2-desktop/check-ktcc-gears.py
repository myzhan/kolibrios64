#!/usr/bin/env python3
"""Rebuild Mesa Gears on K64 and check actual TinyGL rendering and exclusive presentation."""
import argparse
import os
from pathlib import Path
import runpy
import shutil
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
setup = runpy.run_path(str(HERE/'check-setup.py'))
ktcc = runpy.run_path(str(HERE/'check-ktcc.py'))
SDK = '/KOLIBRIOS/DEVELOP/TCC/'
GEARS = SDK+'GEARS/'
DEF = SDK+'LIB/TINYGL.DEF'
LIBM = SDK+'LIB/LIBM.A'
TITLE = 'Gears (F - full screen, ESC - exit)'
CELLS = (ROOT/'user/charsets/fonts/cp866-6x9.raw').read_bytes()


def imports(image):
    magic, header, _, flags, libs, count, end, _ = struct.unpack_from('<8sIIQIIII', image)
    assert magic==b'K64APP01' and flags&2 and libs==1 and end<=4096
    name, = struct.unpack_from('<I', image, header)
    assert image[name:image.index(0, name, end)].upper()==b'/LIB/TINYGL.K64'
    functions = set()
    for i in range(count):
        _, library, symbol = struct.unpack_from('<III', image, header+4+i*12)
        assert library==0 and symbol<end
        functions.add(image[symbol:image.index(0, symbol, end)].decode('ascii'))
    required = {'tgl_open', 'glClose', 'glGenLists', 'glCallList', 'glNewList', 'glEndList',
                'glBegin', 'glEnd', 'glVertex3f', 'glNormal3f', 'glMaterialfv', 'glLightfv',
                'glFrustum', 'gluPerspective', 'glViewport', 'glRotatef', 'glFlush'}
    assert required <= functions, functions
    return len(functions)


def read_fps(rgb, x, y):
    # Recover the numeric glyphs of fps.c, including a nonzero count.
    digits = {CELLS[ch*9:ch*9+7]: ch-48 for ch in range(48, 58)}
    value = 0
    for i in range(4):
        bits = bytearray()
        for r in range(7):
            p = 3*((y+8+r)*1024 + x+330+6*i)
            bits.append(sum(1<<b for b in range(5) if rgb[p+3*b:p+3*b+3]==b'\xfa'*3))
        if bytes(bits) in digits:
            value = value*10+digits[bytes(bits)]
    return value


def scene(rgb, full=False):
    if full:
        if any(rgb[i:i+3]!=bytes(3) for i in (0, 1023*3, 767*3072, len(rgb)-3)):
            return None
        x, y, w, h = 0, 0, 1024, 768
    else:
        if not setup['RUNTIME']['caption_at'](rgb, TITLE, 108, 104):
            return None
        x, y, w, h = 100, 124, 400, 400
    masks = [set(), set(), set()]
    shades = [set(), set(), set()]
    for row in range(y+24, y+h, 4):
        for col in range(x, x+w, 4):
            p = 3*(1024*row+col)
            r, g, b = rgb[p:p+3]
            if r > 2*max(g, b):
                wheel = 0
            elif g > 2*max(r, b):
                wheel = 1
            elif b > 2*max(r, g):
                wheel = 2
            else:
                continue
            masks[wheel].add(p)
            shades[wheel].add((r, g, b))
    if min(map(len, masks)) < 100 or min(map(len, shades)) < 4:
        return None
    middle = 3*1024*(y+h//2)
    if max(masks[2]) < middle < min(max(masks[0]), max(masks[1])):
        return masks


def check_uhd(work, bin_dir, executable, module):
    # Put the linked guest executable at the original distribution path.
    # The standard probe changes the logical desktop before launching it.
    original = runpy.run_path(str(HERE/'check-gears-4k.py'))
    hw, inspect = original['hw'], original['scene']
    work.mkdir()
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    tool = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    for src, dst, flags in ((ROOT/'kernel/boot/bootx64.asm', 'BOOTX64.EFI', ['-iK64_GOP_4K = 1']),
                            (HERE/'gears-4k-launch.asm', 'run.bin', [])):
        subprocess.run([tool, "-iInclude 'fasm2.inc'", *flags, src, work/dst],
                       env=dict(os.environ, INCLUDE=str(fork/'include')), check=True)
    shutil.copyfile(bin_dir/'KERNEL64.BIN', work/'KERNEL64.BIN')
    (work/'gears.bin').write_bytes(executable)
    files = {'/PROGRAMS/RUN.BIN': work/'run.bin', '/KOLIBRIOS/3D/GEARS': work/'gears.bin',
             '/LIB/TINYGL.K64': module}
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=files, include_roms=False)[0])
    art = work/'vm'
    serial = art/'serial.log'
    with hw['machine'](art, work, disk, memory=512, serial=f'file:{serial}', vga='none',
                       devices=('VGA,vgamem_mb=64,xres=3840,yres=2160',)):
        ui = original['demo']['Desktop'](art)
        def wait(probe):
            return hw['wait_frame'](art, 'gears', probe)
        wait(lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
        ui.key('meta_l-r')
        wait(inspect)
        ui.key('f')
        first = wait(lambda ppm: inspect(ppm, True))
        wait(lambda ppm: (now:=inspect(ppm, True)) and all(a!=b for a,b in zip(first, now)))
        ui.key('f')
        wait(inspect)
        ui.key('esc')
        wait(lambda ppm: not inspect(ppm))
    print('PASS guest-built /KOLIBRIOS/3D/GEARS rotating on native 3840x2160 GOP, restore and exit')


def check(work, bin_dir, uhd=False, app=None):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN', '/LIB/TINYGL.K64',
             DEF, LIBM, SDK+'BUILD/GEARS.RSP')
    manifest = {p: f for p, f in files.items() if p in paths or p.startswith((SDK+'INCLUDE/', GEARS))}
    for name in ('main.c', 'fps.c', 'gl/gl.h', 'gl/glu.h'):
        source = Path(manifest[GEARS+name.upper()]).read_bytes()
        assert source==(ROOT/'user/gears/upstream'/name).read_bytes()
        relative = 'develop/libraries/TinyGL/include/GL/' if name.startswith('gl/') else 'demos/gears/'
        ref = ROOT.parent/'kolibrios/programs'/relative/Path(name).name
        if ref.is_file():
            assert source==ref.read_bytes(), name
    if app is not None:
        manifest = {p:f for p,f in manifest.items() if p in ('/LIB/TINYGL.K64','/PROGRAMS/RUN.BIN')}
        manifest['/TEST.BIN'] = app
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work/'vm'
    with setup['machine'](art, bin_dir, disk, memory=256):
        ui, run, line, binary = ktcc['compiler_session'](art, disk)
        if app is None:
            run('tcc @'+SDK.lower()+'build/gears.rsp -MD -o /test.bin')
            line('TCC: /test.bin')
            line('[Program exited] Status 0')
            ui.key('esc')
            deps = ktcc['Fat32'](disk.read_bytes(), long_names=True).read('/TEST.D').upper().split()
            for name in (DEF, LIBM, GEARS+'MAIN.C', GEARS+'FPS.C', GEARS+'GL/GL.H', GEARS+'GL/GLU.H'):
                assert name.encode() in deps, (name, deps)
        executable = binary()
        if app is not None:
            assert executable == Path(app).read_bytes()
        count = imports(executable)
        assert count == 25, count
        print('PASS guest', 'KTCC' if app is None else 'TinyCC', 'Gears with', count, 'TinyGL imports')
        pixels = setup['DESKTOP']['pixels']
        probes = [(0, 767), (1023, 767), (300, 103), (237, 245), (243, 396)]
        background = ui.wait('desktop', lambda f: pixels(f, probes))

        def rotate(full=False):
            start = ui.wait('lit TinyGL gears', lambda f: scene(f, full))
            ui.wait('three rotating meshes', lambda f: (now:=scene(f, full)) and
                    all(a!=b for a,b in zip(start, now)))
            ui.wait('FPS counter', lambda f: read_fps(f, 0, 0) if full else read_fps(f, 100, 124))
            return start

        run('/test.bin')
        window = rotate()
        ui.key('f')
        display = rotate(True)
        assert all(len(b)>2*len(a) for a,b in zip(window, display))
        ui.key('f')
        rotate()
        ui.key('f')
        ui.wait('fullscreen again', lambda f: scene(f, True))
        ui.key('esc')
        ui.wait('desktop after fullscreen', lambda f: pixels(f, probes)==background)
        run('/test.bin')
        ui.wait('relaunch', scene)
        ui.click(487, 112)
        ui.wait('window closed', lambda f: pixels(f, probes)==background)
        print('PASS Gears RGB materials, rotation, FPS, F fullscreen cycle, Escape and title close')
    if uhd:
        check_uhd(work/'uhd', bin_dir, executable, files['/LIB/TINYGL.K64'])


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--uhd', action='store_true', help='also run guest-built Gears on a 4K logical desktop')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-gears.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.uhd)
