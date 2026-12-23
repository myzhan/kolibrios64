#!/usr/bin/env python3
"""Port Soft landing from the original assembly, bitmaps and PCM tracks."""
import argparse
from pathlib import Path
import re
import tempfile
import wave
from native_fasm import compile_c, fasm_source

ROOT = Path(__file__).resolve().parents[1]
APP = ROOT/'user/bomber'


def generate(src, clang):
    lines = [re.sub(r'\s+', ' ', line.partition(';')[0].strip())
             for line in (src/'bomber.asm').read_text('cp866').splitlines()]

    def part(start, end):
        first = next(i for i,s in enumerate(lines) if s.startswith(start))
        last = next(i for i,s in enumerate(lines) if i>first and s.startswith(end))
        return [s for s in lines[first:last] if s]

    # State and sprite references are offsets within a single writable
    # arena. R15 holds its 64-bit address throughout the game.
    data = part('_game_state dd', '_s_current_dir rb')
    data += [s.partition(';')[0].rstrip() for s in (src/'lang-en_US.inc').read_text().splitlines() if s]
    data += ['bmp_'+name+" file '"+name+".bmp':54" for name in ('plane','bomb','tile','ackack')]
    for name in ('plane','bomb','tile','ackack'):
        (APP/(name+'.bmp')).write_bytes((src/(name+'.bmp')).read_bytes())
    out = ['; Generated from programs/games/bomber/bomber.asm by tools/gen-bomber.py.']
    out += part('SK_SPACE equ', 'use32')
    out += ['state_initial:']
    for entry in data:
        if entry.endswith(':'):
            out.append(entry[:-1]+' = $ - state_initial')
        else:
            label, decl = entry.split(' ',1)
            out.extend([label+' = $ - state_initial', '        '+decl])
    out += ['        db 0','state_end:']
    code = part('key_SPACE:', 'close_button:') + part('init_game_state:', 'draw_window:') + part('draw_intro:', '_game_state dd')
    # The game saves its input word on the stack across the SPACE handler.
    out += ['handle_key:', '        push rax']
    for line in code:
        if line.endswith(':'):
            out.append(line.replace(' :', ':'))
            continue
        if line.startswith(('push ', 'pop ')):
            op, *regs = line.split()
            out.extend('        '+op+' r'+r[1:] for r in regs)
            continue
        if line.startswith('stdcall ssmix_playtrack'):
            track = re.search(r'\(\(\( (\d) ',line)[1]
            gain = line.split(',')[3].strip()
            line = f'play {track}, {gain}'
        elif line.startswith('stdcall ssmix_stoptrack'):
            line = 'stop '+line.split(', ')[1]
        elif line.startswith('stdcall ssmix_setvolume'):
            continue  # The mixer takes _set_volume when a track starts.
        elif line=='call ssmix_stopalltracks':
            line = 'call stop_all'
        elif line=='jmp still':
            line = 'ret'
        elif line=='int 0x40':
            line = 'call paint'
        # The only named memory operands in game code are scalar dwords.
        line = re.sub(r'\[(_\w+)\]', r'dword [r15+\1]', line)
        line = re.sub(r'\[e(\w{2})(-4)?\]', r'[r15+r\1\2]', line)
        out.append('        '+line)
    body = '\n'.join(out)+'\n'
    # Clamp both ends of the original approximate divide-by-20. The first
    # column can otherwise underflow into the animation table.
    body = body.replace('        dec eax\n        mov esi, eax\n        shl esi, 1',
                        '        dec eax\n        call clamp_column\n        mov esi, eax\n        shl esi, 1')
    body = body.replace('        add esi, 4\n        xor ecx, ecx',
                        '        lea esi, [rax*2+_city]\n        xor ecx, ecx')
    (APP/'game.inc').write_text(body)

    packed = bytearray()
    sizes = []
    for name in re.findall(r"file '([^']+.wav)'", (src/'sounds/bomberdata.asm').read_text()):
        with wave.open(str(src/'sounds'/name)) as f:
            assert (f.getframerate(),f.getnchannels(),f.getsampwidth())==(11025,2,2)
            sizes.append(f.getnframes())
            packed.extend(f.readframes(f.getnframes()))
    assert len(sizes)==5
    (APP/'sounds.pcm').write_bytes(packed)
    with tempfile.TemporaryDirectory() as tmp:
        source = Path(tmp)/'bomber.c'
        source.write_text('static const int lengths[]={'+','.join(map(str,sizes))+'};\n'+
                          (APP/'platform.c').read_text())
        assembly = compile_c(source, clang, extra_flags=('-O2','-fno-vectorize','-fno-slp-vectorize'))
        (APP/'platform.inc').write_text(fasm_source(assembly,'bomber','0x100600000'))


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source',type=Path,default=ROOT.parent/'kolibrios/programs/games/bomber')
    parser.add_argument('--clang',default='clang')
    args=parser.parse_args()
    generate(args.source,args.clang)
