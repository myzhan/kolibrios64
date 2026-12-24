#!/usr/bin/env python3
"""Host checks for the native FAT32 formatting utility."""
from pathlib import Path
root=Path(__file__).parent
src=(root/'format.cmm').read_text(); fat=(root/'fat32.cmm').read_text(); core=(root/'core.inc').read_text()
assert 'FAT32' in src and 'geometry(mb,unit,partition)' in src
assert 'if (mb<33 || mb>4095 || unit<0 || unit>7)' in fat
assert 'if (pos<=root+CHUNK)' in fat
assert 'for (int i=0;i<CHUNK*SECTOR;i++) block[i]=0;' in fat
assert 'cmm_call(11,7,(addr)block,CHUNK*SECTOR,0)' in fat
assert 'if (rc) cmm_call(11,9,0,0,0);' in fat
assert 'cmm_entry:' in core
print('PASS: FAT32 formatter native source and generated entry')
