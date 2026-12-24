"""Check native assembly and exercise a complete game on a host console."""
import argparse
import os
from pathlib import Path
import subprocess
import tempfile

here = Path(__file__).resolve().parent
root = here.parents[1]
fork = Path(os.environ.get('FASM2_DIR', root.parent / 'fasm2')).resolve()
parser = argparse.ArgumentParser()
parser.add_argument('--assemble', action='store_true')
parser.add_argument('--binary', type=Path, default=root / 'build/user-sstartrek/sstartrek.bin')
args = parser.parse_args()
with tempfile.TemporaryDirectory() as tmp:
    work = Path(tmp)
    binary = args.binary
    if args.assemble or not binary.exists():
        binary = work / 'sst.bin'
        subprocess.run([fork / 'fasm2', here / 'sstartrek.asm', binary], cwd=root, check=True)
    data = binary.read_bytes()
    doc = (here / 'game/sst.doc').read_bytes()
    assert data.startswith(b'K64APP01') and data.endswith(doc)
    (work / 'manual.inc').write_text(','.join(str(b) for b in doc) + ',0')
    subprocess.run([os.environ.get('CC', 'cc'), '-std=c11', '-O2', '-fwrapv',
                    '-ffreestanding', '-I', work, here / 'check.c', '-o', work / 'test', '-lm'],
                   check=True)
    subprocess.run([work / 'test'], timeout=10, check=True)
print('PASS Super Star Trek native image, scans, score, help, freeze, thaw, combat, damaged saves and exit')
