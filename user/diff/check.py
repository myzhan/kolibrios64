#!/usr/bin/env python3
"""Host checks for the native visual diff utility."""
from pathlib import Path
root=Path(__file__).parent
src=(root/'diff.cmm').read_text(); core=(root/'core.inc').read_text()
assert '#define FILE_MAX 131072' in src and '#define LINE_MAX 4096' in src
assert '#define MAX_PATH 4096' in src
assert 'if (f->Count==LINE_MAX) return 0;' in src
assert 'if (size<0 || !getstrings(f,(int)size))' in src
assert 'typed==MAX_PATH-1' in src
assert 'static int diffs[LINE_MAX*2]' in src
assert 'cmm_entry:' in core
print('PASS: Diff native source and generated entry')
