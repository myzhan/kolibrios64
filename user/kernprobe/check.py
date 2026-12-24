#!/usr/bin/env python3
"""Host checks for the native kernel probe."""
from pathlib import Path
root = Path(__file__).parent
src = (root / 'kernprobe.cmm').read_text()
core = (root / 'core.inc').read_text()
asm = (root / 'kernprobe.asm').read_text()
assert 'cmm_call(81,81,0,0,0)' in src
assert 'result == -6 ? 0 : 1' in src
assert 'include \'core.inc\'' in asm and 'cmm_entry:' in core
print('PASS: kernel probe native syscall fallback')
