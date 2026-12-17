"""Rebuild the GNU LIBICONV-based K64 library and its native client."""
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

original = here.parents[2] / 'kolibrios/programs/develop/libraries/iconv'


def library():
    # Retain the original IDs, C codecs, open routine and both dispatches.
    # Enable the two additional codecs shipped alongside the original seven.
    s = (original / 'iconv.c').read_text().replace('unsigned int size_t', 'unsigned long size_t')
    s = s[:s.index('int strcmp (')] + '''static int strcmp(const char *s,const char *t) {
    for (;;) {
        while (*s=='-' || *s=='_') s++;
        while (*t=='-' || *t=='_') t++;
        int a=*s++, b=*t++;
        if (a>='a' && a<='z') a-=32;
        if (b>='a' && b<='z') b-=32;
        if (!a || a!=b) return a-b;
    }
}
#define KOI8_R 7
#define ISO8859_1 8
#include "koi8_r.h"
#include "iso8859_1.h"
''' + s[s.index('#include "cp866.h"'):]
    s = s.replace('    return -1;\n}', '''    if (!strcmp(what,"KOI8-R")) return KOI8_R;
    if (!strcmp(what,"ISO8859-1")) return ISO8859_1;
    return -1;
}''', 1)
    for func in ('mbtowc', 'wctomb'):
        at = s.index('case CP866: '+func)
        s = s[:at] + ''.join(f'case {enc}: {func}={enc.lower()}_{func}; break;\n        '
                             for enc in ('KOI8_R', 'ISO8859_1')) + s[at:]
    s = s.replace('size_t iconv(', 'static long convert(')
    s = s[:s.index('size_t *outbytesleft)')] + '''size_t *outbytesleft, int strict) {
    int to, from;
    ''' + s[s.index('int (*mbtowc)'):]
    s = s[:s.index('    char *str;')] + s[s.index('    to=cd>>16;'):]
    return s[:s.index('    count1=0;')] + (here / 'convert.c').read_text()


def generate():
    with tempfile.TemporaryDirectory() as tmp:
        src = Path(tmp) / 'library.c'
        src.write_text(library())
        clang = os.getenv('CLANG', 'clang')
        if '--check' in sys.argv:
            src.write_text(library() + '\n' + (here / 'check.c').read_text())
            exe = Path(tmp) / 'check'
            subprocess.run([clang, '-std=c11', '-I', str(original), str(src), '-o', str(exe)], check=True)
            subprocess.run([str(exe)], check=True)
            print('PASS ICONV legacy byte round trips and invalid UTF-8 rejection')
            return
        asm = compile_c(src, clang, extra_flags=('-I', str(original)))
        # K64LIB02 has no absolute pointer fixups in this image.
        if re.search(r'^\s*\.quad\s+[^0-9-]', asm, re.M) or '.bss' in asm:
            raise ValueError('Expected a position-independent, read-only library')
        output = fasm_source(asm, 'codec', '0')
        (here / 'library.inc').write_text(output[:output.index('virtual at 0')])
        cli = Path(shutil.copy(here / 'iconv.c', tmp))
        asm = compile_c(cli, clang, extra_flags=('-I', str(here.parent / 'common')))
        (here / 'core.inc').write_text(fasm_source(asm, 'cli', 'tool_bss'))


if __name__ == '__main__':
    generate()
