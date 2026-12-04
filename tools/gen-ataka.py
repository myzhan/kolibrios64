#!/usr/bin/env python3
"""Pack the stock indexed field, BGR sprites and CP866 labels, then regenerate native code."""
import argparse
import lzma
from pathlib import Path
import re
import shutil
import tempfile

from native_fasm import compile_c, fasm_source

root = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--source', type=Path, default=root.parent / 'kolibrios/programs/games/attack')
parser.add_argument('--english', type=Path, default=root.parent / 'kolibrios/data/common/games/ataka/ataka_en')
parser.add_argument('--clang', default='clang')
args = parser.parse_args()
app = root / 'user/ataka'
src = args.source
palette = (src / 'palette.rgba').read_bytes()
field = (src / 'picture_bg.rgba').read_bytes()
assert len(field) == 300*200 and max(field)*4+4 <= len(palette) <= 1024
art = palette.ljust(1024, b'\0') + field
for name, size in [('shield_'+s, 1200) for s in ('nw','sw','ne','se')] + [('bullet_off',147),('bullet_on',147)]:
    raw = (src / (name+'.rgb')).read_bytes()
    assert len(raw) == size
    art += raw
(app / 'art.bin').write_bytes(art)
labels = re.findall(r"^(msg_\w+)\s+cp866 '([^']+)'", (src / 'attack.asm').read_text(), re.M)
assert len(labels) == 6
# The distribution patches English strings into fixed-width slots, including
# one untranslated Continue label. Only read the localization data.
packed = args.english.read_bytes()
size = int.from_bytes(packed[4:8], 'little')
if packed[:4] != b'KPCK' or not 0 < size <= 128*1024:
    raise ValueError('unexpected ATAKA resource')
decoder = lzma.LZMADecompressor(format=lzma.FORMAT_RAW,
                                filters=[dict(id=lzma.FILTER_LZMA1, dict_size=1<<20)])
program = decoder.decompress(packed[11:12]+packed[12:16][::-1]+packed[16:], max_length=size)
credit = b'(c) 2009 CH@YKIN EVGENY'
offset = program.index(credit) + len(credit)
with (app / 'labels.inc').open('w') as stream:
    for name, value in labels:
        width = len(value.encode('cp866'))
        localized = program[offset:offset+width]
        offset += width
        print(name, 'db', ','.join(map(str,localized.removesuffix(b'x').rstrip() + b'\0')), file=stream)
    assert program[offset-1:offset] == b'x'
with tempfile.TemporaryDirectory() as work:
    source = Path(work) / 'ataka.c'
    shutil.copyfile(app / source.name, source)
    (app / 'core.inc').write_text(fasm_source(compile_c(source,args.clang),'ataka','ataka_bss'))
