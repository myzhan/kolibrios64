#!/usr/bin/env python3
"""Build the original KolibriOS udcli and udis86 as one native C unit."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source


def stage_sources(root, source=None):
    upstream = HERE / 'upstream'
    if source:
        origin = source / 'contrib/other/udcli'
        for file in upstream.rglob('*'):
            if file.is_file() and file.read_bytes() != (origin / file.relative_to(upstream)).read_bytes():
                raise ValueError(f'Original source mismatch: {file}')
    shutil.copytree(upstream, root / 'upstream')
    for header in ('stdio', 'string', 'stdlib', 'assert', 'inttypes', 'ctype', 'conio'):
        (root / (header+'.h')).touch()
    # Bound formatter output and size hexadecimal strings for inp_sess.
    for name, old, new in (
        ('syn.h', 'vsprintf(', 'render(sizeof u->insn_buffer - u->insn_fill, '),
        ('types.h', 'insn_hexcode[32]', 'insn_hexcode[129]'),
        ('types.h', 'insn_buffer[64]', 'insn_buffer[192]'),
        ('decode.c', 'sprintf( src_hex, "%02x", *src_ptr & 0xFF );',
         'hex_byte(src_hex, *src_ptr);'),
    ):
        file = root / 'upstream/libudis86' / name
        text = file.read_text()
        if text.count(old) != 1:
            raise ValueError(old)
        file.write_text(text.replace(old, new))
    # The 32-bit builds printed udword and ptr.off using unsigned long.
    # Both are uint32_t on K64. Leave the separate FMT64 formats intact.
    for name in ('syn-intel.c', 'syn-att.c'):
        file = root / 'upstream/libudis86' / name
        text = file.read_text()
        if text.count('%lx') != 3:
            raise ValueError(name)
        file.write_text(text.replace('%lx', '%x'))
    cli = root / 'upstream/udcli.c'
    cli.write_text(cli.read_text())
    subprocess.run(['patch', '-s', '-f', '-F', '0', 'udcli.c'], cwd=cli.parent,
                   input=(HERE / 'k64/udcli.patch').read_bytes(), check=True)
    return Path(shutil.copy(HERE / 'k64/app.c', root))


def generate(clang, source):
    with tempfile.TemporaryDirectory() as tmp:
        unit = stage_sources(Path(tmp), source)
        asm = compile_c(unit, clang, extra_flags=(
            '-I.', '-Iupstream/libudis86', '-fno-strict-aliasing', '-Wno-unused-value', '-Werror'))
    code = fasm_source(asm, 'udis', '0x100600000', read_only_tables=True)
    return ('; Generated from KolibriOS udcli and libudis86, Copyright (c) 2002-2007 Vivek Mohan.\n'
            + code.replace('\nend virtual\n', '\nassert $ <= 0x1007fc000\nend virtual\n'))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source', type=Path, help='also verify snapshots against this KolibriOS tree')
    parser.add_argument('--clang', default=os.environ.get('CLANG', 'clang'))
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    result = generate(args.clang, args.source)
    target = HERE / 'udcli.inc'
    if args.check:
        if target.read_text() != result:
            raise SystemExit('Regenerate user/udcli/udcli.inc')
    else:
        target.write_text(result)


if __name__ == '__main__':
    main()
