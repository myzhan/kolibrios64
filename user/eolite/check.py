"""Check Eolite's single-list geometry, history and commands on a host fixture."""
import os
from pathlib import Path
import subprocess
import tempfile
from generate import kfm2, variant, HERE, KFM

with tempfile.TemporaryDirectory() as directory:
    tmp = Path(directory)
    (tmp / 'backend.h').write_text(kfm2['manager_source'](HERE, variant()))
    subprocess.run([os.getenv('CLANG', 'clang'), '-I'+directory, '-I'+str(KFM),
                    '-I'+str(HERE), '-O2', '-fsanitize=address,undefined',
                    '-fno-sanitize-recover=all', HERE / 'check.c', '-o', tmp/'check'], check=True)
    subprocess.run([tmp/'check'], cwd=HERE, check=True)
