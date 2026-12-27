#!/usr/bin/env python3
"""Generate the freestanding K64 ar implementation for fasm2."""
import argparse
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    app = Path(__file__).resolve().parents[1] / 'user/ar'
    with tempfile.TemporaryDirectory() as tmp:
        source = Path(shutil.copyfile(app / 'ar.c', Path(tmp) / 'ar.c'))
        assembly = compile_c(source, args.clang, extra_flags=('-I' + str(app.parent / 'common'),))
    text = fasm_source(assembly, 'ar', 'tool_bss', read_only_tables=True)
    target = app / 'core.inc'
    if args.check:
        if target.read_text() != text:
            raise SystemExit('stale generated ar source')
    else:
        target.write_text(text)


if __name__ == '__main__':
    main()
