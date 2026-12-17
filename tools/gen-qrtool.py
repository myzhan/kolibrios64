#!/usr/bin/env python3
"""Translate QR Tool, its image loader and the original quirc library to x86-64 fasm2."""
import argparse
from pathlib import Path
import re
import tempfile

from native_fasm import compile_c, fasm_source

root = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--source', type=Path, default=root.parent/'kolibrios/programs/media/qr_tool/lib')
parser.add_argument('--clang', default='clang')
args = parser.parse_args()
app = root/'user/qrtool'
lib = args.source.resolve()
sources = [(lib/name).read_text() for name in ('identify.c', 'decode.c', 'version_db.c')]
# The decoder operates directly on caller-owned storage. Keep only count and
# error strings from the library's allocation/lifecycle translation unit.
api = (lib/'quirc.c').read_text()
sources.append(api[api.index('int quirc_count('):])
notice = sources[0].split('*/')[0] + '*/'
with tempfile.TemporaryDirectory() as tmp:
    unit = Path(tmp)/'decode.c'
    unit.write_text((app/'decode.c').read_text())
    (unit.parent/'stock.inc').write_text(re.sub(
        r'^#include <(stdlib|string|math)\.h>$', '', '\n'.join(sources), flags=re.M))
    assembly = compile_c(unit, args.clang, extra_flags=('-I'+str(lib), '-fwrapv'))
    asm = fasm_source(assembly, 'qr', '0', read_only_tables=True)
    asm = asm.removesuffix('virtual at 0\n\nend virtual\n')
    if 'virtual at 0' in asm:
        raise ValueError('unexpected writable global data')
    asm = re.sub(r'\b(memcpy|memset)\b', r'qr_\1', asm)
    (app/'decode.inc').write_text(''.join('; '+line+'\n' for line in notice.splitlines())+
                                  (app/'decode-entry.inc').read_text()+asm)

    unit = Path(tmp)/'ui.c'
    unit.write_bytes((app/'ui.c').read_bytes())
    asm = fasm_source(compile_c(unit,args.clang),'qrui','qr_ui_bss')
    (app/'ui.inc').write_text(asm.replace('end virtual\n','assert $ <= 0x100700000\nend virtual\n'))

    unit = Path(tmp)/'image.c'
    unit.write_bytes((app/'image.c').read_bytes())
    assembly = compile_c(unit,args.clang,extra_flags=('-I'+str(root/'user/common'),))
    (app/'image-core.inc').write_text(fasm_source(assembly,'qrimage','qrimage_bss'))
