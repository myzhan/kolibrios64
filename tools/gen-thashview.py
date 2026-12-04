#!/usr/bin/env python3
"""Build TinyHashView with the three libcryptal implementations used by KolibriOS."""
import argparse
from pathlib import Path
import re
import tempfile

from native_fasm import compile_c, fasm_source

root = Path(__file__).resolve().parents[1]
app = root / 'user/thashview'
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--source',type=Path,default=root.parent/'kolibrios/programs/develop/ktcc')
parser.add_argument('--clang',default='clang')
args = parser.parse_args()
def without_includes(path):
    return re.sub(r'^#include[^\n]*', '', path.read_text(), flags=re.M)

with tempfile.TemporaryDirectory() as tmp:
    unit=['typedef __SIZE_TYPE__ size_t;', 'extern void *memset(void *,int,size_t);']
    for alg in ('md5','sha1','sha256'):
        unit.append(without_includes(args.source/'libc.obj/include/cryptal'/(alg+'.h')))
        unit.append(without_includes(args.source/'lib/libcryptal'/(alg+'.c')))
        unit.append('#undef ROTLEFT\n#undef H')
    unit.append((app/'thashview.c').read_text())
    src=Path(tmp)/'thashview.c'
    src.write_text('\n'.join(unit))
    (app/'core.inc').write_text(fasm_source(compile_c(src,args.clang),'thash','thash_bss',read_only_tables=True))
