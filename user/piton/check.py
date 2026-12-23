"""Run the real PITON state transitions and renderer against an in-memory screen."""
import subprocess
import tempfile
from pathlib import Path

with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp)/'check'
    subprocess.run(['clang', '-O2', '-Wall', '-Werror', Path(__file__).with_name('check.c'),
                    '-o', exe], check=True)
    subprocess.run([exe], check=True)
