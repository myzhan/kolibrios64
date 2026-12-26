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
            if f.name=='x86_64-asm.h':
                # Native thread trampolines use SYSCALL directly.
                marker='DEF_ASM_OP0(ud2, 0x0f0b)'
                assert s.count(marker)==1
                s=s.replace(marker,marker+'\n     DEF_ASM_OP0(syscall, 0x0f05)')
            if f.name=='i386-asm.c':
                # In long mode ModRM 00/101 is RIP-relative. Symbolic operands
                # use PC32, numeric disp32 uses a no-base SIB. RIP points past
                # the entire instruction, including any trailing immediate.
                def patch_asm(old,new):
                    assert s.count(old)==1, old
                    return s.replace(old,new)
                s=patch_asm('asm_modrm(int reg, Operand *op)',
                            'asm_modrm(int reg, Operand *op, int *rip_end)')
                s=patch_asm("""            g(0x05 + (reg << 3));
            gen_expr32(&op->e);""", """            if (op->e.sym) {
                g(0x05 + (reg << 3));
                Sym *target = op->e.sym;
                /* An inline memory operand may name a local ELF symbol.
                   Reuse its index rather than importing it as an extern. */
                if (!target->r && target->v >= TOK_IDENT && target->v < SYM_FIRST_ANOM) {
                    Sym *var = sym_find(target->v);
                    if (var && (var->type.t & VT_STATIC) &&
                        (var->r & VT_SYM) && var->c)
                        target = var;
                }
                gen_addrpc32(VT_SYM, target, op->e.v);
                *rip_end = ind;
            } else {
                g(0x04 + (reg << 3));
                g(0x25);
                gen_expr32(&op->e);
            }""")
                s=patch_asm('    if (pa->instr_type & OPC_MODRM) {\n        /* first look',
                            '    int rip_end = 0;\n    if (pa->instr_type & OPC_MODRM) {\n        /* first look')
                s=patch_asm('asm_modrm(reg, &ops[modrm_index]);',
                            'asm_modrm(reg, &ops[modrm_index], &rip_end);')
                s=patch_asm('#ifdef I386_ASM_16\n    a32 = o32 = 0;', """    if (rip_end && ind > rip_end && !nocode_wanted) {
        unsigned char *disp = cur_text_section->data + rip_end - 4;
        write32le(disp, read32le(disp) - (ind - rip_end));
    }
#ifdef I386_ASM_16
    a32 = o32 = 0;""")
            if f.name=='x86_64-gen.c':
                # gen_addrpc32 is only correct for references with a relocation.
                # Preserve all 64 bits of literal addresses in register operands.
                load_marker='    /* we use indirect access via got */'
                store_marker='    /* we need to access the variable via got */'
                assert s.count(load_marker)==s.count(store_marker)==1
                s=s.replace(load_marker, """    if ((fr & (VT_VALMASK | VT_SYM | VT_LVAL)) == (VT_CONST | VT_LVAL)) {
        int tr = is_float(ft) ? get_reg(RC_INT) : r;
        orex(1,tr,0,0xb8 + REG_VALUE(tr));
        gen_le64(sv->c.i);
        fr = tr | VT_LVAL;
        fc = 0;
    }
""" + load_marker)
                s=s.replace(store_marker, """    if (fr == VT_CONST && !(v->r & VT_SYM)) {
        orex(1,TREG_R11,0,0xbb);
        gen_le64(v->c.i);
        pic = is64_type(bt) ? 0x49 : 0x41;
    }
""" + store_marker)
            if f.name=='tccgen.c':
                # Both expression constants and static initializers need
                # target x87 encoding even on binary64 long double hosts.
                first=s.index('            /* XXX: not portable yet */',s.index('/* CPUs usually cannot'))
                last=s.index('            sym = get_sym_ref',first)
                s=s[:first]+"""            ptr = section_ptr_add(data_section, size);
            if (size == LDOUBLE_SIZE) store_x87(ptr,vtop->c.ld);
            else memcpy(ptr,&vtop->c,size);
            size >>= 2;
"""+s[last:]
                s=s.replace('*(long double *)ptr = vtop->c.ld;', 'store_x87(ptr,vtop->c.ld);')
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
    for f in ('platform.h','platform.c','main.c','host.h','strntold.c'):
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
    # The x86-64 backend emits these calls for unsigned 64-bit conversions.
    conversions=lib[lib.index('typedef int Wtype;'):lib.index("/* XXX: we don't support several builtin")]
    first=lib.index('float __floatundisf(')
    conversions+=lib[first:lib.index('long long __fixsfdi',first)]
    conversion_names=re.findall(r' (__floatundi\w+|__fixuns\w+) *\(',conversions)
    assert len(conversion_names)==6
    first = lib.index('enum __va_arg_type {')
    varargs = lib[first:lib.index('#endif /* __x86_64__ */',first)]
    runtime = (app/'runtime.c').read_text().replace('/* TCC_VARARGS */',varargs)
    runtime = runtime.replace('/* K64_STREAMS */',(app/'streams.c').read_text())
    driver_header = (app/'include/sys/ksys.h').read_text()
    driver_types = driver_header[driver_header.index('typedef unsigned long'):driver_header.index('ksys_drv_hand_t _ksys_load_driver')]
    runtime = runtime.replace('/* K64_DRIVER_TYPES */',driver_types)
    # Reuse portable routines from the original libc.obj. The guest runtime
    # is compiled as one freestanding unit, without the 32-bit DLL headers.
    def libc_source(name):
        code = (src.parent/'libc.obj/source'/name).read_text()
        return re.sub(r'^#include .*$', '', code, flags=re.M) + '\n'

    # Reuse the original printf parser and integer conversion. Supply
    # x86-64 varargs, uncapped field padding and exact binary64 conversion.
    printer = (app/'format-print.c').read_text().replace(
        '/* K64_FORMAT_NUMBER */',(app/'format-number.c').read_text())
    runtime = runtime.replace('/* K64_FORMAT_PRINT */',printer+'\n#undef va_arg\n#undef bool\n#undef true\n#undef false\n')
    # Pop before invoking: a callback can register another callback.
    handlers = libc_source('stdlib/atexit.c').replace('NULL','0')
    handlers = handlers[:handlers.index('void __run_atexit()')] + """
void __run_atexit(void) {
    while (__last_atexit_node) {
        struct atexit_n *n = __last_atexit_node;
        __last_atexit_node = n->last;
        n->func();
        free(n);
    }
}
"""
    runtime = runtime.replace('/* K64_ATEXIT */',handlers)
    runtime += '\ntypedef unsigned long uint64_t;\n' + libc_source('ctype/is.c')
    runtime += (app/'libc.c').read_text()
    # Original itoa needs an unsigned magnitude for INT_MIN.
    itoa = libc_source('stdlib/itoa.c').replace('NULL','0')
    itoa = itoa.replace('void itoa(int n, char s[])','void itoa(int input, char s[])')
    itoa = itoa.replace('int i, sign;', 'int i, sign; unsigned n=input;').replace('sign = n','sign = input')
    runtime += itoa + (app/'strntold.c').read_text()
    for unit in ('strtold','strtod','strtof','atof'):
        runtime += re.sub(r'^#include.*$', '', libc_source('stdlib/'+unit+'.c'),
                          flags=re.M).replace('UINT_MAX','(size_t)-1')
    runtime += (app/'scan.c').read_text()
    calendar = (app/'include/time.h').read_text()
    runtime += calendar[calendar.index('typedef long time_t'):calendar.index('#endif')]
    runtime += (app/'calendar.c').read_text()
    for unit in ('ctype/tolower.c','ctype/toupper.c','stdlib/abs.c','stdlib/labs.c',
                 'stdlib/llabs.c','stdlib/rand.c'):
        runtime += libc_source(unit)
    # Only ship the configured C-locale implementation, stripping the
    # optional platform sections before the guest sees the source.
    fmt = libc_source('time/strftime.c')
    boundary = 'if (s + i < endp - 1)'
    assert fmt.count(boundary)==1
    fmt = fmt.replace(boundary, 'if (i < endp - s)')
    fmt = subprocess.run([args.clang,'-E','-P','-undef','-nostdinc','-x','c','-'],
                         input=fmt,text=True,capture_output=True,check=True).stdout
    fmt = ("""typedef unsigned long size_t;
#define NULL ((void *)0)
extern int errno;
char *strchr(const char *,int);
char *strcpy(char *,const char *);
size_t strlen(const char *);
int sprintf(char *,const char *,...);
""" + calendar[calendar.index('typedef long time_t'):calendar.index('#endif')]
           + fmt + (app/'timefmt.c').read_text())
    # Keep directory snapshots and the original libc error table out of
    # executables that need neither. Host and guest use identical headers.
    directory = '#define NULL ((void *)0)\n'
    for header in ('errno.h','sys/dir.h','sys/dirent.h'):
        directory += re.sub(r'^#include .*$', '', (app/'include'/header).read_text(), flags=re.M)
    native = (app.parent/'common/dirent.h').read_text()
    directory += native[native.index('typedef struct'):native.index('_Static_assert')]
    directory += native[native.index('static void alias_name'):]
    directory += (app/'directory.c').read_text()
    for unit in ('readdir','closedir','telldir','seekdir','rewinddir'):
        directory += libc_source('sys/'+unit+'.c')
    directory += libc_source('string/strerror.c').replace('int __errno;', '').replace(
        'default:', 'case EEXIST: return "File exists"; case EBUSY: return "Resource busy"; '
        'case EOVERFLOW: return "Value too large"; default:')
    # Translate the original single-argument x87 bodies to memory operands.
    math_header=(app/'include/math.h').read_text()
    math_names=re.findall(r'^(?:long )?double (\w+)\(',math_header,re.M)
    unary=[]
    for name in ('atan','fabs','sqrt','log','log2'):
        body=libc_source('math/'+name+'.s').split(name+':',1)[1].split('ret',1)[0]
        body='; '.join(line.strip().replace('4(%esp)','%1') for line in body.splitlines() if line.strip())
        assert body.count('%1')==1 and '%esp' not in body
        unary.append('double '+name+'(double x){ double y; __asm__("'+body+
                     '; fstpl %0":"=m"(y):"m"(x)); return y; }')
    math_source=math_header.replace('#include <stddef.h>','')+'\n'
    math_source+=libc_source('math/frexp.c').replace('double frexp(', 'static double normalized_frexp(')
    math_source+=(app/'math.c').read_text().replace('/* K64_X87_UNARY */','\n'.join(unary))
    for name in ('round','hypot','sinh','cosh','tanh','asinh','acosh','atanh'):
        body=libc_source('math/'+name+'.c').split('#ifdef TEST')[0]
        if name=='hypot':
            body=body.replace('    double ratio;', '''    double ratio;
    if(math_inf(abig)) return abig;
    if(math_inf(asmall)) return asmall;
    if(x!=x || y!=y) return x+y;''')
        if name in ('sinh','tanh','asinh','atanh'):
            body=body.replace('{','{\n    if(fabs(x)<1e-8) return x;',1)
        if name in ('asinh','acosh'):
            body=body.replace('{','{\n    if(x>1e150) return log(x)+M_LN2;',1)
        if name=='asinh':
            body=body.replace('{','{\n    if(x< -1e150) return -log(-x)-M_LN2;',1)
        if name in ('cosh','sinh'):
            body=body.replace('{','{\n    if(fabs(x)>709) return '+
                ('math_signed(exp(fabs(x)-M_LN2),x);' if name=='sinh' else 'exp(fabs(x)-M_LN2);'),1)
        math_source+=body
    pipe_source=(app/'posix-pipe.c').read_text()
    pipe_names=re.findall(r'^int (_ksys_posix_\w+)\(',driver_header,re.M)
    assert len(pipe_names)==4
    gui_header = (app/'include/sys/gui.h').read_text()
    names = re.findall(r'\b(_ksys_\w+)\(', gui_header)
    names.remove('_ksys_clear_window_title') # macro
    gui = gui_header + '\n' + (app/'gui.c').read_text()
    (d/'runtime.inc').write_text('static const char runtime_source[] = '+json.dumps(runtime)+';\n'
                                 'static const char timefmt_source[] = '+json.dumps(fmt)+';\n'
                                 'static const char directory_source[] = '+json.dumps(directory)+';\n'
                                 'static const char conversion_source[] = '+json.dumps(conversions)+';\n'
                                 'static const char *const conversion_symbols[] = {'+
                                 ','.join(map(json.dumps,conversion_names))+',0};\n'
                                 'static const char pipe_source[] = '+json.dumps(pipe_source)+';\n'
                                 'static const char *const pipe_symbols[] = {'+
                                 ','.join(map(json.dumps,pipe_names))+',0};\n'
                                 'static const char math_source[] = '+json.dumps(math_source)+';\n'
                                 'static const char *const math_symbols[] = {'+
                                 ','.join(map(json.dumps,math_names))+',0};\n'
                                 'static const char gui_source[] = '+json.dumps(gui)+';\n'
                                 'static const char *const gui_symbols[] = {'+
                                 ','.join(map(json.dumps,names))+',0};')
    subprocess.run([args.clang, '-DK64_HOST', '-std=gnu11', '-Wno-pointer-sign',
                    '-fno-strict-aliasing', '-fwrapv', '-O1', 'main.c', '-o', 'host', '-lm'],
                   cwd=d, check=True)
    shutil.copytree(app/'include', d/'include')
    def verify(name):
        blob = (d/name).read_bytes()
        magic, header, start, flags, entry, data, count = struct.unpack_from('<8sIIQQII',blob)
        assert (magic,header,start,flags)==(b'K64APP01',24,40,1)
        assert 0x1004000e0<=entry<0x100400000+data
        assert data+count==len(blob)
        return blob

    def compile_client(name, directory=None, filename='core.inc'):
        # Replace the host's dummy startup with startup.inc at assembly time.
        folder = app.parent/(directory or name)
        shutil.copyfile(folder/(name+'.c'), d/'client.c')
        subprocess.run([d/'host','-Werror -Iinclude client.c -o client.bin'],cwd=d,check=True)
        blob = verify('client.bin')
        entry, data, count = struct.unpack_from('<QII',blob,24)
        assert 0x100400000+224 <= entry < 0x100400000+data
        lines = ['; Generated by tools/gen-ktcc.py from '+name+'.c',
                 f'kt_entry = {entry:#x}', f'kt_source = {data}', f'kt_count = {count}']
        for offset in range(224,len(blob),32):
            lines.append('db '+','.join(map(str,blob[offset:offset+32])))
        output = '\n'.join(lines)+'\n'
        target = folder/filename
        if args.check:
            if target.read_text()!=output:
                raise SystemExit(f'{target} differs from generated output')
        else:
            target.write_text(output)

    compile_client('drv_test')
    compile_client('backy')
    compile_client('binclock','bcc_lib','binclock.inc')
    if args.check:
        shutil.copyfile(root/'tests/stage2-desktop/ktcc-thread-stack.c',d/'stack.c')
        subprocess.run([d/'host','-Werror -Iinclude stack.c -o stack.bin'],cwd=d,check=True)
        verify('stack.bin')
        shutil.copyfile(app/'multithread_io.c',d/'multi.c')
        subprocess.run([d/'host','-Werror -Iinclude multi.c -o multi.bin'],cwd=d,check=True)
        verify('multi.bin')
        for sample in ('clayer/msgbox','clayer/rasterworks','defgen','shell_test','file_io','pipe','consoleio','math_test','libc_test','stdio_test','abort_test','string_test','strftime_test'):
            shutil.copyfile(app/(sample+'.c'),d/'sample.c')
            subprocess.run([d/'host','-Werror -Iinclude sample.c -o sample.bin'],cwd=d,check=True)
            assert (b'File exists' in verify('sample.bin')) == (sample=='stdio_test')
        shutil.copyfile(root/'tests/stage2-desktop/ktcc-msgbox.c',d/'msgcheck.c')
        subprocess.run([d/'host','-Werror -Iinclude msgcheck.c -o msgcheck.bin'],cwd=d,check=True)
        assert b'\x0f\x05\x0f\x0b' in verify('msgcheck.bin')
        shutil.copyfile(root/'tests/stage2-desktop/ktcc-math.c',d/'mathcheck.c')
        subprocess.run([d/'host','-Werror -Iinclude mathcheck.c -o mathcheck.bin'],cwd=d,check=True)
        assert b'math OK' in verify('mathcheck.bin')
        shutil.copyfile(app/'dir_example.c',d/'dir.c')
        subprocess.run([d/'host','-Werror -Iinclude dir.c -o dir.bin'],cwd=d,check=True)
        assert b'File exists' in verify('dir.bin')
        shutil.copyfile(app/'futex.c',d/'futex.c')
        subprocess.run([d/'host','-Werror -Iinclude futex.c -o futex.bin'],cwd=d,check=True)
        verify('futex.bin')
        shutil.copyfile(app/'thread_work.c',d/'threads.c')
        subprocess.run([d/'host','-Werror -Iinclude threads.c -o threads.bin'],cwd=d,check=True)
        assert b'Create thread!' in verify('threads.bin')
        shutil.copyfile(app/'basic_gui.c',d/'basic_gui.c')
        subprocess.run([d/'host','-Werror -Iinclude basic_gui.c -o gui.bin'],cwd=d,check=True)
        assert b'POP pressed' in verify('gui.bin')
        shutil.copyfile(app/'hello.c', d/'hello.c')
        subprocess.run([d/'host','-Iinclude -DLIMIT=20 hello.c -o hello.bin'],cwd=d, check=True)
        # The date formatter should appear only for consumers of that unit.
        assert b'Wednesday\0' not in verify('hello.bin')
        # Including GUI declarations alone must not pull in the window runtime.
        for prefix in ('', '#include <math.h>\n', '#include <sys/ksys.h>\n'):
            (d/'plain.c').write_text(prefix+'int main(void){return 0;}')
            subprocess.run([d/'host','-Werror -Iinclude plain.c -o plain.bin'],cwd=d,check=True)
            if not prefix:
                plain = verify('plain.bin')
            else:
                assert verify('plain.bin') == plain
        shutil.copyfile(root/'tests/stage2-desktop/ktcc-streams.c',d/'streams.c')
        subprocess.run([d/'host','-Werror -Iinclude streams.c -o streams.bin'],cwd=d,check=True)
        assert b'Wednesday\0' in verify('streams.bin')
        shutil.copyfile(args.source/'programs/develop/tinybasic/TinyBasic.c',d/'basic.c')
        subprocess.run([d/'host','-Iinclude basic.c -o basic.bin'],cwd=d,check=True)
        verify('basic.bin')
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
