#!/usr/bin/env python3
"""Host checks for the native Kol F Edit form designer."""
from pathlib import Path
root=Path(__file__).parent
src=(root/'kol_f_edit.cmm').read_text(); gen=(root/'generator.cmm').read_text(); core=(root/'core.inc').read_text()
assert 'enum { X=128,Y=90,MAX_W=460,MAX_H=340' in src
assert 'if (count==MAX_OBJ)' in src
assert 'if (id<2 || id>65535)' in gen
assert 'if (overflow) { status="Source exceeds 320 KiB";' in gen
assert 'if (len>156) { status="Project path too long";' in gen
assert 'if (n>cols) s+=n-cols;' in gen
assert 'cmm_entry:' in core
print('PASS: Kol F Edit native source and generated entry')
