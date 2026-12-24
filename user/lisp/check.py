#!/usr/bin/env python3
"""Host checks for the native Lisp interpreter."""
from pathlib import Path
root=Path(__file__).parent
src=(root/'lisp.cmm').read_text(); core=(root/'core.inc').read_text()
assert 'enum { BlockSize=65536, MaxBlocks=64 };' in src
assert 'IF (blockCount==MaxBlocks)' in src
assert 'IF (c>=' in src and "RETURN c-'0';" in src
assert 'Invalid hex escape' in src
assert 'IF (depth>64)' in src
assert 'SLEEP requires a nonnegative number' in src
assert 'Input too long' in src
assert 'cmm_entry:' in core
print('PASS: Lisp native source and generated entry')
