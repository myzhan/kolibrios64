#!/usr/bin/env python3
"""Static checks for the native Checkers port."""
from pathlib import Path
root=Path(__file__).parent
asm=(root/'checkers.asm').read_text(); core=(root/'core.inc').read_text()
for token in ('PROCESS_IMAGE_LONG_ARGUMENTS','SYS_POLL','SYS_EXIT','checkers_main','search_stack','include \'core.inc\''):
    assert token in asm, token
assert len(core)>10000
assert core.count('call') >= 40
assert 'font file' in asm
print('PASS: checkers native assembly invariants')
