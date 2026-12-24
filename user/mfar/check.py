#!/usr/bin/env python3
"""Host checks for the native MFAR file manager."""
from pathlib import Path
root=Path(__file__).parent
src=(root/'mfar.cmm').read_text(); core=(root/'core.inc').read_text()
assert 'enum { ROWS=18, VISIBLE=ROWS*3, LIMIT=8192, PATH_LEN=4096 }' in src
assert 'if (p->capacity==LIMIT) return false;' in src
assert 'if (*dir!=\'/\' || cmm_length(dir)>=PATH_LEN) return false;' in src
assert 'if (n<0 || n>(long)sizeof(records) || n%sizeof(Entry))' in src
assert 'CmmIO::valid_leaf' in src
assert 'if (n+(n>1)+cmm_length(leaf)>=PATH_LEN) return false;' in src
assert 'cmm_entry:' in core
print('PASS: MFAR native source and generated entry')
