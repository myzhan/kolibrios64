#!/usr/bin/env python3
"""Host checks for the native FAT12 image unpacker."""
from pathlib import Path
root=Path(__file__).parent
src=(root/'unimg.cmm').read_text(); core=(root/'core.inc').read_text()
assert '#define PATH_CAP 4096' in src
assert 'if (p>=#args+PATH_CAP-1) return -1;' in src
assert 'if (n == 3) return -1;' in src
assert 'if (n < 1) || (n > 2) return -1;' in src
assert 'info[0]>64*1024*1024' in src
assert 'seen[4086]' in src and 'seen[c]=1' in src
assert 'cmm_entry:' in core
print('PASS: unimg native source and generated entry')
