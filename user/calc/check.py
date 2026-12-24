#!/usr/bin/env python3
"""Static checks for the native scientific calculator."""
from pathlib import Path
src=(Path(__file__).parent/'calc.asm').read_text()
for token in ('K_ADD = 16','K_DIV = 19','K_SIN = K_INT + 1','ERROR_DIVIDE','ERROR_DOMAIN','ENTRY_MAX = 24','SYS_WAIT_EVENT','SYS_POLL','paint_calculator','math.inc'):
    assert token in src, token
assert src.count('SYS_DRAW_TEXT') >= 2
assert src.count('syscall') >= 6
print('PASS: calculator native assembly invariants')
