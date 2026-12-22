"""Supply Dicty's shared native headers to tools/cmm64.py."""
import os
from pathlib import Path
import sys

APP = Path(__file__).resolve().parent
sys.path.insert(0, str(APP.parents[1] / 'tools'))
import cmm64


def generate(clang='clang'):
    speech = APP.parent / 'speech'
    output = (speech / 'output.h').read_text().replace(
        '#include "marat.h"', (speech / 'marat.h').read_text())
    headers = '\n'.join([(APP / 'lexicon.h').read_text(), output,
                         (APP.parent / 'common/resize.h').read_text()])
    # C-- inline already has internal linkage.
    source = headers.replace('static inline ', 'inline ') + '\n' + cmm64.read_source(APP / 'dicty.cmm')
    return cmm64.generate(source, (), clang)


if __name__ == '__main__':
    (APP / 'core.inc').write_text(generate(os.getenv('CLANG', 'clang')))
