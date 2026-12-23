"""Import the original ELIZA rules and compile the native conversation loop."""
import json
import re
import sys
import tempfile
from pathlib import Path

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1]/'tools'))
from native_fasm import compile_c, fasm_source

source = (here.parents[2]/'kolibrios/programs/games/eliza/eliza.asm').read_text(encoding='latin1')
rules = source.split('keywords:')[1].split('keyword2:')[0]
keys = re.findall(r'db\s+"(.*?)",(\d+)\s+dd\s+(\w+)', rules)
table = ['static const struct { char key[16]; int group; } rules[] = {']
for prefix, tail, group in keys:
    key = prefix+chr(int(tail)-128)
    table.append('    {'+json.dumps(key)+', '+('0' if group=='progmend' else group[3:])+'},')
table.append('};')
texts = dict(re.findall(r'^(rep\d+[a-z]):\s*db\s+"(.*)",0', source, re.M))
table.append('static const char replies[]['+str(max(map(len,texts.values()))+1)+'] = {')
table.extend('    '+json.dumps(s)+',' for s in texts.values())
table.append('};')
table.append('static const short pages[29][10] = {')
for group in range(1,30):
    block = source.split(f'rep{group}:')[1].split(f'rep{group+1}:')[0]
    row = []
    for line in block.splitlines():
        tokens = line.split(';')[0].split()
        if not tokens:
            continue
        if tokens[0]=='mov':
            index = list(texts).index(tokens[1].split(',')[1])+1
        if tokens[0]=='cmp':
            end = int(tokens[1].split(',')[1])
        if tokens[0] in ('jmp','jna'):
            if tokens[0]=='jmp':
                end = 10
            row.extend([index if tokens[1]=='printmore' else -index]*(end-len(row)))
    assert len(row)==10, group
    table.append('    {'+', '.join(map(str,row))+'},')
table.append('};')
(here/'rules.h').write_text('\n'.join(table)+'\n')
with tempfile.TemporaryDirectory() as tmp:
    src = Path(tmp)/'eliza.c'
    src.write_bytes((here/'eliza.c').read_bytes())
    asm = compile_c(src, 'clang', extra_flags=('-I', str(here)))
    (here/'core.inc').write_text(fasm_source(asm, 'eliza', 'tool_bss'))
