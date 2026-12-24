"""Extract the Go compiler's freestanding AMD64 functions for fasm2.

Only NOSPLIT code, direct calls and RIP-relative string literals are allowed.
Refuse to emit an image if a runtime dependency or unfamiliar relocation appears.
"""
import ast
import os
from pathlib import Path
import re
import subprocess
import tempfile

here = Path(__file__).resolve().parent
with tempfile.TemporaryDirectory() as tmp:
    result = subprocess.run(
        ['go', 'tool', 'compile', '-S', '-p', 'example', '-o', Path(tmp)/'app.o', 'example.go'],
        cwd=here, env=dict(os.environ, GOOS='linux', GOARCH='amd64', GOAMD64='v1'),
        check=True, text=True, stdout=subprocess.PIPE)
functions = {}
for part in re.split(r'(?m)(?=^\S)', result.stdout):
    header = re.match(r'example\.([\w.]+) STEXT nosplit size=(\d+)', part)
    if header:
        functions[header[1]] = (int(header[2]), part.splitlines())

stubs = {'openWindow', 'rectangle', 'writeText', 'present', 'event', 'debugTime'}
pending = ['Main']
done = set()
strings = {}
output = ['; Generated from example.go. Go AMD64 ABIInternal, no runtime.']


def label(name):
    return 'go_' + name.replace('.', '_')


def emit(data):
    for i in range(0, len(data), 16):
        output.append('        db ' + ','.join(f'0x{v:02x}' for v in data[i:i+16]))


while pending:
    name = pending.pop()
    if name in done:
        continue
    done.add(name)
    size, listing = functions[name]
    output.extend(['align 16', label(name) + ':'])
    data = bytearray()
    relocations = []
    for line in listing:
        raw = re.match(r'^\s+0x([0-9a-f]+) ((?:[0-9a-f]{2} ){1,16})', line)
        if raw:
            if len(data) != int(raw[1], 16):
                raise ValueError(line)
            data.extend(bytes.fromhex(raw[2]))
        if line.lstrip().startswith('rel '):
            rel = re.fullmatch(r'\s+rel (\d+)\+4 t=(R_CALL|R_PCREL) (.+)\+0', line)
            if not rel:
                raise ValueError(line)
            target = rel[3]
            if rel[2]=='R_CALL' and target.startswith('example.'):
                target = target[len('example.'):]
                if target not in stubs:
                    pending.append(target)
                symbol = label(target)
            elif rel[2]=='R_PCREL' and target.startswith('go:string.'):
                value = ast.literal_eval(target[len('go:string.'):]).encode()
                symbol = strings.setdefault(value, 'go_str_' + str(len(strings)))
            else:
                raise ValueError(line)
            relocations.append((int(rel[1]), symbol))
    if len(data) != size:
        raise ValueError(f'{name} has {len(data)} bytes, expected {size}')
    pos = 0
    for offset, symbol in relocations:
        if not pos <= offset <= size-4 or any(data[offset:offset+4]):
            raise ValueError(f'invalid relocation at {name}+{offset}')
        emit(data[pos:offset])
        output.append(f'        dd {symbol} - ($+4)')
        pos = offset+4
    emit(data[pos:])

for data, symbol in strings.items():
    output.append(symbol + ':')
    emit(data + bytes(1))
(here / 'core.inc').write_text('\n'.join(output) + '\n')
