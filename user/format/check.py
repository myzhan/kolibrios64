#!/usr/bin/env python3
"""Host checks for the native FAT32 formatter UI."""
from pathlib import Path
root = Path(__file__).parent
src = (root / 'format.cmm').read_text()
core = (root / 'core.inc').read_text()
asm = (root / 'format.asm').read_text()
fat = (root / 'fat32.cmm').read_text()
assert 'FAT32' in src and 'temporary=true' in src
assert 'mb<33 || mb>1024' in src
assert 'geometry(mb,unit,partition)' in src
assert 'create_image(image,volume)' in src
assert 'memset' in fat or 'zero' in fat.lower()
assert 'include \'core.inc\'' in asm and 'cmm_entry:' in core
print('PASS: formatter FAT32 size, geometry and native entry checks')
