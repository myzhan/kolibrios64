#!/usr/bin/env python3
"""Port Mega Maze's original 13 puzzle engines and artwork to native AMD64."""
import argparse
import ast
from pathlib import Path
import re

from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT/'user/megamaze'


def lines(text):
    # Parse continuations before converting data or instruction operands.
    text = re.sub(r';[^\n]*', '', text)
    return [s.strip() for s in text.replace('\\\n', '').splitlines() if s.strip()]


def translate(line):
    """Store compact game offsets in the original tables, using r15 as their base."""
    line = ' '.join(line.split())
    if line.startswith('mcall'):
        args = re.sub(r'<([^,]+),([^>]+)>', r'(\1) shl 16+\2', line[5:].strip()).split(',')
        if args[0] == '40':  # Native event selection is handled by the front end.
            return
        for dest, value in zip(('eax','ebx','ecx','edx','esi'), args):
            if value:
                yield from translate('mov '+dest+','+value)
        yield 'call primitive'
        return
    if line in ('mov eax,OR_strip','call need_image'):
        return  # The GIF strip is already decoded.
    if line.startswith(('push ', 'pop ')):
        op, *args = line.split()
        for arg in args:
            if arg.startswith('['):
                if op == 'push':
                    yield 'mov r10d,[r15+'+arg[1:]
                    yield 'push r10'
                else:
                    yield 'pop r10'
                    yield 'mov [r15+'+arg[1:]+',r10d'
            elif arg.startswith('word'):
                yield op+' '+arg.replace('[',' [r15+')
            else:
                yield op+' r'+arg[1:]
        return
    if re.search(r'\b(lods|stos|movs|scas)[bwd]$',line):
        regs = ['rsi'] if 'lods' in line else ['rdi']
        if 'movs' in line:
            regs.append('rsi')
        for reg in regs:
            yield f'lea {reg},[r15+{reg}]'
        yield line
        for reg in regs:  # Preserve the flags from repne scasb.
            yield f'lea {reg},[r14+{reg}]'
        return
    if line.startswith('loop '):
        yield 'long_loop '+line[5:]
        return
    if line.startswith('jecxz '):
        yield 'zero_count '+line[6:]
        return
    if line.startswith('mov [jump],'):
        yield 'mov dword [r15+jump],'+{'drw':'1','still':'0','run.game':'2'}[line.split(',')[1]]
        return
    # Preserve the 32-bit stack slots addressed by the two original routines.
    line = line.replace('[esp+28]', '[rsp+48]').replace('[esp+4]', '[rsp+8]').replace('[esp]', '[rsp]')
    if line == 'cmp byte[field+esi],0':
        # Full House can step one cell above the top edge before checking direction.
        yield 'cmp esi,[r15+cell_count]'
        yield 'jae .exlp'
    if '[' in line and '[rsp' not in line and not line.startswith('lea '):
        addr = re.search(r'\[(.*?)\]',line)[1]
        expr = re.sub(r'\be([abcd]x|[sd]i|bp)\b',r'r\1',addr)
        if expr == "rsi+rcx":
            yield "lea r10,[rsi+rcx]"
            expr = "r10"
        if re.search(r'\b[abcd]h\b',line):
            yield 'push rdi'
            yield 'lea rdi,[r15+'+expr+']'
            yield line.replace('['+addr+']','[rdi]')
            yield 'pop rdi'
            return
        size = ''
        if re.match(r'\w+ \[',line) and not re.search(r'\],\s*([abcd]l|[abcd]x|e\w+)$',line):
            size = 'byte ' if addr in ('win_flag','drag_flag') else 'dword '
        line = line.replace('['+addr+']',size+'[r15+'+expr+']')
    yield line


def generate(source):
    asm = (source/'megamaze.asm').read_text('cp866')
    data = ['initial:']
    code = []

    def add(name, value):
        data.append(name+' = $ - initial')
        if value:
            data.append('        '+value)

    def strings(line):
        name, values = line.split(' mstr',1)
        add(name.strip(),'')
        for item in ast.literal_eval('['+values+']'):
            data.append('        dd '+str(len(item)))
            if item:
                data.append('        db "'+item+'"')
        data.append('        dd -1')

    for path in re.findall(r"include '(\w+\.inc)'",asm):
        if path == 'gif_lite.inc':
            continue
        src = (source/path).read_text('cp866')
        rules, help_text = src.split('if lang',1)
        for line in lines(rules):
            item = re.match(r'(\w+)\s+(db .*)',line)
            if item:
                add(*item.groups())
            elif line.endswith(('_level:', 'OR_maze:')):
                add(line[:-1],'')
            elif line.startswith('file '):
                buf = (source/line.split("'")[1]).read_bytes()
                for i in range(0,len(buf),24):
                    data.append('        db '+','.join(map(str,buf[i:i+24])))
            elif line == 'db 0':
                data.append('        db 0')
            else:
                code.append(line)
        strings(lines(help_text.split('else',1)[1])[0])

    for line in lines(asm[asm.index('dirs dd'):asm.index('I_END:')]):
        if ' mstr' in line:
            strings(line)
        else:
            name, value = line.split(None,1)
            if name in ('prepare_level','draw_field','draw_more','key_handler'):
                code.append(name+':')
                code.append('jmp qword [dispatch+'+name+'_index+rbp*8]')
                code.append(name+'_index = $ - dispatch')
                code.append('dq '+value[3:])
            else:
                add(name,' '.join(value.split()) if name != 'header' else value)
    data.extend(['initial_end:', 'assert initial_end-initial < 32768'])
    for begin, end in [('unpack_level:', 'delay:'), ('get_mstr:', 'show_help:'),
                       ('getline:', 'drwfld:'), ('resize:', 'need_image:')]:
        code.extend(lines(asm[asm.index(begin):asm.index(end)]))
    out = ['; Generated from KolibriOS programs/games/megamaze by tools/gen-megamaze.py.',
           *data, 'dispatch:']
    for line in code:
        if line.startswith('jmp qword [dispatch+'):
            out.extend(['        lea r10,[dispatch]', '        '+line.replace('[dispatch+','[r10+')])
        elif line.endswith(':') or ' equ ' in line or ' = ' in line:
            out.append(line)
        else:
            out.extend('        '+ins for ins in translate(line))
    img = Image.open(source/'orientg2.gif').convert('RGB')
    assert img.size == (38,456)
    return {'game.inc': ('\n'.join(out)+'\n').encode(), 'orient.raw': img.tobytes('raw','BGRX')}


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source',type=Path,default=ROOT.parent/'kolibrios/programs/games/megamaze')
    parser.add_argument('--check',action='store_true')
    args = parser.parse_args()
    for name, payload in generate(args.source).items():
        path = OUT/name
        if args.check:
            if path.read_bytes() != payload:
                raise SystemExit(f'{name} differs from the source')
        else:
            path.write_bytes(payload)
