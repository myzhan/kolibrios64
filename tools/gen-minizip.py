#!/usr/bin/env python3
"""Regenerate native MiniZip and MiniUnz C frontends for fasm2."""
import argparse
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    user = Path(__file__).resolve().parents[1] / 'user'
    with tempfile.TemporaryDirectory() as temp:
        for dep in ('zip-cli.h', 'deflate.c'):
            shutil.copy(user/'minizip'/dep, temp)
        for name, base in (('minizip', 'ZIP_BSS'), ('miniunz', 'ZIP_CLI_BSS')):
            app = user / name
            source = Path(shutil.copy(app / (name + '.c'), temp))
            code = fasm_source(compile_c(source, args.clang), name, base)
            code = code.replace('end virtual\n', 'assert $ <= 0x1007ef000\nend virtual\n')
            target = app / 'core.inc'
            if args.check:
                if target.read_text() != code:
                    raise SystemExit(f'Stale {target}')
            else:
                target.write_text(code)
