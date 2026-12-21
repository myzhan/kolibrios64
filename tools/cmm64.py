#!/usr/bin/env python3
"""Compile a source subset of Kolibri C-- to native K64APP01 via Clang and fasm2."""
import argparse
import os
from pathlib import Path
import re
import subprocess
import tempfile

from native_fasm import compile_c, fasm_source

ROOT = Path(__file__).resolve().parents[1]
RUNTIME = ROOT / 'tools/cmm64/runtime.h'
# Shield strings, character literals and comments before translating C-- operators.
LEX = re.compile(r'''//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*' ''', re.S | re.X)
TYPES = ('byte', 'word', 'dword', 'qword', 'int', 'char', 'addr')
KEYWORDS = {k.upper(): k for k in ('if','else','while','return','break','continue','switch','case','for')}


def conditions(src):
    # C-- allows IF (a) && (b) and IF (a) || (b) without outer parentheses.
    edits = []
    for match in re.finditer(r'\b(?:if|while)\s*\(', src):
        first = start = match.end()-1
        while True:
            depth = 1
            end = start+1
            while end<len(src) and depth:
                depth += (src[end]=='(') - (src[end]==')')
                end += 1
            if depth:
                raise ValueError('unclosed condition')
            more = re.match(r'\s*(?:&&|\|\|)\s*\(', src[end:])
            if not more:
                break
            start = end+more.end()-1
        if start!=first:
            edits.append((first,end))
    for start,end in reversed(edits):
        src = src[:start]+'('+src[start:end]+')'+src[end:]
    return src


def translate(source, addresses=(), pointers=()):
    literals = []
    def protect(m):
        if m[0].startswith('/'):
            return ' ' + '\n'*m[0].count('\n')
        literals.append(m[0])
        return f'__CMM_LITERAL_{len(literals)-1}__'

    if '__CMM_LITERAL_' in source:
        raise ValueError('reserved literal placeholder in input')
    src = LEX.sub(protect, source)
    def binding(match):
        header = literals[int(match[1])][1:-1].replace('\\','/')
        if header not in ('../lib/window.h','../lib/timers.h','../lib/fs.h','../lib/gui.h'):
            raise ValueError(f'no native C-- binding for {header}')
        return ''

    src = re.sub(r'(?m)^[ \t]*#include[ \t]+__CMM_LITERAL_(\d+)__[ \t]*$', binding, src)
    bad = re.search(r'(?m)^[ \t]*#\s*(?:include|pragma|error)\b.*$|\$[a-zA-Z]+', src)
    if bad:
        raise ValueError('unsupported C-- directive or assembly: '+bad[0].strip())
    if set(addresses) & set(pointers):
        raise ValueError('an identifier cannot have both --pointer and --address')
    src = re.sub(r'\b([01]+)[bB]\b', r'0b\1', src)
    src = re.sub(r'\b[A-Z]+\b', lambda m: KEYWORDS.get(m[0], m[0]), src)
    src = conditions(src)
    src = re.sub(r'\bloop\s*\(\s*\)', 'for (;;)', src)
    src = re.sub(r'\bTimer\s*\.\s*revise\b', 'cmm_revise', src)
    src = re.sub(r'\b(sc|mouse)\s*\.\s*get(?=\s*\()', r'cmm_\1_get', src)
    src = re.sub(r'\bwindow\s+(\w+)\s*=\s*0\s*;', r'window \1={0};', src)
    src = re.sub(r'\bvoid\s+main\s*\(', 'void cmm_entry(', src)
    src = re.sub(r'\binline\s+', 'static inline ', src)
    src = re.sub(r':dword\s+(\w+)\s*=\s*(__CMM_LITERAL_\d+__)', r'static const char \1[]=\2', src)

    def signature(m):
        # C-- carries the last explicit type through a parameter list.
        params, kind = [], None
        for item in m[2].split(','):
            parts = item.split()
            if len(parts)==2 and parts[0] in TYPES:
                kind, name = parts
            elif len(parts)==1 and kind:
                name = parts[0]
            else:
                return m[0]
            params.append(('addr' if name in addresses else kind)+' '+name)
        return m[1]+', '.join(params)+')'
    src = re.sub(r'(\b(?:void|byte|word|dword|qword|int|char)\s+\w+\s*\()([^()]+)\)(?=\s*\{)', signature, src)
    for name in addresses:
        if not re.fullmatch(r'[A-Za-z_]\w*', name):
            raise ValueError('invalid address identifier: '+name)
        src = re.sub(r'\bdword\s+'+name+r'\b', 'addr '+name, src)
    for name in pointers:
        if not re.fullmatch(r'[A-Za-z_]\w*', name):
            raise ValueError('invalid pointer identifier: '+name)
        src = re.sub(r'\bdword\s+'+name+r'\b', 'char *'+name, src)
    # Use byte addresses throughout, even for #array + offset.
    src = re.sub(r'#(?!define\b|if\b|ifdef\b|ifndef\b|endif\b|else\b)(\w+)', r'((addr)&\1)', src)
    src = re.sub(r'@(\w+)(?=\s*\()', r'\1', src)
    src = re.sub(r'\b(\w+)\s+stdcall\s*\(', r'\1(', src)
    def access(m):
        return '(*('+m[1].lower()+' *)(addr)('+m[2]+'))'
    src = re.sub(r'\bDS(BYTE|WORD|DWORD|QWORD)\[([^\[\]]+)\]', access, src)
    return re.sub(r'__CMM_LITERAL_(\d+)__', lambda m: literals[int(m[1])], src)


def generate(source, addresses, clang, pointers=()):
    body = translate(source, addresses, pointers)
    with tempfile.TemporaryDirectory() as folder:
        path = Path(folder)/'app.c'
        path.write_bytes((RUNTIME.read_text()+'\n'+body).encode('latin1'))
        assembly = compile_c(path, clang, extra_flags=('-mno-sse','-mno-sse2','-Werror',
            '-Werror=pointer-to-int-cast','-Werror=int-to-pointer-cast','-Wshorten-64-to-32'))
    result = fasm_source(assembly, 'cmm', 'CMM_DATA', initialized_data=True)
    if 'cmm_entry:' not in result:
        raise ValueError('missing void main() entry')
    return result.replace('end virtual\n', 'assert $ <= 0x1007ef000\nend virtual\n')


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('source', type=Path)
    ap.add_argument('-o','--output', required=True, type=Path)
    ap.add_argument('--emit', choices=('bin','asm','c'), default='bin')
    ap.add_argument('--address', action='append', default=[], help='dword holding a byte address')
    ap.add_argument('--pointer', action='append', default=[], help='dword used as char *')
    ap.add_argument('--clang', default=os.getenv('CLANG','clang'))
    ap.add_argument('--fasm2', type=Path, default=os.getenv('FASM2_DIR', ROOT.parent/'fasm2'))
    ap.add_argument('--host', type=Path, default=os.getenv('FASMG'))
    args = ap.parse_args()
    try:
        source = args.source.read_text(encoding='latin1')
        if args.emit=='c':
            args.output.write_bytes((RUNTIME.read_text()+'\n'+translate(source,args.address,args.pointer)).encode('latin1'))
            return
        code = generate(source, args.address, args.clang, args.pointer)
        if args.emit=='asm':
            args.output.write_text(code)
            return
        host = args.host or args.fasm2/'build/fasm2-bootstrap/fasmg-macos-x64'
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder)/'program.asm'
            path.write_text("include '"+str(ROOT/'user/common/cmm64.inc')+"'\n"+code)
            subprocess.run([host, "-iInclude 'fasm2.inc'", path, args.output],
                           check=True,env=dict(os.environ,INCLUDE=str(args.fasm2/'include')))
    except (OSError, ValueError, subprocess.CalledProcessError) as exc:
        ap.error(str(exc))


if __name__ == '__main__':
    main()
