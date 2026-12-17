#!/usr/bin/env python3
"""Build UnRTF's original C modules as a freestanding native FASM include."""
import argparse
from pathlib import Path
import re
from tempfile import TemporaryDirectory
from native_fasm import compile_c, fasm_source

app = Path(__file__).resolve().parents[1]/'user/unrtf'
modules = 'malloc error hash word parse output attr convert html text vt ps latex wpml util main'.split()
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--clang', default='clang')
args = parser.parse_args()
with TemporaryDirectory() as tmp:
    work = Path(tmp)
    for src in (app/'src').glob('*.[ch]'):
        # Use the app's own freestanding API. Scope the private character
        # tables per output module without renaming struct members.
        data = re.sub(rb'(?m)^#include <[^>]+>', b'', src.read_bytes())
        if src.stem in modules[8:14] and src.suffix == '.c':
            data = re.sub(rb'(?<!->)\b(ascii|mac|ansi|cp437|cp850|ascii_translation_table|upper_translation_table)\b(?=\s*(?:\[|;))',
                          lambda m: src.stem.encode()+b'_'+m[0], data)
        (work/src.name).write_bytes((b"#pragma once\n" if src.suffix == ".h" else b"") + data)
    (work/'document-runtime.h').write_bytes((app.parent/'common/document-runtime.h').read_bytes())
    source = work/'unrtf.c'
    source.write_bytes((app/'runtime.c').read_bytes() + b'\n' +
                       ''.join(f'#include "{m}.c"\n' for m in modules).encode())
    code = compile_c(source, args.clang, extra_flags=('-funsigned-char', '-fwrapv', '-fvisibility=hidden'))
    asm = fasm_source(code, 'rtf', 'rtf_bss', initialized_data=True)
    (app/'core.inc').write_text(asm.replace('end virtual\n', 'assert $ <= 0x1007fc000\nend virtual\n'))
