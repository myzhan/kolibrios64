"""Compile the SDK C and C++ samples separately, with a shared native console."""
import argparse
import os
from pathlib import Path
import sys
import tempfile

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1]/'tools'))
import cmm64
from native_fasm import compile_c, fasm_source


def generate(clang):
    yield 'console.inc', cmm64.generate(cmm64.read_source(HERE/'console.cmm'), (), clang)
    with tempfile.TemporaryDirectory() as tmp:
        for ext in ('c', 'cpp'):
            source = Path(tmp)/('sample.'+ext)
            linkage = 'extern "C" ' if ext=='cpp' else ''
            source.write_text(linkage+'int sdk_main(void);\n#define main sdk_main\n'
                              f'#include "hello.{ext}"\n')
            asm = compile_c(source, clang, extra_flags=(
                '-nostdinc', '-I', str(HERE/'include'), '-I', str(HERE), '-Werror'))
            # These examples have no state outside the shared console.
            result = fasm_source(asm, 'hello', '0')
            yield 'hello_'+ext+'.inc', result.replace('end virtual', 'assert $ = 0\nend virtual')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    for name, text in generate(os.environ.get('CLANG', 'clang')):
        target = HERE/name
        if not args.check:
            target.write_text(text)
        elif target.read_text()!=text:
            raise SystemExit('Regenerate user/sdkhello/'+name)
