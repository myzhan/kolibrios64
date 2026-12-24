#!/usr/bin/env python3
"""Static checks for the native Mousepos diagnostic."""
from pathlib import Path
src=(Path(__file__).parent/'mousepos.asm').read_text()
for token in ('SYSTEM_SCREEN_POINTER','SYSTEM_SCREEN_OWNER','SYSTEM_SCREEN_PIXEL','SYS_WAIT_EVENT','SYS_READ_KEY','Screen X:','Window PID:','Space: follow mouse','arrows'):
    assert token in src, token
assert src.count('syscall') >= 8
print('PASS: mousepos native assembly invariants')
