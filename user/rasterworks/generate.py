"""Compile the RasterWorks library and the original KTCC clayer example."""
import argparse
import os
from pathlib import Path
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

original = Path('programs/develop/ktcc/libc.obj/samples/clayer/rasterworks.c')


def generate(name, clang):
    demo = name == 'rasterworks'
    with tempfile.TemporaryDirectory() as tmp:
        source = Path(shutil.copy(here / (name + '.c'), tmp))
        # The sample's global "string" conflicts with the fasm2 operator.
        flags = (('-I', str(here / 'k64'), '-Dmain=demo_main', '-Dstring=rw_sample_text')
                 if demo else ('-I', str(here)))
        assembly = compile_c(source, clang, extra_flags=(*flags, '-Werror'))
    if not demo and '.quad' in assembly:
        raise ValueError('RASTERWORKS must remain position independent')
    base = 'demo_bss' if demo else 'image_end'
    code = fasm_source(assembly, 'rw', base, initialized_data=demo)
    limit = 65536 if demo else 0
    return code.replace('end virtual', f'assert $ - {base} <= {limit}\nend virtual')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source', type=Path, help='also compare to the original KolibriOS checkout')
    parser.add_argument('--clang', default=os.getenv('CLANG', 'clang'))
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    if args.source and (args.source / original).read_bytes() != (here / original.name).read_bytes():
        raise SystemExit(f'Source differs from {original}')
    for name in ('library', 'rasterworks'):
        target = here / (name + '.inc')
        code = generate(name, args.clang)
        if args.check:
            if code != target.read_text():
                raise SystemExit(f'Regenerate {target}')
        else:
            target.write_text(code)


if __name__ == '__main__':
    main()
