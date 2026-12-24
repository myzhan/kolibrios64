#!/usr/bin/env python3
"""Host checks for Dicty native bounds and generated entry."""
from pathlib import Path
root = Path(__file__).parent
src = (root / 'dicty.cmm').read_text()
core = (root / 'core.inc').read_text()
asm = (root / 'dicty.asm').read_text()
assert 'lines<RESULT-1' in src
assert 'if(n>=RESULT) n=RESULT-1' in src
assert 'n=query_prefix' in src and 'QUERY-length_of(edit_text)+selected' in src
assert 'include \'core.inc\'' in asm and 'cmm_entry:' in core
print('PASS: Dicty row, speech and clipboard bounds')
