#!/usr/bin/env python3
from pathlib import Path
root=Path(__file__).parent
src=(root/'allocdemo.cmm').read_text(); core=(root/'core.inc').read_text()
for token in ('stacks[23]','demo_malloc','demo_free','demo_realloc','PROCESS_BLOCK_ALLOC','allocated!=4','runRound()','con_getch2'):
    assert token in src, token
assert 'cmm_entry:' in core
print('PASS: allocation demo native source and generated entry')
