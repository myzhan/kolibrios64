#!/usr/bin/env python3
from pathlib import Path
root=Path(__file__).parent
src=(root/'chess.cmm').read_text(); core=(root/'core.inc').read_text()
for token in ('reset_board()', 'board[64]', 'moved[64]', 'GetKeyScancode', 'held', 'legal_move', 'clear_path', 'ep=-1', 'attacked(int sq,int byside)', 'basic_move(int from,int to)'):
    assert token in src
assert 'cmm_entry:' in core and (root/'README.md').exists()
assert 'q==6 || q==12' in src
assert 'attacked(from/8*8+(from%8+to%8)/2,!side)' in src
assert 'moved[rook]' in src and 'board[held/8*8+5]' in src and 'board[fy*8+tx]' in src
assert 'board[held/8*8+5]' in src and 'board[held/8*8+3]' in src
print('PASS: Chess native source, README and generated entry')
