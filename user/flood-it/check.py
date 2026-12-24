#!/usr/bin/env python3
"""Host checks for the native x86-64 Flood-it port."""
from pathlib import Path

root = Path(__file__).parent
src = (root / 'flood-it.cmm').read_text()
asm = (root / 'flood-it.asm').read_text()
core = (root / 'core.inc').read_text()

assert 'byte color_matrix[28*28];' in src
assert '#define DEFAULT_BLOCK_COUNT 14' in src
assert '#define DEFAULT_MAX_CLICKS 25' in src
assert 'int count = (s+1)*DEFAULT_BLOCK_COUNT;' in src
assert 'int size = s ? 24 : MAX_BLOCK_SIZE;' in src
assert 'MAX_CLICKS = (s+1)*DEFAULT_MAX_CLICKS;' in src
assert 'random(6)' in src
assert 'FIELD_COLORS[color_id]' in src
assert 'color_matrix[0]=MARKED;' in src
assert 'if (field_is_solid())' in src
assert 'else if (CLICKS>=MAX_CLICKS)' in src
assert 'IF (key==59) id = 3;' in src
assert 'ELSE IF (key==60) id = 2;' in src
assert 'ELSE IF (key>=16) && (key<=18)' in src
assert 'ELSE IF (key>=30) && (key<=32)' in src
assert 'IF (id==4) return;' in src
assert 'IF (id==10) set_board_size(0);' in src
assert 'IF (id==11) set_board_size(1);' in src
assert 'org APP_BASE' in asm and 'use64' in asm
assert 'call    cmm_entry' in asm
assert 'cmm_entry:' in core
print('PASS: Flood-it native source and generated entry')
