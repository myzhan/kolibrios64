#!/usr/bin/env python3
"""Translate jj's Arcanoid II physics and original English assets to use64."""
import argparse
from pathlib import Path
import re
from PIL import Image

root = Path(__file__).resolve().parents[1]
app = root/'user/arcanii'
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--source', type=Path, default=root.parent/'kolibrios/programs/games/arcanii')
src = parser.parse_args().source
source = (src/'arcanii.asm').read_text('cp866')


def block(begin, end):
    first = source.index(begin)
    return source[first:source.index(end, first)]


def instructions(code):
    for row in code.splitlines():
        line = ' '.join(row.split(';')[0].split())
        if not line:
            continue
        yield line


# Keep the original integer physics. Widen pointers, not velocities, and
# expand the branch macros in asjc.inc. Its ch_sign restores EDX without
# writing the argument, so the original collision result stands unchanged.
def port(code):
    for op in instructions(code):
        if op.startswith('ch_sign '):
            continue
        cond = re.fullmatch(r'if_(e|ne|a) ([^,]+),([^,]+),(.+)', op)
        if cond:
            kind, left, right, label = cond.groups()
            yield '        cmp '+left.replace('[esi]', '[rsi]')+','+right
            yield '        '+{'e':'jne','ne':'je','a':'jbe'}[kind]+' '+label
            continue
        op = op.replace('mov esi,levels','lea rsi,[levels]').replace('[esi]', '[rsi]')
        op = op.replace('add esi,eax', 'add rsi,rax')
        op = re.sub(r'^(push|pop) e',r'\1 r',op)
        op = op.replace('jmp still','ret').replace('call draw_window','call update_title')
        yield op if op.endswith(':') or ' equ ' in op else '        '+op


out = ['; Generated from Arcanoid II by jj (Jacek Jerzy Malinowski).',
       '; tools/gen-arcanii.py preserves the game tables, physics and artwork.']
out.extend(instructions(block('X_SIZE equ','use32')))
out.extend(port(block('fast_gfx:', 'call grad_fill_screen').replace('fast_gfx:', 'background:')))
out.append('        jmp gradient')
out.append('move_ball:')
out.extend(port(block('cmp dword [mode],1','imgtoimg img_ball')))
out.append('        ret')
out.extend(port(block('MAX_SPEED equ', 'draw_level:')))
labels = block('GAMEOVER db', 'if lang eq') + block('else ; Default to en_US', 'end if')
out.extend(line for line in labels.splitlines() if ' db ' in line)
out.append('seed_data:')
for op in instructions(block(' lives dd', 'levels:')):
    name, decl = op.split(' ', 1)
    out.extend([name+' = state + ($ - seed_data)', '        '+decl])
rows = list(instructions(block('levels:', 'bmp_file:')))[1:]
if len(rows)!=60 or any(not re.fullmatch(r'db [0-4](,[0-4]){9}',r) for r in rows):
    raise ValueError('expected the title and five 10x10 boards')
out.append('levels = state + ($ - seed_data)')
out.extend('        '+r for r in rows)
out.extend(['seed_end:', 'virtual at 0x100600000', 'state rb seed_end-seed_data',
            'title rb 32', 'number rb 3', 'align 16', 'frame rd X_SIZE*Y_SIZE', 'end virtual'])
with Image.open(src/'arcanii.bmp') as img:
    if img.size != (40,90):
        raise ValueError(img.size)
    img=img.convert('RGB')
    raw=img.crop((0,0,10,10)).tobytes('raw','BGRX')+img.crop((0,10,40,90)).tobytes('raw','BGRX')
(app/'sprites.raw').write_bytes(raw)
(app/'game.inc').write_text('\n'.join(out)+'\n')
