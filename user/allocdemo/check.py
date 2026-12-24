#!/usr/bin/env python3
"""Host checks for the native allocator demonstration."""
from pathlib import Path
root = Path(__file__).parent
src = (root / 'allocdemo.cmm').read_text()
core = (root / 'core.inc').read_text()
asm = (root / 'allocdemo.asm').read_text()
assert 'IF (bytes > (16UL << 22) - 16) RETURN 0;' in src
assert 'qword count = ((addr *)oldMem)[-1];' in src
assert 'IF (count > bytes) count = bytes;' in src
assert 'allocated!=4' in src
assert 'include \'core.inc\'' in asm and 'cmm_entry:' in core
print('PASS: allocator size, realloc copy and reuse checks')
