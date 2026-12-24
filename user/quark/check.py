#!/usr/bin/env python3
"""Host checks for Quark text viewer input and file limits."""
from pathlib import Path
root = Path(__file__).parent
src = (root / 'quark.c').read_text()
core = (root / 'core.inc').read_text()
asm = (root / 'quark.asm').read_text()
assert '#define FILE_LIMIT 2097152' in src
assert 'info.size>FILE_LIMIT' in src and 'io.read_path(name,FILE_LIMIT)' in src
assert 'strlen(name)>=sizeof(path)' in src
assert 'dword n=strlen(query)' in src and 'i+n<=textbuf.len' in src
assert 'include \'core.inc\'' in asm and 'cmm_entry:' in core
print('PASS: Quark file, query and native entry checks')
