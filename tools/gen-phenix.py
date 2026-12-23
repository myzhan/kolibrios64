#!/usr/bin/env python3
"""Regenerate Evgeni Pavlushin's Phoenix from the original game and sprite sheet."""
import argparse
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]


def generate(source):
    lines = []
    for raw in (source/'phenix.asm').read_text('cp866').splitlines():
        line = ' '.join(raw.partition(';')[0].split())
        if line:
            lines.append(line)

    def block(start, stop):
        return lines[lines.index(start):lines.index(stop)]

    out = ['; Generated from programs/games/phenix by tools/gen-phenix.py.']
    out += block('screen_w equ 640', 'START:')
    out += [s for s in lines if s.startswith('max_') or '_size = ' in s]
    sprites = [s.split(':')[0] for s in lines if s.endswith('rb 8+32*32*3')]
    assert len(sprites) == 9
    out += [f'{name} = {i}' for i, name in enumerate(sprites)]
    out += ['virtual at state']
    names = ['level_wave', 'score', 'pause_on', 'next_wave_timer']
    names += [s.split()[0] for s in block('objects_num rd 1','objects_image: rb 8+288*32*3')]
    out += [name+' rd 1' for name in names]
    out += ['keymap rb 128', 'particles rb max_particles*particle_size',
            'objects rb max_objects*object_size','state_end = $','end virtual','levels:']
    waves = block('if debug_scenario = 1', 'ingame_keyboard:')
    for s in waves[waves.index('else')+1:]:
        if s.startswith('objects_wave '):
            parts = s.split(' ',1)[1].split(',')
            out += ['dw '+','.join(parts[:2]), 'db '+','.join(parts[2:])]
    out += block('img_offset:', 'draw_window:')
    code = (block('draw_main_window:', 'set_end_level_window_from_call:') +
            block('draw_end_level_window:', 'set_game_over_window_from_call:') +
            block('draw_game_over_window:', 'set_game_window:') +
            ['jmp set_game_window'] +
            block('draw_game_window:', 'if keyboard_debug = 1') +
            ['ret'] + block('endtest:', 'add ebp,levels') +
            ['lea rax,[levels]', 'add rbp,rax', 'ret'] +
            block('draw_final_screen_window:', 'set_help_window:') +
            block('add_objects:', 'IM_END:'))
    changes = {
        'image_set_size canvas,screen_w,screen_h':'',
        'mov edi,particles+8':'lea rdi,[particles]',
        'mov edi,objects+8':'lea rdi,[objects]',
        'clear_buffer keymap, 128, 0':'call release_keys',
        'mov [temp],edi':'mov r14,rdi', 'mov esi,[temp]':'mov rsi,r14',
        'add [plasma_charge],dword 8':'add [plasma_charge],8',
        'mov eax,[(object_type-4)+ecx*4]':'lea rax,[object_type-4]\nmov eax,[rax+rcx*4]',
        'clear_buffer canvas+8,canvas_end-canvas-8,al':'call clear_field',
        'clear_buffer canvas+8,canvas_end-canvas-8,7':'call clear_field',
        'draw_image 5,24,canvas':'', 'mov al,7':'', 'if light_space = 1':'',
        'mov al,255':'','end if':'', 'push ecx':'push rcx','push ebp':'push rbp',
        'pop ecx':'pop rcx','pop ebp':'pop rbp',
        'game_collision_2d eax,ebx,ecx,edx':'call collide',
        'compmas objects,particles,objects_and_particles_hit_handling':'call collide_all',
    }
    for s in code:
        s = changes.get(s,s)
        if s.startswith('image_draw_acimage'):
            _, sprite, x, y, _ = s.split(',')
            s = f'draw_sprite {sprite},{x},{y}'
        if s.startswith('draw_label '):
            if 'you_won_text' in s:
                continue
            s = 'banner '+s.split(' ',1)[1].replace('+font_size_x8','')+(',8' if 'Phoenix' in s else ',1')
        if s.startswith('draw_button '):
            if 'BACK TO MENU' in s:
                continue
            parts = s.split(',')
            parts.insert(6,str(len(parts[5])-2))
            s = ','.join(parts)
        if s.startswith('array_find '):
            s = 'find_free '+s.split()[1].split(',')[0]
        if s.startswith('draw_image '):
            s = 'icon '+s.split(' ',1)[1]
        s = re.sub(r'\[e(di|si|bp)',r'[r\1',s)
        s = re.sub(r'\],dword ','],',s)
        if s.startswith(('cmp [','inc [','dec [','mov [','neg [','add [','sub [')):
            s = s.replace(' [',' dword [',1)
        if s:
            out += [line if line.endswith(':') else '        '+line for line in s.splitlines()]
    return ('\n'.join(out)+'\n').encode()


def assets(source):
    from PIL import Image
    image = Image.open(source/'objects.gif').convert('RGB')
    assert image.size == (288,32)
    return b''.join(image.crop((x,0,x+32,32)).tobytes('raw','BGRX') for x in range(0,288,32))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source',type=Path,default=ROOT.parent/'kolibrios/programs/games/phenix')
    parser.add_argument('--check',action='store_true')
    args = parser.parse_args()
    for name, generate_file in [('game.inc',generate),('sprites.raw',assets)]:
        path = ROOT/'user/phenix'/name
        data = generate_file(args.source)
        if args.check:
            if data != path.read_bytes():
                raise SystemExit(f'stale file {path}')
        else:
            path.write_bytes(data)
