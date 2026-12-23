#!/usr/bin/env python3
"""Translate the KolibriOS TinyCC 0.9.26 C sources to native fasm2."""
import argparse
import json
from pathlib import Path
import re
import shutil
import struct
import subprocess
import tempfile
from native_fasm import compile_c, fasm_source

root = Path(__file__).resolve().parents[1]
app = root / 'user/ktcc'
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--source', type=Path, default=root.parent/'kolibrios')
parser.add_argument('--clang', default='clang')
parser.add_argument('--check', action='store_true')
args = parser.parse_args()
src = args.source/'programs/develop/ktcc/source'
with tempfile.TemporaryDirectory(prefix='ktcc64-') as tmp:
    d = Path(tmp)
    for f in src.iterdir():
        if f.suffix in ('.c','.h','.def'):
            # The freestanding layer supplies only the C interfaces used by
            # the compiler. Keep all local TCC headers and target definitions.
            s = f.read_text(encoding='latin1')
            s = re.sub(r'^\s*#\s*include\s*<[^>]+>', '', s, flags=re.M)
            s = s.replace('sscanf(TCC_VERSION, "%d.%d.%d", &a, &b, &c);','a = 0; b = 9; c = 26;')
            if f.name=='tccgen.c':
                # force_charshort_cast shifts in the source register width.
                # A 32-bit shift pair leaves bits 16..31 of a long intact.
                old='bits = 32 - bits;'
                pos=s.index(old,s.index('static void force_charshort_cast(int t)\n{'))
                s=s[:pos]+('bits = ((vtop->type.t & VT_BTYPE) == VT_LLONG ? 64 : 32) - bits;'
                           + s[pos+len(old):])
            (d/f.name).write_text(s)
    (d/'config.h').write_text('''#define TCC_VERSION "0.9.26"
#define CONFIG_TCC_STATIC
#define TCC_TARGET_X86_64
#define TCC_UCLIBC
#define ONE_SOURCE
#define LIBTCCAPI static
#define PUB_FUNC static
''')
    for f in ('platform.h','platform.c','main.c','host.h'):
        shutil.copyfile(app/f,d/f)
    frontend = root/'user/cmm_compiler'
    shutil.copyfile(frontend/'frontend.c',d/'frontend.c')
    bindings = (frontend/'bindings.h').read_text()
    bindings = bindings.replace('/* K64_BACKGROUND */',(root/'tools/cmm64/background.hpp').read_text())
    bindings = bindings.replace('/* K64_SCREEN */',(root/'tools/cmm64/screen.h').read_text())
    bindings = bindings.replace('/* K64_CLIP_SLOTS */',(root/'tools/cmm64/clipboard-slots.h').read_text())
    bindings = bindings.replace('/* K64_MENU */',(root/'tools/cmm64/menu-launch.h').read_text())
    (d/'bindings.inc').write_text('static const char cmm_bindings[] = '+json.dumps(bindings)+';')
    # Use the matching x86-64 va_list layout from this exact compiler revision.
    lib = (src/'lib/libtcc1.c').read_text(encoding='latin1')
    first = lib.index('enum __va_arg_type {')
    varargs = lib[first:lib.index('#endif /* __x86_64__ */',first)]
    runtime = (app/'runtime.c').read_text().replace('/* TCC_VARARGS */',varargs)
    runtime = runtime.replace('/* K64_STREAMS */',(app/'streams.c').read_text())
    # Reuse portable routines from the original libc.obj. The guest runtime
    # is compiled as one freestanding unit, without the 32-bit DLL headers.
    def libc_source(name):
        code = (src.parent/'libc.obj/source'/name).read_text()
        return re.sub(r'^#include .*$', '', code, flags=re.M) + '\n'

    runtime += '\ntypedef unsigned long uint64_t;\n' + libc_source('ctype/is.c')
    runtime += (app/'libc.c').read_text()
    for unit in ('ctype/tolower.c','ctype/toupper.c','stdlib/abs.c','stdlib/labs.c',
                 'stdlib/llabs.c','stdlib/rand.c'):
        runtime += libc_source(unit)
    (d/'runtime.inc').write_text('static const char runtime_source[] = '+json.dumps(runtime)+';')
    if args.check:
        subprocess.run([args.clang, '-DK64_HOST', '-std=gnu11', '-Wno-pointer-sign',
                        '-fno-strict-aliasing', '-fwrapv', '-O1', 'main.c', '-o', 'host', '-lm'],
                       cwd=d, check=True)
        shutil.copytree(app/'include', d/'include')
        shutil.copyfile(app/'hello.c', d/'hello.c')
        subprocess.run([d/'host','-Iinclude -DLIMIT=20 hello.c -o hello.bin'],cwd=d, check=True)
        def verify(name):
            blob = (d/name).read_bytes()
            magic, header, start, flags, entry, data, count = struct.unpack_from('<8sIIQQII',blob)
            assert (magic,header,start,flags)==(b'K64APP01',24,40,1)
            assert 0x1004000a0<=entry<0x100400000+data
            assert data+count==len(blob)
            return blob

        verify('hello.bin')
        shutil.copyfile(root/'tests/stage2-desktop/ktcc-streams.c',d/'streams.c')
        subprocess.run([d/'host','-Werror -Iinclude streams.c -o streams.bin'],cwd=d,check=True)
        verify('streams.bin')
        examples = ['cmm_template/t.c','cmm_console/console.c','cmm_timers/timers.c',
                       'cmm_math/math.c','cmm_array/array.c','cmm_collections/collections.c',
                       'cmm_window/window.c','cmm_rgb/rgb.c','cmm_info/info.c',
                       'cmm_menu/menu.c','cmm_pigex/pigex.c','cmm_notify/notify.c','pipet/pipet.c',
                       'armdemo/armdemo.cmm','allocdemo/allocdemo.cmm','brainfuck/brainfuck.cmm',
                       'lisp/lisp.cmm','kernprobe/kernprobe.cmm']
        sources = [root/'user'/name for name in examples]
        sources.append(root/'tests/stage2-desktop/cmm-clipboard.c')
        for source in sources:
            shutil.copyfile(source,d/'example.c')
            subprocess.run([d/'host','--cmm','-Werror -Iinclude /OPATH=example.bin example.c'],cwd=d,check=True)
            verify('example.bin')
        (d/'example.c').write_text("""
            // The lexer must leave @, #, loop and comments inside strings intact.
            char sample[] = "@F() #x loop() /*not a comment*/";
            :dword readword(addr p){ RETURN DSWORD[p+1]; }
            void test_forward()
              collection_int local=0;
              int i;
            {
                local.add(2);
                { Array local=0; local.init(0); local.set(3,1); }
                IF (local.get(0)==2) /* chained */ && (!i = local.get(1)) || (false) {
                    debugln("IF (a) && (b) is not code");
                }
            }
            void main(){ byte block[8]; addr p=#block;
                DSWORD[p+1]=0x1234; IF(readword(p)!=0x1234) @ExitProcess(); }
        """)
        subprocess.run([d/'host','--cmm','-Iinclude example.c -o example.bin'],cwd=d,check=True)
        previous = verify('example.bin')
        assert b'@F() #x loop() /*not a comment*/' in previous
        for invalid in ('#include "../lib/unsupported.h"', 'void main(){ /* unclosed',
                        'void main(){char *s="unterminated;}', 'void main(){DSBYTE[1=3;}'):
            (d/'example.c').write_text(invalid)
            result = subprocess.run([d/'host','--cmm','-Iinclude example.c -o example.bin'],
                                    cwd=d,capture_output=True)
            assert result.returncode == 1 and b'error:' in result.stderr, result
            assert (d/'example.bin').read_bytes() == previous
        (d/'library.c').write_text('long answer=42; long calc(long a){return answer+a;}')
        (d/'main source.c').write_text('extern long calc(long); int main(void){return calc(1)!=43;}')
        subprocess.run([d/'host','"main source.c" library.c -o app.bin'],cwd=d,check=True)
        app_image = verify('app.bin')
        for source in ('int main( {', 'int missing(void); int main(void){return missing();}',
                       'char bad[0x1ef001]; int main(void){return bad[0];}'):
            (d/'bad.c').write_text(source)
            result = subprocess.run([d/'host','bad.c -o app.bin'],cwd=d,capture_output=True)
            assert result.returncode == 1 and b'error:' in result.stderr, result
            assert (d/'app.bin').read_bytes()==app_image
        result = subprocess.run([d/'host','hello.c -o ./HELLO.C'],cwd=d,capture_output=True)
        assert result.returncode == 1 and b'would replace' in result.stderr, result
    asm = compile_c(d/'main.c',args.clang,extra_flags=('-std=gnu11','-Dfile=kt_file','-Dload=kt_load','-Dstore=kt_store','-Dinc=kt_inc','-Dch=kt_ch','-fno-strict-aliasing','-fwrapv','-Wno-pointer-sign','-Wno-incompatible-pointer-types','-Wno-unused-function','-Wno-int-conversion','-Wno-format','-ferror-limit=0'))
    out = fasm_source(asm,'ktcc','tool_bss',initialized_data=True)
    if args.check:
        if (app/'core.inc').read_text()!=out:
            raise SystemExit('core.inc differs from generated output. Check the Clang version.')
        print('PASS TinyCC native generator, header layout, multi-unit link and error handling')
    else:
        (app/'core.inc').write_text(out)
