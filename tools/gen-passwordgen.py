#!/usr/bin/env python3
"""Build PasswordGen from its original C source and native bindings."""
import argparse
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    parser.add_argument('--upstream', type=Path, help='compare with a KolibriOS source tree')
    parser.add_argument('--check', action='store_true', help='reject a stale include without overwriting it')
    args = parser.parse_args()
    user = Path(__file__).resolve().parents[1] / 'user'
    app = user / 'passwordgen'
    if args.upstream:
        original = args.upstream/'programs/other/PasswordGen/passwordgen.c'
        if original.read_bytes() != (app/'passwordgen.c').read_bytes():
            raise SystemExit('PasswordGen source mismatch')
    with tempfile.TemporaryDirectory() as tmp:
        src = Path(shutil.copy(app/'native.c', tmp))
        asm = compile_c(src, args.clang, extra_flags=(
            '-I', str(app), '-I', str(user/'boxlib'), '-I', str(user/'ktcc/include')))
        core = fasm_source(asm, 'passwordgen', 'passwordgen_bss')
    target = app/'core.inc'
    if args.check:
        if target.read_text() != core:
            raise SystemExit('PasswordGen include needs regeneration')
    else:
        target.write_text(core)


if __name__ == '__main__':
    main()
