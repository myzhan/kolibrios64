"""Run the game with scripted UTF-8 input and a short-writing console."""
import os
from pathlib import Path
import subprocess
import tempfile

here = Path(__file__).resolve().parent
(here/'cities.dat').read_text(encoding='utf-8')
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp)/'check'
    subprocess.run([os.environ.get('CC','cc'), '-std=c11', '-Wall', '-Wextra',
                    '-Werror', 'check.c', '-o', exe], cwd=here, check=True)
    subprocess.run([exe], cwd=here, check=True)
