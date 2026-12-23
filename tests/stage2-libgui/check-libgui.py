#!/usr/bin/env python3
"""Validate the native libGUI image header and exported ABI names."""
from pathlib import Path
import struct, sys
p=Path(sys.argv[1]) if len(sys.argv)>1 else Path('build/user-libgui/libgui.k64')
d=p.read_bytes()
assert d[:8] == b'K64LIB02', d[:8]
size,count,rw_start,rw_bytes,relocs,code = struct.unpack_from('<6I',d,8)
assert size == len(d) and count == 42 and relocs == 0
names=[]
off=32
for _ in range(count):
 entry,name=struct.unpack_from('<II',d,off); off += 8
 assert entry < size
 i=name
 assert i < size
 end=d.index(0,i)
 names.append(d[i:end].decode())
assert names[0] == 'LibGUIversion' and names[-1] == 'FreeFont'
assert len(set(names)) == count
print(f'libGUI: K64LIB02, {count} exports, {size} bytes')
