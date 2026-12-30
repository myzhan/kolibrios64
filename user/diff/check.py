#!/usr/bin/env python3
"""Host checks for the native visual diff utility."""
from pathlib import Path
root=Path(__file__).parent
src=(root/'diff.cmm').read_text(); core=(root/'core.inc').read_text()
assert 'PROCESS_BLOCK_ALLOC' in src and 'PROCESS_BLOCK_FREE' in src
assert '#define MAX_PATH 4096' in src
assert 'if (++count>LINE_MAX) return 0;' in src
assert 'size!=(long)stat[0] || !getstrings(f,(int)size)' in src
assert 'typed==MAX_PATH-1' in src
assert 'diffs=dstfilenums+count;' in src
assert 'cmm_entry:' in core
print('PASS: Diff native source and generated entry')
