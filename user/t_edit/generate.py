"""Rebuild TextEdit's original data-only syntax tables with fasm2."""
import os
from pathlib import Path
import re
import struct
import shutil
import sys
import subprocess
import tempfile

from PIL import Image

here = Path(__file__).resolve().parent
root = here.parents[2]
original = root / 'kolibrios/programs/other/t_edit'
fasm = Path(os.environ.get('FASM2_DIR', root / 'fasm2')).resolve()
host = os.environ.get('FASMG', fasm / 'build/fasm2-bootstrap/fasmg-macos-x64')


def convert(name, target):
    info = original / 'info'
    source = (info / (name + '_syn.asm')).read_bytes()
    source = source.replace(b"include 'asm.inc'", (info / 'asm.inc').read_bytes())
    # Expand the FASM 1 wo macro without decoding the CP866 payload or
    # changing the relative offsets to the keyword descriptions.
    source = re.sub(rb'macro wo .*?}', b'', source, flags=re.S)
    def record(m):
        text, offset, flags, stop, color = m.groups()
        return (b'@@: db ' + text + b'\nrb @b+40-$\ndd ' + (offset or b'0') +
                b'\ndb ' + flags + b'\ndw ' + (stop or b'0') + b'\ndb ' + color)
    source = re.sub(rb"(?m)^wo<(.+)>,([^,]*),(\d+),([^,]*),(\d+)", record, source)
    with tempfile.TemporaryDirectory() as tmp:
        src = Path(tmp) / 'data.asm'
        out = Path(tmp) / 'data.syn'
        src.write_bytes(source)
        subprocess.run([host, "-iInclude 'fasm2.inc'", src, out], check=True,
                       env=dict(os.environ, INCLUDE=str(fasm / 'include')))
        data = out.read_bytes()
        colors, count = struct.unpack_from('<II', data)
        end = 32 + colors * 4 + count * 48
        assert count and end < len(data) and data[end] == 0
        (here / 'info' / (target + '.syn')).write_bytes(data)


for name in ('asm', 'default', 'cpp_kol_cla', 'cpp_kol_dar', 'cpp_kol_def', 'html', 'ini_files',
             'voc_eng_rus', 'win_const'):
    convert(name, name.replace('_kol', '').replace('_files', ''))
(here / 't_edit.ini').write_bytes((original / 't_edit.ini').read_bytes().replace(b'\r\n', b'\n'))
image = Image.open(original / 'te_icon.png').convert('RGB')
assert image.size == (20, 420)
(here / 'toolbar.bgr').write_bytes(image.tobytes('raw', 'BGR'))

sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

with tempfile.TemporaryDirectory() as tmp:
    source = Path(shutil.copy(here / 'syntax.c', tmp))
    assembly = compile_c(source, os.getenv('CLANG', 'clang'), extra_flags=('-mno-sse', '-mno-sse2'))
    (here / 'syntax.inc').write_text(fasm_source(assembly, 'tesyn', '0'))
