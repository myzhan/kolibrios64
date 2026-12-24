#!/usr/bin/env python3
from pathlib import Path
root=Path(__file__).parent
src=(root/'marblematch3.cmm').read_text(); core=(root/'core.inc').read_text()
for token in ('clear_matches()', 'swap_sel', 'seed_board', 'GetKeyScancode'):
    assert token in src
assert 'cmm_entry:' in core
assert 'byte board[N*N], matched[N*N];' in src
assert 'matched[y*N+x+i]=1' in src
assert 'if (matched[i]) { board[i]=0; n++; }' in src
print('PASS: Marble Match 3 native source and generated entry')
