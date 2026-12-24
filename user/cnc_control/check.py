"""Build CNC Control using the repository's fasm2 checkout or CI wrapper."""
import os
from pathlib import Path
import struct
import subprocess
import tempfile

here = Path(__file__).resolve().parent
root = here.parents[1]
fork = Path(os.getenv('FASM2_DIR', root.parent/'fasm2')).resolve()
assembler = os.getenv('FASMG')
command = [assembler, "-iInclude 'fasm2.inc'"] if assembler else [fork/'fasm2']
with tempfile.TemporaryDirectory() as tmp:
    out = Path(tmp)/'cnc_control.bin'
    subprocess.run([*command, here/'cnc_control.asm', out], cwd=root, check=True,
                   env=dict(os.environ, INCLUDE=str(fork/'include')))
    data = out.read_bytes()
    magic, header, entry, flags = struct.unpack_from('<8sIIQ', data)
    assert magic == b'K64APP01' and header == 24 and flags == 1
    assert header <= entry < len(data)
    icons = (here/'toolbar.raw').read_bytes()
    assert len(icons) == 5*16*16*4 and icons in data
    source = (root/'user/cnc_editor/kolibri.NC').read_bytes()
    assert b'G1' in source and b'X' in source and b'Y' in source
print('PASS CNC Control native header, original toolbar, preview source and assembly')
