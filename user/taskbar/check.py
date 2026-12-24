#!/usr/bin/env python3
"""Host checks for the native taskbar status application."""
from pathlib import Path

root = Path(__file__).parent
src = (root / 'taskbar.cmm').read_text()
core = (root / 'core.inc').read_text()

assert 'MAX_ATTACHED=32' in src and 'MAX_ICONS=256' in src
assert 'if (attached_count>=MAX_ATTACHED) return 0;' in src
assert 'if (icon_count>=MAX_ICONS) return 0;' in src
assert 'ini_enum_keys stdcall' in src
assert 'SYSTEM_PROCESSES' in src and 'SYSTEM_WINDOW_CONTROL' in src
assert 'WaitEventTimeout(50)' in src
assert 'BTN_NEXT' in src and 'BTN_PIN' in src
assert 'cmm_entry:' in core
print('PASS: Taskbar native source and generated entry')
