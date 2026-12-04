#!/usr/bin/env python3
"""Refresh Dino's native fasm2 include and sprite indices from the KolibriOS C sources."""
import argparse
from pathlib import Path
import re
from native_fasm import compile_c, fasm_source
import tempfile

ROOT = Path(__file__).resolve().parents[1]
MODULES = ('runner', 'trex', 'cloud', 'horizon', 'horizon_line', 'obstacle',
           'game_over_panel', 'distance_meter', 'misc')

# These core modules use no allocator or OS-specific types. The native
# frontend supplies drawing, time and rand(). Coordinates fit a signed int.
PREAMBLE = """
typedef _Bool bool;
#define true 1
#define false 0
#define RAND_MAX 2147483647
extern int rand(void);
static inline double round(double v) { return (int)(v + (v < 0 ? -.5 : .5)); }
static inline double ceil(double v) { int i = (int)v; return i + (v > i); }
"""


def native_assembly(src, tmp, clang):
    for header in src.glob('*.h'):
        if header.name != 'sprites.h':
            lines = header.read_text().splitlines(keepends=True)
            (tmp / header.name).write_text(''.join(l for l in lines if not l.startswith('#include <')))
    parts = [PREAMBLE]
    for module in MODULES:
        body = (src / (module + '.c')).read_text()
        if module == 'misc':
            body = body[:body.index('int getTimeStamp()')]  # 32-bit int 0x40 wrapper
        parts.append(body)
    parts.append('int frameScheduled(void) { return runner.nextUpdateScheduled; }')
    (tmp / 'game.c').write_text('\n'.join(parts))
    return compile_c(tmp / 'game.c', clang)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source', type=Path, default=ROOT.parent / 'kolibrios/programs/games/dino')
    parser.add_argument('--out', type=Path, default=ROOT / 'user/dino')
    parser.add_argument('--clang', default='clang')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        core = fasm_source(native_assembly(args.source, Path(tmp), args.clang), 'dino', 'dino_bss',
                           read_only_tables=True)
    header = (args.source / 'sprites.h').read_text()
    indices = header.split('SPRITE_ATLAS[ATLAS_WIDTH * ATLAS_HEIGHT] = {', 1)[1].split('}', 1)[0]
    atlas = bytes(map(int, re.findall(r'\d+', indices)))
    if len(atlas) != 1233 * 68 or max(atlas) != 4:
        raise ValueError('unexpected atlas size or palette')
    args.out.mkdir(parents=True, exist_ok=True)
    (args.out / 'core.inc').write_text(core)
    (args.out / 'sprites.bin').write_bytes(atlas)


if __name__ == '__main__':
    main()
