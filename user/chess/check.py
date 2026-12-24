#!/usr/bin/env python3
from pathlib import Path
root=Path(__file__).parent
src=(root/'chess.cmm').read_text(); core=(root/'core.inc').read_text()
for token in ('reset_board()', 'board[64]', 'GetKeyScancode', 'held', 'legal_move', 'clear_path'):
    assert token in src
assert 'cmm_entry:' in core and (root/'README.md').exists()
print('PASS: Chess native source, README and generated entry')
