#!/usr/bin/env python3
"""Build unedited PasswordGen in KTCC, then drive both that build and the installed original path."""
import argparse
from hashlib import sha256
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
pw = runpy.run_path(str(HERE/'check-passwordgen.py'))
ROOT = suite['ROOT']
SOURCE = suite['SDK'] + 'PASSWORDGEN.C'
APP = '/KOLIBRIOS/UTILS/PASSWORDGEN'
# KolibriOS 8d5545ae78b17a01ba5580f8ea35e7a8e899e357, programs/other/PasswordGen
STOCK = 'a771a946e95177aaabee4056850054cdc21e219ae96e9c7d5ba26510d8f97846'


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    src = Path(files[SOURCE])
    assert sha256(src.read_bytes()).hexdigest() == STOCK
    assert src.read_bytes() == (ROOT/'user/passwordgen/passwordgen.c').read_bytes()
    commands = [SOURCE+' -o /pw.bin', '-c '+SOURCE+' -o /pw.o', '/pw.o -o /linked.bin']
    results = suite['run_batch'](work, bin_dir, {SOURCE: src}, commands)
    assert all(code == 0 for code, _ in results), results
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    binary = fs.read('/PW.BIN')
    assert binary.startswith(b'K64APP01') and binary == fs.read('/LINKED.BIN')
    guest = work/'guest.bin'
    guest.write_bytes(binary)
    print('PASS unmodified PasswordGen C, direct and object builds identical', len(binary))
    paths = (APP, '/PROGRAMS/RUN.BIN', '/LIB/BOXLIB.K64', '/SYS/DEVELOP/CLIPVIEW',
             '/LIB/UNICODE.K64', '/FONTS/CJK16.RAW')
    manifest = {k: files[k] for k in paths}
    manifest['/PW.BIN'] = guest
    disk = work/'ui.img'
    disk.write_bytes(suite['builder']['build_image'](manifest=manifest, include_roms=False)[0])
    for stock in (True, False):
        art = work/('stock' if stock else 'installed')
        with suite['setup']['machine'](art, bin_dir, disk, pcie=True, cpu='max'):
            ui, run, _, _ = suite['ktcc']['compiler_session'](art, disk)
            run('/pw.bin' if stock else APP.lower())
            ink, paper, field = ((bytes(3), bytes.fromhex('ddd7cf'), bytes.fromhex('ffffff'))
                                 if stock else (pw['INK'], pw['PAPER'], pw['CONTROL']))
            x, y = ui.wait('PasswordGen label', lambda f: pw['find'](f, 'Password length:', ink, paper))
            x -= 15
            y -= 39
            for dx, dy in ((115, 75), (175, 75), (195, 147)):
                ui.click(x+dx, y+dy)
            ui.move(40, 125)
            left, top = (172, 104) if stock else (174, 107)
            digits = {pw['glyph_line'](d, ink, field) for d in '0123456789'}
            ui.wait('ten decimal characters', lambda f:
                    all(pw['region'](f, x+left+i*8, y+top, 8) in digits for i in range(10))
                    and pw['region'](f, x+left+80, y+top, 8) == field*128)
            if not stock:
                ui.key('tab')
                ui.key('ctrl-a')
                for k in ('a', 'b', 'c', 'left', 'backspace', 'x', 'ctrl-c'):
                    ui.key(k)
                ui.wait('edited result copied', lambda f:
                        pw['region'](f, x+left, y+top, 24) == pw['glyph_line']('axc', ink, field)
                        and pw['find'](f, 'Copied to clipboard.', ink, paper))
                ui.key('esc')
                run('/sys/develop/clipview')
                ui.wait('ClipView exact text', lambda f: pw['find'](
                    f, 'axc', bytes.fromhex('e9edf2'), bytes.fromhex('182532')))
            print('PASS', '/PW.BIN' if stock else APP, 'controls and generation')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-passwordgen.') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
