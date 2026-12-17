#!/usr/bin/env python3
"""Extract the stock Caritas mesh and compile the native software renderer."""
import argparse
from pathlib import Path
import struct
import tempfile
from native_fasm import compile_c, fasm_source

root = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--model', type=Path, default=root.parent/'kolibrios/programs/demos/3dsheart/hrt.3ds')
parser.add_argument('--clang', default='clang')
args = parser.parse_args()
app = root/'user/3dsheart'


def chunk(data, tag):
    i = 0
    while i+6 <= len(data):
        kind, size = struct.unpack_from('<HI', data, i)
        if size < 6 or i+size > len(data):
            raise ValueError('invalid 3DS chunk length')
        if kind == tag:
            return data[i+6:i+size]
        i += size
    raise ValueError(f'missing 3DS chunk {tag:04x}')


def records(data, fmt):
    n, = struct.unpack_from('<H', data)
    size = struct.calcsize(fmt)
    if not n or n*size+2 > len(data):
        raise ValueError('invalid 3DS array')
    return list(struct.iter_unpack(fmt, data[2:2+n*size]))


obj = chunk(chunk(chunk(args.model.read_bytes(), 0x4d4d), 0x3d3d), 0x4000)
mesh = chunk(obj[obj.index(0)+1:], 0x4100)
points = records(chunk(mesh, 0x4110), '<fff')
faces = records(chunk(mesh, 0x4120), '<HHH2x')
if any(max(face) >= len(points) for face in faces):
    raise ValueError('invalid vertex index')
with tempfile.TemporaryDirectory() as tmp:
    source = Path(tmp)/'heart.c'
    source.write_text(f'enum {{ POINTS={len(points)}, FACES={len(faces)} }};\n'+(app/'heart.c').read_text())
    output = fasm_source(compile_c(source, args.clang), 'caritas', 'heart_bss')
    output = output.replace('end virtual\n','assert $ <= 0x1007fc000\nend virtual\n')
    # Keep original single-precision values, ignoring the unused face flags.
    output += 'align 4\nmesh_points:\n'
    for point in points:
        values = struct.unpack('<III', struct.pack('<fff', *point))
        output += '        dd '+','.join(map(str, values))+'\n'
    output += 'mesh_faces:\n'
    for face in faces:
        output += '        dw '+','.join(map(str, face))+'\n'
    (app/'core.inc').write_text(output)
