"""Regenerate MOS3DE assets and x86-64 code from the sibling KolibriOS checkout."""
from pathlib import Path
import os
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

source = here.parents[2] / 'kolibrios/programs/demos/mos3de'


def values(text, count):
    data = [int(token, 0) for line in text.splitlines() if line.startswith('dd ')
            for token in line[3:].partition(';')[0].split(',') if token.strip()]
    if len(data) != count:
        raise ValueError(f'Expected {count} entries, found {len(data)}')
    return data


def assets():
    cube = (source / 'cube.inc').read_text().split('eo_mesh:')[0]
    asm = (source / 'mos3de.asm').read_text(encoding='latin1')
    sine = asm.split('\nsinus:\n')[1].split('eosinus:')[0]
    return (values(cube, 73)[1:], values(sine, 3600),
            values((source / 'wall3.inc').read_text(), 4096))


if __name__ == '__main__':
    with tempfile.TemporaryDirectory() as tmp:
        c = Path(shutil.copy(here / 'render.c', tmp))
        assembly = compile_c(c, os.getenv('CLANG', 'clang'))
    code = fasm_source(assembly, 'mos', 'RGB_DATA_END')
    out = ['; Regenerate using user/mos3de/generate.py', code, 'align 4']
    for label, data in zip(('mesh', 'sinus', 'texture'), assets()):
        out.append(label + ':')
        for i in range(0, len(data), 12):
            out.append('dd ' + ','.join(map(str, data[i:i+12])))
    (here / 'native.inc').write_text('\n'.join(out) + '\n')
