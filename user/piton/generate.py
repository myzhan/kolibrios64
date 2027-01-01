"""Compile the supplied Piton C program with native K64 drawing and input."""
import argparse
from pathlib import Path
import os
import re
import shutil
import subprocess
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source


def original_glyphs(original):
    # Preserve the 14 visible rows per glyph, indexed by CP1251 byte.
    glyphs = bytearray(256 * 14)
    for name, base, width in [('az3.h', 32, 744), ('az4.h', 192, 512)]:
        raw = bytes(int(v, 16) for v in re.findall(r'0x(..)', (original / name).read_text()))
        if len(raw) != width * 15 * 3 or raw[::3] != raw[1::3] or raw[::3] != raw[2::3]:
            raise ValueError(name)
        for y in range(14):
            for x in range(width):
                if raw[((y+1)*width+x)*3]:
                    glyphs[(base+x//8)*14+y] |= 1 << (x % 8)
    rows = ['static const unsigned char glyphs[256][14] = {']
    for pos in range(0, len(glyphs), 14):
        rows.append('    {' + ', '.join(map(str, glyphs[pos:pos+14])) + '},')
    return '\n'.join([*rows, '};', ''])


def generate(work, clang, source):
    original = here / 'upstream/c_code.c'
    glyphs = (here / 'glyphs.h').read_text()
    if source:
        folder = source / 'programs/games/piton'
        if original.read_bytes() != (folder / original.name).read_bytes():
            raise ValueError('Piton c_code.c snapshot differs from the supplied checkout')
        glyphs = original_glyphs(folder)
    # Escape the original CP1251 string bytes without transcoding them.
    text = original.read_text(encoding='latin1')
    text = re.sub(r'[\x80-\xff]', lambda m: '\\%03o' % ord(m[0]), text)
    text = '\n'.join(line.rstrip() for line in text.splitlines()) + '\n'
    game = work / 'game.h'
    game.write_text(text)
    subprocess.run(['patch', '-s', '-f', '-F', '0', 'game.h'], cwd=work,
                   input=(here / 'k64.patch').read_bytes(), check=True)
    (work / 'glyphs.h').write_text(glyphs)
    unit = Path(shutil.copy(here / 'piton.c', work))
    asm = compile_c(unit, clang, extra_flags=('-DPITON_NATIVE', '-Werror'))
    code = fasm_source(asm, 'piton', 'RGB_DATA_END')
    code = code.replace('\nend virtual\n', '\nassert $ <= 0x1007fc000\nend virtual\n')
    return {'game.h': game.read_text(), 'glyphs.h': glyphs, 'core.inc': code}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default=os.getenv('CLANG', 'clang'))
    parser.add_argument('--source', type=Path, help='verify c_code.c and import original AZ3/AZ4 glyphs')
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        results = generate(Path(tmp), args.clang, args.source)
    for name, data in results.items():
        target = here / name
        if args.check:
            if target.read_text() != data:
                raise SystemExit(f'Regenerate {target}')
        else:
            target.write_text(data)


if __name__ == '__main__':
    main()
