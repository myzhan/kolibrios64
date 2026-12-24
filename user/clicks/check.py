#!/usr/bin/env python3
"""Host checks for the native Just Clicks game."""
from pathlib import Path
root=Path(__file__).parent
src=(root/'clicks.cmm').read_text(); core=(root/'core.inc').read_text()
assert 'int blocks_matrix[16*16];' in src
assert 'int DIFFICULTY_LEV_PARAMS[]={9,12,16};' in src
assert 'if (old_marker==DELETED_BLOCK) return;' in src
assert 'if (marked_num==1)' in src
assert 'blocks_matrix[i]=DELETED_BLOCK;' in src
assert 'if (!BLOCKS_LEFT) return 1;' in src
assert 'if (key==60)' in src
assert 'cmm_entry:' in core
print('PASS: Just Clicks native source and generated entry')
