#!/usr/bin/env python3
"""Host checks for the native System Panel catalog."""
from pathlib import Path
root=Path(__file__).parent
src=(root/'syspanel.cmm').read_text(); core=(root/'core.inc').read_text()
assert '#define MAX_ITEMS 96' in src and '#define MAX_GROUPS 16' in src
assert 'if (n > (high-digit)/10) return fallback;' in src
assert 'if (group_count == MAX_GROUPS) return 0;' in src
assert 'if (count == MAX_ITEMS) return 0;' in src
assert 'load_bounded(path, game_ini' in src
assert 'resolve_target' in src and 'K64APP01' in src
assert 'cmm_entry:' in core
print('PASS: System Panel native source and generated entry')
