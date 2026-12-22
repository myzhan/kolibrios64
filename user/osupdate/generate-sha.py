"""Build the same KolibriOS libcryptal SHA-256 as tools/gen-thashview.py."""
import os
from pathlib import Path
import re
import sys
import tempfile

APP = Path(__file__).resolve().parent
sys.path.insert(0, str(APP.parents[1]/'tools'))
from native_fasm import compile_c, fasm_source

ktcc = APP.parents[2]/'kolibrios/programs/develop/ktcc'
unit = ['typedef __SIZE_TYPE__ size_t;', 'extern void *memset(void *,int,size_t);']
for name in ('libc.obj/include/cryptal/sha256.h','lib/libcryptal/sha256.c'):
    unit.append(re.sub(r'^#include[^\n]*', '', (ktcc/name).read_text(), flags=re.M))
unit.append('_Static_assert(sizeof(SHA256_CTX)<=128, "context storage");')
with tempfile.TemporaryDirectory() as folder:
    path = Path(folder)/'sha.c'
    path.write_text('\n'.join(unit))
    asm = fasm_source(compile_c(path,os.getenv('CLANG','clang')),'digest','CMM_DATA',read_only_tables=True)
    (APP/'sha.inc').write_text(asm.replace('end virtual','assert $ = CMM_DATA\nend virtual'))
