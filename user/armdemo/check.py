#!/usr/bin/env python3
"""Host checks for the ARM emulator demo's native safety guards."""
from pathlib import Path
root = Path(__file__).parent
src = (root / 'armdemo.cmm').read_text()
core = (root / 'core.inc').read_text()
asm = (root / 'armdemo.asm').read_text()
assert 'IF (size<width || at>size-width) RETURN 0;' in src
assert 'IF (count>size/4) RETURN 0;' in src
assert 'bits &= 31' in src
assert 'include \'core.inc\'' in asm and 'cmm_entry:' in core
print('PASS: ARM demo instruction and memory bounds')
