#!/usr/bin/env python3
"""Regenerate the native editor without requiring the original tree."""
import argparse
import sys
import tempfile
from pathlib import Path

APP = Path(__file__).resolve().parent
sys.path.insert(0, str(APP.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source


def generate(clang):
    # Reuse KPack's two branch filters, header decoding and staged writes.
    kpack = (APP.parent/'kpack/kpack.c').read_text()
    helpers = kpack[:kpack.index('static unsigned filter(')]
    helpers += kpack[kpack.index('static int restore('):kpack.index('static const char *unpack_file(')]
    with tempfile.TemporaryDirectory() as tmp:
        source = Path(tmp)/'app.c'
        source.write_text(helpers+'\n#include "editor.c"\n')
        native = compile_c(source, clang, extra_flags=('-I'+str(APP),))
        asm = fasm_source(native, 'tese', 'syn_bss', read_only_tables=True)
        return asm.replace('end virtual\n', 'kp_decode_bss = $\nend virtual\n')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    (APP/'core.inc').write_text(generate(parser.parse_args().clang))
