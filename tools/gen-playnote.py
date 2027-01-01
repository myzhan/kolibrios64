#!/usr/bin/env python3
"""Build the upstream PlayNote main and K64 PCM adapter with LLVM 18."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import tempfile

from native_fasm import compile_c, fasm_source

APP = Path(__file__).resolve().parents[1] / 'user/playnote'
ORIGINAL = Path('programs/media/Beat/PlayNote')


def generate(clang, source):
    upstream = APP / 'upstream'
    if source:
        for name in ('PlayNote.c', 'PlayNote_lib1.h', 'PlayNote_lib2.h'):
            if (upstream / name).read_bytes() != (source / ORIGINAL / name).read_bytes():
                raise ValueError(f'Original source mismatch: {name}')

    with tempfile.TemporaryDirectory() as tmp:
        work = Path(tmp)
        # Normalize CRLF only on the temporary copy. The i386 headers
        # remain beside the original for comparison with the K64 calls.
        (work / 'main.inc').write_text((upstream / 'PlayNote.c').read_text())
        subprocess.run(['patch', '-s', '-f', '-F', '0', 'main.inc'], cwd=work,
                       input=(APP / 'main.patch').read_bytes(), check=True)
        sample = Path(shutil.copy(APP / 'sample.c', work))
        unit = Path(shutil.copy(APP / 'playnote.c', work))
        backend = compile_c(sample, clang, extra_flags=('-Wall', '-Werror'))
        asm = compile_c(unit, clang, extra_flags=('-Wall', '-Werror', '-Dmain=playnote_main'))
    def fragment(text, name):
        code = fasm_source(text, name, name+'_bss')
        return code.replace('\nend virtual\n', f'\n{name}_bss_end = $\nend virtual\n')

    return {
        'sample.inc': fragment(backend, 'sample'),
        'client.inc': ('; PlayNote by JohnXenox, generated with tools/gen-playnote.py\n'
                       + fragment(asm, 'playnote')),
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default=os.environ.get('CLANG', 'clang'))
    parser.add_argument('--source', type=Path, help='also compare snapshots with a KolibriOS tree')
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    for name, code in generate(args.clang, args.source).items():
        target = APP / name
        if args.check:
            if code != target.read_text():
                raise SystemExit(f'Regenerate user/playnote/{name}')
        else:
            target.write_text(code)


if __name__ == '__main__':
    main()
