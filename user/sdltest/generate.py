"""Compile both upstream SDL demos with the freestanding K64 video backend."""
import argparse
import os
from pathlib import Path
import sys
import tempfile

HERE = Path(__file__).resolve().parent
LIB = HERE.parent/'lib/sdl'
sys.path.insert(0, str(HERE.parents[1]/'tools'))
from native_fasm import compile_c, fasm_source


def generate():
    with tempfile.TemporaryDirectory() as tmp:
        source = Path(tmp)/'native.c'
        source.write_text('#include "SDL.c"\n#include "demo.c"\n')
        assembly = compile_c(source, os.environ.get('CLANG', 'clang'),
                             extra_flags=('-DK64_SDL_AUDIO', '-I', str(HERE), '-I', str(LIB)))
        native = fasm_source(assembly, 'sdl', '0x100600000')
        return native.replace('end virtual', 'assert $ <= 0x1007ef000\nend virtual')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    code = generate()
    target = HERE/'core.inc'
    if args.check:
        if target.read_text() != code:
            raise SystemExit('Regenerate user/sdltest/core.inc')
    else:
        target.write_text(code)
