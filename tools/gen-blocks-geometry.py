#!/usr/bin/env python3
"""Extract the data-only Blocks FASM mesh tables for the native K64 viewer."""
import argparse
from pathlib import Path
import re
import struct

root = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--source',type=Path,default=root.parent/'kolibrios/programs/bcc32/games/blocks/block.asm')
parser.add_argument('--out',type=Path,default=root/'user/blocks/geometry.raw')
args = parser.parse_args()

# The original is a flat sequence of names, aligned vertex counts and
# float triples. Decode the decimal literals without assembling 4 MiB of text.
text = args.source.read_text().replace('\\\n','')
out = bytearray()
for record in text.split('@@:')[:-1]:
    name = re.search(r"^db '([^']+)',0", record, re.M)[1]
    vertices,normals = [list(map(float,line[3:].split(','))) for line in record.splitlines()
                        if line.startswith('dd ') and not line.startswith('dd (@f')]
    if len(vertices)!=len(normals) or len(vertices)%9 or not vertices:
        raise ValueError(f'invalid triangle data for {name}')
    out.extend(name.encode('ascii')+b'\0')
    out.extend(bytes(-len(out)%4))
    out.extend(struct.pack('<I',len(vertices)//3))
    for values in (vertices,normals):
        out.extend(struct.pack(f'<{len(values)}f',*values))
if not out or not text.rstrip().endswith('dd 0 ;end block data'):
    raise ValueError('incomplete Blocks geometry')
args.out.write_bytes(out+bytes(4))
