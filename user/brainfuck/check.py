#!/usr/bin/env python3
"""Host checks for the BrainFuck interpreter limits and tape guards."""
from pathlib import Path
root = Path(__file__).parent
src = (root / 'brainfuck.cmm').read_text()
core = (root / 'core.inc').read_text()
asm = (root / 'brainfuck.asm').read_text()
assert '#define memoryBrainfuck 30000' in src
assert 'IF (pos==memoryBrainfuck-1) RETURN "End of tape";' in src
assert 'IF (!pos) RETURN "Start of tape";' in src
assert 'cmm_try_allocate((qword)size*sizeof(dword))' in src
assert 'include \'core.inc\'' in asm and 'cmm_entry:' in core
print('PASS: BrainFuck tape, jump table and native entry checks')
