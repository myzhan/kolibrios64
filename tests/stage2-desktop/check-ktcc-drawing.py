#!/usr/bin/env python3
"""Compile C graphics calls in the guest and compare both complete client surfaces."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, builder = suite['ROOT'], suite['builder']
runtime = suite['setup']['RUNTIME']
LIB = suite['SDK']+'LIB/'


def put(canvas, x, y, color):
    if x < 320 and y < 200:
        offset = (320*y+x)*3
        canvas[offset:offset+3] = color.to_bytes(3, 'big')


def pixels(work):
    # Share all octants, endpoint rounding, invert and clipping vectors with
    # the native syscall test, but pass unpacked fields through real C calls.
    commands, expected = runpy.run_path(str(HERE/'check-draw-primitives.py'))['fixture']()
    lines = ['static void primitives(void) {']
    for op, a, b, c in struct.iter_unpack('<4I', commands):
        if op == 156:
            lines.append(f'    _ksys_draw_pixel({a}u,{b}u,{c}u);')
        elif op == 157:
            lines.append(f'    _ksys_draw_bar({a>>16},{b>>16},{a&65535},{b&65535},{c}u);')
        elif op == 158:
            lines.append(f'    _ksys_draw_line({a>>16},{b>>16},{a&65535},{b&65535},{c}u);')
        elif op:
            raise ValueError(op)
    lines.append('}')
    source = (HERE/'ktcc-drawing.c').read_text()
    original = suite['REFERENCE'].parents[1]/'demos/gears/fps.c'
    if original.is_file():
        statement = next(s.strip() for s in original.read_text().splitlines()
                         if '_ksys_draw_number(' in s)
        if statement not in source:
            raise AssertionError('gears fps.c call changed')
    (work/'drawing.c').write_text(source.replace('#include "prims.h"', '\n'.join(lines)))

    for x in range(315, 319):
        put(expected, x, 197, 0x217acc)
    put(expected, 319, 197, 0xde8533)
    put(expected, 319, 198, 0xbca987)
    for x, y in ((15, 4), (318, 199)):
        for i, ink in enumerate((0x445566, 0x778899, 0xaabbcc, 0x112233, 0xddeeff, 0x563412)):
            put(expected, x+i%3, y+i//3, ink)
    for y, bits in enumerate((0xa5, 0x3c), 4):
        for x in range(8):
            put(expected, 22+x, y, 0xfe3298 if bits & (128 >> x) else 0x12a345)

    def text(x, chars, color, bg=None, tall=False):
        font = 'Unicode-8x16.raw' if tall else 'cp866-6x9.raw'
        raw = (ROOT/'user/charsets/fonts'/font).read_bytes()
        w, h = (8, 16) if tall else (6, 9)
        for code in chars:
            for row in range(h):
                bits = raw[code*h+row]
                for col in range(w):
                    if bits & (1 << col):
                        put(expected, x+col, 3+row, color)
                    elif bg is not None:
                        put(expected, x+col, 3+row, bg)
            x += w

    text(38, b'K64', 0xabc456)
    text(90, b'3456', 0xfafafa)
    text(120, b'4294967295', 0x123456)
    text(205, b'42', 0xabcdef, 0x345678, True)
    text(250, b'0', 0x765432, 0xedcbab)
    text(267, b'91', 0xcafeba)
    return expected


def buttons():
    # Reference rows from kernel/trunk/gui/button.inc for the two selected
    # colors. The second button changes R and B, but G is too dark to step.
    expected = bytearray()
    for y in range(200):
        expected.extend((0x12346a-min(y, 106)).to_bytes(3, 'big')*320)
    flat = [0x523936, 0xd2b9b6] + [0xa4726c]*17 + [0x291c1b*3, 0x291c1b*2]
    gradient = ([0x7c0254, 0xfc82d4] + [0xf804a8-i*0x020003 for i in range(17)]
                + [0x35011d*3, 0x35011d*2])
    for x, rows, side in ((10, flat, 0x523936), (110, gradient, 0x740248)):
        for y, ink in enumerate(rows, 20):
            for col in range(x+1, x+70):
                put(expected, col, y, ink)
            if 20 < y < 40:
                put(expected, x, y, side)
                put(expected, x+70, y, side)
    for y in range(22, 39):
        put(expected, 11, y, 0xd2b9b6)
        put(expected, 79, y, 0x7b5551)
    return expected


def crop(frame):
    return b''.join(frame[i:i+960] for y in range(134, 334) for i in [(y*1024+110)*3])


def check(work, bin_dir):
    files = suite['fixture_manifest'](builder, ROOT/'user/desktop-manifest.json')
    apps = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN', LIB+'LIBC.A')
    manifest = {p: f for p, f in files.items() if p in apps or '/TCC/INCLUDE/' in p}
    first, second = pixels(work), buttons()
    manifest['/D.C'] = work/'drawing.c'
    manifest['/CRT.O'] = files[LIB+'CRT0.O']
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work/'vm'

    def caption(frame, text):
        if runtime['caption_at'](frame, 'Failed', 118, 114):
            raise AssertionError('C drawing API check failed')
        return runtime['caption_at'](frame, text, 118, 114)

    def surface(title, expected):
        def match(frame):
            if not caption(frame, title):
                return False
            actual = crop(frame)
            if actual != expected:
                pos = next(i//3 for i, pair in enumerate(zip(actual, expected)) if pair[0] != pair[1])
                rgb = slice(pos*3, pos*3+3)
                raise AssertionError(f'{title} at ({pos%320},{pos//320}) '
                                     f'{actual[rgb].hex()} != {expected[rgb].hex()}')
            return True
        ui.wait(title, match)

    with suite['setup']['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = suite['ktcc']['compiler_session'](art, disk)
        for flags in ('/d.c', '-nostdlib /crt.o /d.c -lc'):
            run(f'tcc -Werror -o /d.bin {flags}')
            line('TCC: /d.bin')
            line('[Program exited] Status 0')
            ui.key('esc')
            run('/d.bin')
            surface('Pixels', first)
            ui.key('c')
            surface('d.bin   ', first)
            ui.key('r')
            surface('Restored', first)
            ui.key('b')
            surface('Buttons', second)
            ui.move(255, 164)
            runtime['monitor'](art, 'mouse_button 1')
            try:
                offset = ((134+25)*1024+110+111)*3
                rgb = (0xffffff ^ (0xf804a8-3*0x020003)).to_bytes(3, 'big')
                ui.wait('pressed frame', lambda f: f[offset:offset+3] == rgb)
                ui.move(560, 380)
            finally:
                runtime['monitor'](art, 'mouse_button 0')
            ui.wait('cancelled drag', lambda f: caption(f, 'Buttons') and crop(f) == second)
            ui.click(155, 164)
            ui.wait('first shared ID', lambda f: caption(f, 'First'))
            ui.click(255, 164)
            ui.wait('second shared ID', lambda f: caption(f, 'Second'))
            ui.click(155, 164)
            ui.click(255, 164)
            ui.click(355, 164)
            ui.move(560, 380)
            surface('Done', second)
            ui.key('q')
            ui.wait('closed', lambda f: not caption(f, 'Done'))
            print('PASS', flags, 'KTCC primitives, numbers, bitmaps, window and button pixels/events')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-draw.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
