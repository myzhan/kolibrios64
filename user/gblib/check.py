#!/usr/bin/env python3
"""Differential test against a sibling checkout of the original GBLIB."""
import hashlib
import os
from pathlib import Path
import subprocess
import tempfile

here = Path(__file__).resolve().parent
upstream = here.parents[2] / 'kolibrios/programs/develop/libraries/gblib'
# Leave the old algorithms intact. Replace only the 32-bit pointer layout
# and remove COFF exports to compare buffers inside one host process.
source = (upstream / 'gblib.c').read_text(encoding='cp1251')
reference = source.split('#define NULL')[0].replace('#include "gblib.h"', '').replace('gb_', 'original_gb_')
with tempfile.TemporaryDirectory(prefix='gblib-') as work:
    tmp = Path(work)
    (tmp / 'reference.h').write_text(reference)
    subprocess.run([os.getenv('CC', 'clang'), '-O1', '-fsanitize=address,undefined',
                    '-I', tmp, here / 'check.c', '-o', tmp / 'check'], check=True)
    image = subprocess.check_output([tmp / 'check'])
    assert len(image) == 300*200*3
    print('Example RGB SHA-256', hashlib.sha256(image).hexdigest())
