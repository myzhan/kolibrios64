#!/usr/bin/env python3
"""Generate the native man2html parser and runtime for fasm2."""
import argparse
from pathlib import Path
from shutil import copy
from tempfile import TemporaryDirectory
from native_fasm import compile_c, fasm_source

app = Path(__file__).resolve().parents[1]/'user/man2html'
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--clang', default='clang')
args = parser.parse_args()
with TemporaryDirectory() as tmp:
    work = Path(tmp)
    for src in (app/'src').glob('*.[ch]'):
        copy(src, work)
    copy(app.parent/'common/document-runtime.h', work)
    source = work/'manual.c'
    copy(app/'runtime.c', source)
    code = compile_c(source, args.clang, extra_flags=('-fwrapv', '-fvisibility=hidden', '-fwritable-strings'))
    asm = fasm_source(code, 'manual', 'manual_bss', initialized_data=True)
    (app/'core.inc').write_text(asm.replace('end virtual\n', 'assert $ <= 0x1007fc000\nend virtual\n'))
