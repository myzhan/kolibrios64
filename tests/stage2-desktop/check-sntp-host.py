#!/usr/bin/env python3
"""Run the SNTP assembly's 12 clock cases without a kernel or disk image."""
import os
from pathlib import Path
import platform
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
APP = ROOT / 'user/sntp'


def check():
    mac = platform.system() == 'Darwin'
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    default = 'build/fasm2-bootstrap/fasmg-macos-x64' if mac else 'fasmg.x64'
    assembler = os.environ.get('FASMG', str(fork / default))
    compiler = os.environ.get('CC', 'cc')
    arch = ['-arch', 'x86_64'] if mac else []
    with tempfile.TemporaryDirectory(prefix='k64-sntp-') as tmp:
        work = Path(tmp)
        subprocess.run([assembler, "-iInclude 'fasm2.inc'", APP / 'check-sample.asm', work / 'sample.bin'],
                       env={**os.environ, 'INCLUDE': str(fork / 'include')}, check=True)
        # check.c embeds sample.bin with .incbin in the host executable.
        subprocess.run([compiler, *arch, '-Wall', '-Wextra', '-Werror', APP / 'check.c', '-o', 'check'],
                       cwd=work, check=True)
        subprocess.run([work / 'check'], check=True)


if __name__ == '__main__':
    check()
