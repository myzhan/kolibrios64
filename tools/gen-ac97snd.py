#!/usr/bin/env python3
"""Regenerate the native AC97snd player and decoder from C."""

import argparse
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    args = parser.parse_args()
    app = Path(__file__).resolve().parents[1] / 'user/ac97snd'
    with tempfile.TemporaryDirectory() as temporary:
        source = Path(shutil.copy(app / 'ac97snd.c', temporary))
        header = (app / 'libxm/xm.h.in').read_text().replace('@XM_SAMPLE_TYPE@', 'int16_t')
        (source.parent / 'xm.h').write_text(header)
        compiled = compile_c(source, args.clang, extra_flags=(
            '-std=c23', '-fno-math-errno', '-I', temporary, '-I', str(app),
            '-I', str(app / 'freestanding'),
        ))
        core = fasm_source(compiled, 'ac97snd', 'ac97snd_bss', read_only_tables=True)
    (app / 'core.inc').write_text(core)


if __name__ == '__main__':
    main()
