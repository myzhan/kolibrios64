#!/usr/bin/env python3
"""Rebuild the stock Floppy Bird C unit and run the exact installed binary."""
import argparse
from hashlib import sha256
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
game = runpy.run_path(str(HERE/'check-flpybird.py'))
ROOT = suite['ROOT']
APP = '/SYS/GAMES/FLPYBIRD'
SDK = suite['SDK']+'FLPYBIRD/'
# programs/games/flpybird at 8d5545ae78b17a01ba5580f8ea35e7a8e899e357
STOCK = {
    'flpybird.c': '368a7058ebe1febdcfa86c26af4112de8e95a8219c98019da3584f29123abaa8',
    'images.h': '04e1ac2d7c1df0f0cc9c31847ae6cf11007043a8d148cab52cca10805d199235',
}


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {}
    for name, digest in STOCK.items():
        path = SDK+name.upper()
        source = Path(files[path])
        assert sha256(source.read_bytes()).hexdigest() == digest, name
        extra[path] = source
    invalid = work/'invalid.c'
    invalid.write_text('#include <sys/ksys.h>\nvoid f(void){asm_inline("int $0x40"::"a"(4),"b"(0));}\n')
    extra['/INVALID.C'] = invalid
    extra['/DRAW.C'] = HERE/'ktcc-draw40.c'
    commands = [SDK+'FLPYBIRD.C -o /bird.bin', '/draw.c -o /draw.bin', '-c /invalid.c -o /bad.o']
    ok, draw, bad = suite['run_batch'](work, bin_dir, extra, commands)
    assert ok[0] == 0, ok
    assert draw[0] == 0, draw
    assert bad[0] != 0 and b'unsupported int 0x40' in bad[1], bad
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    binary = fs.read('/BIRD.BIN')
    assert binary.startswith(b'K64APP01') and binary == Path(files[APP]).read_bytes()
    print('PASS KTCC direct build matches the fasm2 package', len(binary))
    entries = {key: files[key] for key in (APP, '/PROGRAMS/RUN.BIN')}
    probe = work/'draw.bin'
    probe.write_bytes(fs.read('/DRAW.BIN'))
    entries['/DRAW.BIN'] = probe
    font = (ROOT/'kernel/desktop/assets/classic-font.raw').read_bytes()[65*9:66*9]

    def drawn(frame):
        def rgb(x, y):
            i = 3*((124+y)*1024 + 100+x)
            return int.from_bytes(frame[i:i+3], 'big')
        if rgb(1, 2) != 0xabcdef or rgb(0, 2) != 0x223344:
            return False
        if not all(rgb(x, y) == (0x77aabb if 10 <= x < 15 and 20 <= y < 23 else 0x223344)
                   for x in range(9, 16) for y in range(19, 24)):
            return False
        if not all(rgb(i, i) == 0x112233 for i in range(30, 41)):
            return False
        return all(rgb(50+x, 50+y) == (0xffffff if row & (1 << x) else 0x223344)
                   for y, row in enumerate(font) for x in range(6))

    disk = work/'game.img'
    disk.write_bytes(suite['builder']['build_image'](manifest=entries, include_roms=False)[0])
    art = work/'game'
    with suite['setup']['machine'](art, bin_dir, disk, pcie=True):
        ui, run, _, _ = suite['ktcc']['compiler_session'](art, disk)
        run('/draw.bin')
        ui.wait('40h pixel, rectangle, inclusive line and text', drawn)
        ui.key('esc')
        ui.wait('40h probe closed', lambda f: not drawn(f))
        print('PASS KTCC 40h draw calls and invalid input diagnostics')
        run(APP.lower())
        game['play'](art, ui)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-flpybird.') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
