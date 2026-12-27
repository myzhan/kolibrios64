#!/usr/bin/env python3
"""Build the clayer BoxLib example in the guest and drive its four controls."""
import argparse
from pathlib import Path
import runpy
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
runtime = setup['RUNTIME']
LEFT, TOP = 215, 100 + 24
WHITE, BLACK, PAPER = bytes.fromhex('ffffff'), bytes(3), bytes.fromhex('858585')


def pixel(frame, x, y):
    start = 3 * (1024 * (TOP + y) + LEFT + x)
    return frame[start:start + 3]


def text(frame, value, hidden=False):
    # The caret overlaps the last column of the last character while focused.
    # Compare the complete duplicate separately from the first 7 glyph columns.
    expected = runtime['glyph_line'](value, BLACK, WHITE)
    for y in range(16):
        for x in range(len(value) * 8 - 1):
            i = 3 * (y * len(value) * 8 + x)
            if pixel(frame, x + 12, y + 62) != expected[i:i + 3]:
                return False
    return setup['MATCH'](frame, LEFT + 10, TOP + 90, ' ' * len(value) if hidden else value,
                          BLACK, PAPER)


def progress(frame, position):
    # Compare the entire fill row against the same logical 0..200 range
    # used to place the 37-pixel thumb in the 534-pixel track.
    width = position * 268 // 200
    start = 3 * (1024 * (TOP + 15) + LEFT + 11)
    fill = bytes.fromhex('2728ff') * width + bytes.fromhex('b4b4b4') * (268 - width)
    thumb = (position * 497 + 100) // 200
    return (frame[start:start + len(fill)] == fill and
            pixel(frame, 620, thumb) == bytes.fromhex('555555') and
            pixel(frame, 620, thumb + 1) == bytes.fromhex('d2ced0') and
            pixel(frame, 620, thumb + 36) == bytes.fromhex('555555'))


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN', '/LIB/BOXLIB.K64')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or p in paths}
    manifest['/B.C'] = files['/KOLIBRIOS/DEVELOP/TCC/SAMPLES/CLAYER/BOXLIB.C']
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)
        run('tcc -Werror -o /b.bin /b.c')
        line('TCC: /b.bin')
        line('[Program exited] Status 0')
        ui.key('esc')
        run('/b.bin')

        def visible(f):
            return runtime['caption_at'](f, 'Boxlib example', LEFT + 8, TOP - 20)

        ui.wait('BoxLib controls', lambda f: visible(f) and progress(f, 0)
                and pixel(f, 17, 127) == WHITE)
        for key in ('a', 'b', 'c', 'left', 'backspace', 'x', 'end'):
            ui.key(key)
        ui.wait('edit and duplicate', lambda f: text(f, 'axc'))
        # Keep Ctrl down through the key event until the editor samples
        # the original 66.3 mask. Replacement confirms the selection.
        runtime['monitor'](art, 'sendkey ctrl-a 350')
        ui.wait('Ctrl+A selects the edit field',
                lambda f: pixel(f, 12, 62) == bytes.fromhex('6a9480'))
        time.sleep(.4)
        for key in ('a', 'x', 'c'):
            ui.key(key)
        ui.wait('selection replaced', lambda f: text(f, 'axc'))
        ui.click(LEFT + 56, TOP + 125)
        ui.move(LEFT + 300, TOP + 250)
        ui.wait('click label hides duplicate', lambda f: text(f, 'axc', True)
                and pixel(f, 17, 127) == bytes.fromhex('0000ff'))
        ui.click(LEFT + 17, TOP + 127)
        ui.move(LEFT + 300, TOP + 250)
        ui.wait('click checkbox restores duplicate', lambda f: text(f, 'axc')
                and pixel(f, 17, 127) == WHITE)
        print('PASS KTCC BoxLib keyboard editing, checkbox label, hide and restore')

        for delta, value in ((-1, 10), (1, 0)):
            runtime['monitor'](art, f'mouse_move 0 0 {delta}')
            ui.wait(f'wheel position {value}', lambda f: progress(f, value))
        ui.click(LEFT + 621, TOP + 266)
        ui.move(LEFT + 300, TOP + 250)
        ui.wait('half progress', lambda f: progress(f, 100))
        ui.drag((LEFT + 621, TOP + 267), (LEFT + 621, TOP + 532))
        ui.move(LEFT + 300, TOP + 250)
        ui.wait('maximum progress', lambda f: progress(f, 200))
        ui.click(LEFT + 628, TOP - 12)
        ui.wait('BoxLib closed', lambda f: not visible(f))
        print('PASS KTCC BoxLib wheel, track click and thumb drag update progress immediately')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktbox.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
