#!/usr/bin/env python3
"""Compile upstream Graph with its own ctype definitions, then verify both TCC builds."""
import argparse
from hashlib import sha256
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']
SOURCE = suite['SDK'] + 'GRAPH/'
APP = '/KOLIBRIOS/UTILS/GRAPH'
# KolibriOS 8d5545ae78b17a01ba5580f8ea35e7a8e899e357, programs/other/graph/branches/tcc_current
STOCK = {
    'func.c': 'bb06a512a1261bb270f8f93dc5683106b28bf999662d55b9702b07d218642af4',
    'func.h': '297831c5b06a088b2c28730ce812e7249666d514921cd1ff3cfcc1bd0d22182d',
    'main.c': 'b6c58aa55f804c54c7ab7c964e6e3d23b91cb4702bb004cf94972bf7aaaaec28',
    'parser.c': 'ca6feea42a5ba35b0771860c94790f54b39b60631a74ee76dc5b8a21eb8a11dc',
    'parser.h': 'a13841101e38bb6b63bce88b05900162bab90187e16b433e9185badc38159371',
}
# The unmodified application uses isalpha for whitespace. Exercise a
# deliberately conflicting set of names while libc parses numbers.
PARSE = b'''
#include <stdlib.h>
#include <stdio.h>
int isalpha(int c) { return c == ' '; }
int isdigit(int c) { return c == '@'; }
int isxdigit(int c) { return c == '!'; }
int isspace(int c) { return c == '~'; }
int main(void) {
    char *end = 0;
    int value = 0;
    if (!isalpha(' ') || !isdigit('@') || !isxdigit('!') || !isspace('~')) return 1;
    if (strtol("  0x1f!", &end, 0) != 31 || *end != '!') return 2;
    if (sscanf("  123", "%2d", &value) != 1 || value != 12) return 3;
    puts("private ctype OK");
    return 0;
}
'''


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    src = {}
    for name, expected in STOCK.items():
        original = Path(files[SOURCE+name.upper()])
        assert sha256(original.read_bytes()).hexdigest() == expected, name
        assert original.read_bytes() == (ROOT/'user/graph/tcc_current'/name).read_bytes()
        src[SOURCE+name.upper()] = original
    parser = work/'check.c'
    parser.write_bytes(PARSE)
    src['/CHECK.C'] = parser
    units = [SOURCE+n for n in ('MAIN.C', 'FUNC.C', 'PARSER.C')]
    commands = [' '.join(units)+' -o /g.bin']
    commands += [f'-c {path} -o /{obj}.o' for path, obj in zip(units, 'mfp')]
    commands += ['/m.o /f.o /p.o -o /linked.bin', '/check.c -o /test.bin', '!/test.bin']
    results = suite['run_batch'](work, bin_dir, src, commands)
    assert all(code == 0 for code, _ in results), results
    assert b'private ctype OK' in results[-1][1], results[-1]
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    binary = fs.read('/G.BIN')
    # Object files can add alignment padding between translation units.
    # Check the result of running each executable on identical input.
    linked = fs.read('/LINKED.BIN')
    assert all(image.startswith(b'K64APP01') for image in (binary, linked))
    print('PASS KTCC Graph direct / object links, private ctype and libc parsing', len(binary))
    guest = work/'g.bin'
    guest.write_bytes(binary)
    obj = work/'linked.bin'
    obj.write_bytes(linked)
    data = work/'linear.grf'
    data.write_bytes(b'-2 2 -2 2\r\n=x; =-x;\r\n')
    paths = (APP, '/PROGRAMS/RUN.BIN', '/LIB/BOXLIB.K64', '/LIB/UNICODE.K64', '/FONTS/CJK16.RAW')
    manifest = {k: files[k] for k in paths}
    manifest.update({'/G.BIN': guest, '/L.BIN': obj, '/LINES.GRF': data})
    disk = work/'ui.img'
    disk.write_bytes(suite['builder']['build_image'](manifest=manifest, include_roms=False)[0])

    def diagonals(rgb):
        # Upstream subtracts the window decorations reported by the SDK.
        width, height = (562, 352) if app == APP else (561, 376)
        for col in range(20, 545, 20):
            def red(y):
                offset = ((124+y)*1024+110+col)*3
                return rgb[offset:offset+3] == b'\xff\0\0'
            pos = round(col*height/width)
            if not all(any(red(y+i) for i in (-1,0,1)) for y in (pos, height-pos)):
                return False
        return width, height

    for n, app in enumerate(('/G.BIN', '/L.BIN', APP)):
        art = work/f'vm{n}'
        with suite['setup']['machine'](art, bin_dir, disk, pcie=True):
            ui, run, _, _ = suite['ktcc']['compiler_session'](art, disk)
            run(app.lower()+' /lines.grf')
            print('PASS', app, '54 independent samples', ui.wait('two diagonals', diagonals))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-graph.') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
