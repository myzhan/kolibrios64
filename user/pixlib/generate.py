"""Generate native PixLib code and imports for the original SDK examples."""
import argparse
from pathlib import Path
import re
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1]/'tools'))
from native_fasm import app_imports, compile_c, fasm_source


def generate(clang):
    names = re.findall(r'\b(\w+)\(', (here/'pixlib.h').read_text())
    assert len(set(names)) == len(names) == 16
    yield 'imports.inc', app_imports([('PIXLIB', ' '.join(names))])
    names.insert(1, 'version')
    header = ['        dq LIBRARY_V2_MAGIC',
              f'        dd image_end-base,{len(names)},image_end-base,image_end-base+8192,0,code_start-base']
    header.extend(f'        dd {n}-base,name_{n}-base' for n in names)
    header.extend(f"name_{n} db '{n}',0" for n in names)
    yield 'exports.inc', '\n'.join(header)+'\ncode_start:\n'
    for name,base,limit in [('library','image_end',8192),('demo','0x100600000',16384)]:
        with tempfile.TemporaryDirectory() as tmp:
            source = Path(shutil.copy(here/(name+'.c'), tmp))
            asm = compile_c(source, clang, extra_flags=('-I',str(here),'-Wall','-Werror'))
            if re.search(r'\.quad\s+[.a-zA-Z_]', asm):
                raise ValueError('unexpected absolute pointer')
            code = fasm_source(asm, 'px_'+name, base, read_only_tables=True)
            yield name+'.inc', code.replace('end virtual',f'assert $-{base}<={limit}\nend virtual')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--check',action='store_true')
    parser.add_argument('--clang',default='clang')
    opts = parser.parse_args()
    for name, text in generate(opts.clang):
        if opts.check:
            if (here/name).read_text()!=text:
                raise SystemExit('Regenerate '+name)
        else:
            (here/name).write_text(text)
