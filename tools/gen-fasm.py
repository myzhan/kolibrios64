#!/usr/bin/env python3
"""Adapt the fork's fasmg engine to K64's native address space.

The upstream core deliberately encodes pointers in 32-bit fields. Its x64
host executes long-mode instructions. K64 puts Ring 3 above 4 GiB, so R15
holds the bias of those fields and RBP forms effective host addresses. The
stack and PC-relative references already have their full 64-bit addresses.
"""
import argparse
import os
import tempfile
from pathlib import Path
import re

modules=('malloc','assembler','symbols','expressions','conditions','floats','directives',
         'calm','errors','map','reader','output','console')
reg32=r'\be(?:ax|bx|cx|dx|si|di)\b'
regs={r:'r'+r[1:] for r in ('eax','ebx','ecx','edx','esi','edi')}
quoted=re.compile(r"""'[^']*'|"[^"]*"|;.*$""")
memory=re.compile(r'\[([^\[\]]+)\]')


def lines(source):
    for raw in source.splitlines():
        for found in quoted.finditer(raw):
            if found[0].startswith(';'):
                raw=raw[:found.start()]
                break
        if not raw.strip(): continue
        yield raw


def adapt(source):
    result=[]
    for raw in lines(source):
        line=raw.strip()
        op,_,arg=line.replace('\t',' ').partition(' ')
        op=op.lower(); arg=arg.strip()
        def emit(s): result.append('        '+s)
        if re.search(r'\b[er]bp\b',line): raise ValueError('core now uses reserved RBP: '+line)
        if op in ('loop','loope','loopne','jecxz'):
            trampoline=f'k64_{len(result)}'
            emit(f'{op} {trampoline}_taken')
            emit(f'jmp {trampoline}_skip')
            result.append(trampoline+'_taken:')
            emit('jmp '+arg)
            result.append(trampoline+'_skip:')
            continue
        if op in ('rep','repe','repne') or op in ('movsb','movsw','movsd','lodsb','lodsd','stosb','stosw','stosd','scasb','scasd','cmpsb','cmpsd','xlatb'):
            instr=arg if op.startswith('rep') else op
            used=(['esi'] if instr.startswith(('movs','lods','cmps')) else [])+(
                ['edi'] if instr.startswith(('movs','stos','scas','cmps')) else [])+(['ebx'] if instr=='xlatb' else [])
            for r in used: emit('lea '+regs[r]+',[r15+'+regs[r]+']')
            emit(line)
            for r in used: emit('mov '+r+','+r)
            continue
        if not arg or op=='lea':
            result.append(raw); continue
        arg=arg.replace('[esp]', '[rsp]')
        m=memory.search(arg)
        if m and re.search(reg32,m[1]):
            expr=m[1]
            base=re.search(reg32+r'(?!\s*\*)',expr)
            if base and '(' not in expr[:base.start()].split('+')[-1]:
                emit('lea rbp,[r15+'+regs[base[0]]+']')
                expr=expr[:base.start()]+'rbp'+expr[base.end():]
            else:
                scaled=re.search(reg32+r'\s*\*\s*[1248]',expr)
                if not scaled: raise ValueError(raw)
                emit(f'lea ebp,[{scaled[0]}]')
                emit('lea rbp,[r15+rbp]')
                expr=expr[:scaled.start()]+'rbp'+expr[scaled.end():]
            expr=re.sub(reg32,lambda reg:regs[reg[0]],expr)
            arg=arg[:m.start()]+'['+expr+']'+arg[m.end():]
        if op in ('jmp','call') and (arg in regs or arg.startswith('[')):
            emit('mov r8d,'+(('dword '+arg) if arg.startswith('[') else arg))
            emit('lea r8,[r15+r8]')
            emit(op+' r8')
        elif op in ('push','pop'):
            if all(r in regs for r in arg.split()):
                for r in arg.split(): emit(op+' '+regs[r])
            elif arg.startswith(('dword ','[')) or op=='push':
                if op=='push':
                    emit('mov r8d,'+arg); emit('push r8')
                else:
                    emit('pop r8');emit('mov '+arg+',r8d')
            else: raise ValueError(raw)
        else:
            if op.startswith('j') and arg.startswith('short '): arg=arg[6:]
            if m or op.startswith('j'): emit(op+' '+arg)
            else: result.append(raw)
    return '\n'.join(result)+'\n'


def generate(src,target):
    text=[(src/"version.inc").read_text(),'version_string db "flat assembler  version g.",VERSION,0']
    for name in modules:
        # Scope trampoline names to the source module. The engine uses global
        # procedure labels, so FASM's local '.' labels cannot span the branch.
        body=adapt((src/(name+'.inc')).read_text()).replace('k64_',f'fasmg_{name}_')
        if name == 'directives':
            # Record addresses at definition time. Numeric constants share
            # the same internal type, but never pass these label sites.
            for site in ('assign_shiftable_value:', 'label_at_specified_address:'):
                if body.count(site)!=1:
                    raise ValueError('missing or ambiguous label hook: '+site)
            body=body.replace('assign_shiftable_value:', 'assign_shiftable_value:\n        call collect_label')
            start=body.index('label_at_specified_address:')
            end=body.index('label_at_current_address:',start)
            site=body.index('prepare_label_value',start,end)+len('prepare_label_value')
            body=body[:site]+'\n        call collect_label'+body[site:]
        text+=['; '+name+'.inc',body]
    for name in ('tables','messages'):
        text.append((src/(name+'.inc')).read_text())
    text+=['virtual at engine_data_offset',(src/'variables.inc').read_text(),
           'malloc_freelist dd ?','engine_data_end = $','end virtual']
    target.parent.mkdir(parents=True,exist_ok=True)
    with tempfile.TemporaryDirectory(dir=target.parent) as tmp:
        engine=Path(tmp)/'engine.inc'
        engine.write_text('\n'.join(text)+'\n')
        os.replace(engine,target)
        headers=Path(tmp)/'headers'
        headers.symlink_to((src.parent/'include').resolve(),target_is_directory=True)
        os.replace(headers,target.parent/'headers')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source',type=Path)
    parser.add_argument('output',type=Path)
    parser.add_argument('--refresh-ui',action='store_true')
    parser.add_argument('--clang',default='clang')
    args=parser.parse_args()
    if args.refresh_ui:
        from native_fasm import compile_c, fasm_source
        app=Path(__file__).resolve().parents[1]/'user/fasm'
        with tempfile.TemporaryDirectory() as tmp:
            front=Path(tmp)/'frontend.c'
            front.write_bytes((app/'frontend.c').read_bytes())
            ui=fasm_source(compile_c(front,args.clang),'fasm_ui','ui_bss',read_only_tables=True)
            # The label exporter uses a separate buffer above the UI storage.
            body,marker,tail=ui.rpartition('end virtual')
            if not marker or tail.strip():
                raise ValueError('missing FASM UI storage boundary')
            (app/'ui.inc').write_text(body+'assert $ <= 0x1006B8000\n'+marker+tail)
    generate(args.source/'source',args.output)
