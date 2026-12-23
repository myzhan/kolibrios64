#!/usr/bin/env python3
"""Extract the original 0.95 OEM866 lesson and bitmap resources and emit native code."""
from pathlib import Path
import argparse
import re
import tempfile
from native_fasm import compile_c, fasm_source

root = Path(__file__).resolve().parents[1]
app = root/'user/klavisha'
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--source', type=Path, default=root.parent/'kolibrios')
parser.add_argument('--clang', default='clang')
args = parser.parse_args()
src = args.source/'programs/games/klavisha'
data = (src/'data.inc').read_bytes().decode('cp866')


def extract(start, end):
    body = data.split(start,1)[1]
    if end:
        body = body.split(end,1)[0]
    result = bytearray()
    for line in body.splitlines():
        if 'db ' not in line:
            continue
        fields = line.split('db ',1)[1].split(';',1)[0]
        for token in re.findall(r"'[^']*'|[^,\s]+", fields):
            if token.startswith("'"):
                result.extend(token[1:-1].encode('cp866'))
            else:
                result.append(int(token[:-1],2) if token.endswith('b') else int(token,0))
    return result


(app/"title.raw").write_bytes(extract("\ntext ","buttontext db")[:-1].decode("cp866").encode("utf-8"))
for file, start, end, size in [('big.raw','big_font:','black_text:',16384),
                               ('logo.raw','logo:',None,48),
                               ('demo.kla','\nstring ','stringend:',0)]:
    raw = extract(start,end)
    assert (len(raw)==size if size else raw.endswith(bytes([254,255]))), (file,len(raw))
    (app/file).write_bytes(raw)
(app/'basekurs.kla').write_bytes((args.source/'data/ru_RU/games/basekurs.kla').read_bytes())
(app/'sample.kla').write_bytes((src/'courses/SAMPLE.KLA').read_bytes())
with tempfile.TemporaryDirectory() as tmp:
    source = Path(tmp)/'klavisha.c'
    (source.parent/"lesson.h").write_bytes((app/"lesson.h").read_bytes())
    text = (app/source.name).read_text()
    source.write_text(''.join(c if ord(c)<128 else '\\%03o'%c.encode('cp866')[0] for c in text))
    (app/'core.inc').write_text(fasm_source(compile_c(source,args.clang),'kla','kp_decode_end'))
