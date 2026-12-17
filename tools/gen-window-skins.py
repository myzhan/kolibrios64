#!/usr/bin/env python3
"""Pack the classic desktop and SkinSel sources as uncompressed skin.inc v1."""
from pathlib import Path
import re
import struct

ROOT = Path(__file__).resolve().parents[1]


def bitmap(path):
    data = path.read_bytes()
    offset, = struct.unpack_from('<I', data, 10)
    width, height, planes, bits, compression = struct.unpack_from('<iiHHI', data, 18)
    assert (planes, bits, compression) == (1, 24, 0)
    stride = (width * 3 + 3) & ~3
    return struct.pack('<II', width, height) + b''.join(
        data[i:i+width*3] for i in range(offset+(height-1)*stride, offset-1, -stride))


def encode(source):
    folder = source.parent
    src = re.sub(r';[^\n]*', '', source.read_text())
    palette = folder / re.search(r"dtp\s*=\s*'([^']+)'", src)[1]
    definition = palette.with_suffix('.dtp.asm')
    if definition.is_file():
        colors = [int(v, 16) for v in re.findall(r'dd\s+(0x[\da-f]+)', definition.read_text(), re.I)]
    else:
        colors = struct.unpack('<10I', palette.read_bytes())
    assert len(colors) == 10
    images = {key: bitmap(folder / path) for key, path in
              re.findall(r"BITMAP\s+(\w+)\s*,\s*'([^']+)'", src)}
    # Older themes may reuse active bitmaps for inactive windows.
    maps = {(part, state): images[key] for part, state, key in
            re.findall(r"(left|oper|base)\s+(active|inactive)\s*=\s*(\w+)", src)}
    height, = struct.unpack_from('<I', maps['base', 'active'], 4)
    l, t, r, b = map(int, re.search(r'margins\s*=\s*\[([\d:]+)', src)[1].split(':'))
    border = [int(v, 16) for v in re.findall(r'b(?:inner|outer|frame)=(0x[\da-f]+)', src, re.I)]
    params = struct.pack('<I4H6II10I', height, r, l, b, t, *border, 40, *colors)
    buttons = bytearray()
    for i, button in enumerate(('close','minimize'), 1):
        spec = re.search(button+r'\s*=\s*\[(-?\d+):(\d+)\]\[(\d+):(\d+)\]', src)
        buttons.extend(struct.pack('<IhhHH', i, *map(int,spec.groups())))
    buttons.extend(bytes(4))
    table = 20 + len(params) + len(buttons)
    data = bytearray(struct.pack('<4sIIII', b'SKIN',1,20,20+len(params),table) + params + buttons + bytes(52))
    for kind, part in enumerate(('left','oper','base'),1):
        for active in (1,0):
            data.extend(bytes(-len(data) % 4))
            struct.pack_into('<HHI', data, table, kind, active, len(data))
            table += 8
            data.extend(maps[part, 'active' if active else 'inactive'])
    return data


if __name__ == '__main__':
    skins = ROOT.parent / 'kolibrios/skins'
    for name, output in [('Shkvorka', 'default'), ('AreaSq', 'areasq')]:
        image = encode(skins / 'Leency' / name / 'default.asm')
        (ROOT / 'kernel/desktop/assets' / (output + '.skn')).write_bytes(image)
    for path, output in [('Grey/default.asm', 'grey'), ('OpusOs_Blue/OpusOs_Blue.asm', 'opus_b'),
                         ('OpusOs_D/Opus_D.asm', 'opus_d')]:
        image = encode(skins / '_old' / path)
        (ROOT / 'user/skinsel' / (output + '.skn')).write_bytes(image)
