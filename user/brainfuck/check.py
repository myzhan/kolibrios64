#!/usr/bin/env python3
"""Host checks for the native BrainFuck interpreter."""
from pathlib import Path
root=Path(__file__).parent
src=(root/'brainfuck.cmm').read_text(); core=(root/'core.inc').read_text()
assert '#define memoryBrainfuck 30000' in src
assert 'char buffer[10000];' in src
assert 'dword top=size;' in src
assert "IF (top==size) RETURN \"Unmatched ]\";" in src
assert 'IF (top!=size) RETURN "Unmatched [";' in src
assert "CASE '>':" in src and "CASE '<':" in src
assert 'RETURN "End of tape";' in src and 'RETURN "Start of tape";' in src
assert 'con_kbhit()' in src and 'CON_WINDOW_CLOSED' in src
assert 'cmm_entry:' in core
print('PASS: BrainFuck native source and generated entry')
