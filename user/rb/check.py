#!/usr/bin/env python3
"""Host checks for the native RB popup menu."""
from pathlib import Path
root = Path(__file__).parent
src = (root / 'rb.cmm').read_text()
core = (root / 'core.inc').read_text()
asm = (root / 'rb.asm').read_text()
assert 'enum { ROWS=6' in src
assert 'if (index>=0 && index<ROWS' in src
assert 'key_scancode==72' in src and 'key_scancode==80' in src
assert 'if (sw<client || bottom-top<HEIGHT' in src
assert src.count('cmm_workarea()') == 1
assert 'include \'core.inc\'' in asm and 'cmm_entry:' in core
print('PASS: RB menu bounds, navigation and native entry')
