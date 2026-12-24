#!/usr/bin/env python3
"""Host checks for the native Memory Blocks game."""
from pathlib import Path

root = Path(__file__).parent
src = (root / 'mblocks.cmm').read_text()
asm = (root / 'mblocks.asm').read_text()
core = (root / 'core.inc').read_text()
raw_i = root / 'mblocksi.raw'
raw_p = root / 'mblocksp.raw'

assert '#define ROWS 6' in src and '#define COLS 10' in src
assert '#define COUNT (ROWS*COLS)' in src
assert 'byte bitstat[COUNT], bitpict[COUNT]' in core or 'bitstat' in asm
assert 'FOR (int i=0; i<COUNT; i++)' in src
assert 'bitpict[off]=(byte)(i/2+1);' in src
assert 'if (bitstat[id]!=BTN_CLOSED) return;' in src
assert 'if (secondbit>=0)' in src
assert 'bitstat[firstbit]=bitstat[secondbit]=state;' in src
assert 'if (xy==-1) return;' in src
assert 'xy==-2' in src and 'y>=260 && y<282' in src
assert 'x/CELL*ROWS+y/CELL' in src
assert 'SYS_WAIT_EVENT' in asm and "include 'core.inc'" in asm
assert raw_i.exists() and raw_p.exists()
assert raw_i.stat().st_size > 0 and raw_p.stat().st_size > 0
assert 'cmm_entry:' in core
print('PASS: Memory Blocks native source and generated entry')
