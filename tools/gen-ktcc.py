#!/usr/bin/env python3
"""Translate the KolibriOS TinyCC 0.9.26 C sources to native fasm2."""
import argparse
import ktcc_simd
import ktcc_gpr
import ktcc_asm
import ktcc_wchar
import ktcc_heap
import ktcc_string
import json
import os
from pathlib import Path
import re
import runpy
import shutil
import struct
import subprocess
import sys
import tempfile
from xdpk_native import bootstrap_native, check_native_tinygl, check_native_units
from native_fasm import compile_c, fasm_source

def check_pascal_tinygl(original, binding):
    """Compare public TinyGL.pas types with the signatures used by xp_builtin."""
    unit = original.read_text(encoding='latin1').lower()
    table = binding.read_text()
    types = {'longint':'i', 'glenum':'i', 'glsizei':'i', 'glint':'i', 'gluint':'i',
             'glbitfield':'i', 'glboolean':'b', 'glubyte':'u', 'glfloat':'f',
             'glclampf':'f', 'gldouble':'d', 'glclampd':'d', 'pointer':'p',
             'glvoid':'p', 'gluquadricobj':'p', 'pglfloat':'F', 'pgldouble':'D',
             'pglint':'I', 'pgluint':'I'}
    references = {'tkosglcontext':'C', 'gluint':'V'}
    declarations = re.findall(r'^\s*(\w+):\s*(?:procedure|function)\b(.*)stdcall;', unit, re.M)
    signatures = dict(re.findall(r'\{"(\w+)","(\w+)"\}', table.split('functions[]={')[1]))
    for name, args in declarations:
        groups, result = re.fullmatch(r'(?:\((.*)\))?\s*(?::\s*(\w+))?\s*', args).groups()
        sig = types[result] if result else 'v'
        if groups:
            for group in groups.split(';'):
                names, typename = group.strip().split(':')
                kinds = references if names.startswith('var ') else types
                sig += kinds[typename.strip()] * (names.count(',')+1)
        assert signatures.get(name) == sig, (name, sig, signatures.get(name))
    constants = re.findall(r'^\s*(gl_\w+)\s*=\s*(.*?);', unit, re.M)
    values = {key:int(val, 0) for key, val in re.findall(r'\{"(gl_\w+)",(\w+)\}', table)}
    for key, val in constants:
        if val in ('false', 'not gl_false'):
            assert f'xp_define("{key}",XS_CONST,xp_constant(xp->boolean,{int(val!="false")}))' in table
        else:
            assert values.get(key) == int(val.replace('$','0x'), 0), (key, val, values.get(key))
    assert len(declarations)==112 and len(constants)==458
    print('PASS TinyGL.pas function signatures and constants', len(declarations), len(constants))


root = Path(__file__).resolve().parents[1]
app = root / 'user/ktcc'
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--source', type=Path, default=root.parent/'kolibrios')
parser.add_argument('--clang', default='clang')
mode = parser.add_mutually_exclusive_group()
mode.add_argument('--tool-clients-only', action='store_true',
                  help='regenerate the installed SDK compilers and command-line tools')
mode.add_argument('--sdk-library', choices=('c','m','network','console','box_lib','img','http','sound'),
                  help='regenerate a single installed static archive')
mode.add_argument('--core-only', action='store_true', help='regenerate only the shared KTCC driver for fasm2')
mode.add_argument('--check', action='store_true')
mode.add_argument('--host-only', type=Path, metavar='PATH',
                  help='write a standalone development compiler and skip shared build products')
mode.add_argument('--xdpk', metavar='COMMAND',
                  help='compile one Pascal command line in the current directory and exit')
args = parser.parse_args()
src = args.source/'programs/develop/ktcc/source'
memory_builtins = ('memcpy', 'memmove', 'memset', 'memcmp', 'memchr', 'strlen', 'strcmp')
cpu_builtins = ('cpu_init', 'cpu_supports', 'cpu_is')
hint_builtins = ('prefetch', 'assume_aligned', 'expect_with_probability')
control_builtins = ('assume', 'unreachable', 'trap')
va_builtins = ('va_arg', 'va_copy', 'va_end')
bit_builtins = [('bswap'+str(width), 'BSWAP', width) for width in (16, 32, 64)]
bit_builtins += [(name+suffix, name.upper(), width)
                 for name in ('clz', 'ctz', 'ffs', 'popcount', 'parity')
                 for suffix, width in (('', 32), ('l', 64), ('ll', 64))]
overflow_builtins = [(op+'_overflow', op.upper(), '-1') for op in ('add', 'sub', 'mul')]
overflow_builtins += [(op+'_overflow_p', op.upper(), 'K64_PREDICATE')
                      for op in ('add', 'sub', 'mul')]
overflow_builtins += [(sign+op+suffix+'_overflow', op.upper(),
                       kind + (' | VT_UNSIGNED' if sign == 'u' else ''))
                      for op in ('add', 'sub', 'mul') for sign in ('s', 'u')
                      for suffix, kind in (('', 'VT_INT'), ('l', 'VT_LLONG'), ('ll', 'VT_LLONG'))]
generic_atomics = {'atomic_load': 'LOAD', 'atomic_store': 'STORE',
                   'atomic_exchange': 'EXCHANGE', 'atomic_compare_exchange': 'CAS_EXPECT'}
atomic_builtins = {
    'c11_atomic_init': 'INIT', 'c11_atomic_store': 'STORE', 'c11_atomic_load': 'LOAD',
    'c11_atomic_exchange': 'EXCHANGE', 'c11_atomic_compare_exchange_strong': 'CAS_EXPECT',
    'c11_atomic_compare_exchange_weak': 'CAS_EXPECT', 'c11_atomic_thread_fence': 'FENCE',
    'c11_atomic_signal_fence': 'SIGNAL', 'atomic_is_lock_free': 'LOCK_FREE',
    'sync_synchronize': 'FENCE', 'sync_lock_test_and_set': 'EXCHANGE',
    'sync_lock_release': 'CLEAR', 'sync_val_compare_and_swap': 'CAS_OLD',
    'sync_bool_compare_and_swap': 'CAS_BOOL', 'atomic_load_n': 'LOAD',
    'atomic_store_n': 'STORE', 'atomic_exchange_n': 'EXCHANGE',
    'atomic_compare_exchange_n': 'CAS_EXPECT', 'atomic_thread_fence': 'FENCE',
    'atomic_signal_fence': 'SIGNAL', 'atomic_test_and_set': 'TEST', 'atomic_clear': 'CLEAR',
    **generic_atomics,
}
for op in ('add', 'sub', 'and', 'or', 'xor', 'nand'):
    if op != 'nand':
        atomic_builtins[f'c11_atomic_fetch_{op}'] = op.upper()
    atomic_builtins.update({f'sync_fetch_and_{op}': op.upper(), f'atomic_fetch_{op}': op.upper(),
                            f'sync_{op}_and_fetch': op.upper(), f'atomic_{op}_fetch': op.upper()})
fp_builtins = {}
for name, op in (('fpclassify', 'CLASS'), ('isfinite', 'FINITE'), ('isinf', 'INF'),
                 ('isinf_sign', 'INF_SIGN'), ('isnan', 'NAN'), ('isnormal', 'NORMAL'),
                 ('signbit', 'SIGN'), ('signbitf', 'SIGN'), ('signbitl', 'SIGN')):
    fp_builtins[name] = f'k64_fp_class(K64_FP_{op})'
for name, op in (('greater', 'GT'), ('greaterequal', 'GE'), ('less', 'LT'),
                 ('lessequal', 'LE'), ('lessgreater', 'LG'), ('unordered', 'UNORDERED')):
    fp_builtins['is'+name] = f'k64_fp_compare(K64_FP_{op})'
for suffix, bt in (('f', 'FLOAT'), ('', 'DOUBLE'), ('l', 'LDOUBLE')):
    for name in ('huge_val', 'inf', 'nan'):
        fp_builtins[name+suffix] = f'k64_fp_special(VT_{bt}, {int(name == "nan")})'


def regex_library():
    """Expand MenuetLibC's two engine variants without requiring SDK headers at link time."""
    directory = app/'menuetlibc/regex'
    menuet = args.source/'programs/develop/libraries/menuetlibc'
    header = (directory/'regex.h').read_text().replace('#ifdef __cplusplus',
        '/* K64 adaptation: make size_t and LP64 off_t available directly. */\n'
        '#include <sys/types.h>\n\n#ifdef __cplusplus', 1)
    assert (app/'include/regex.h').read_text() == '\n'.join(
        line.rstrip() for line in header.splitlines())+'\n'
    for path in sorted(directory.iterdir()):
        original = menuet/('include' if path.name=='regex.h' else 'src/libc/posix/regex')/path.name
        if original.exists():
            assert original.read_bytes()==path.read_bytes(), path

    def expand(name):
        source = (directory/name).read_text()
        if name=='regexec.c':
            # states1 used to be an alias for states, which is redefined
            # to char * for the large matcher. Use an explicit LP64 word
            # for the threshold AND every mask/shift in the small matcher.
            small, large = source.split('/* now undo things */')
            small = small.replace('#define\tstates\tlong', '#define\tstates\tunsigned long')
            small = small.replace('#define\tstates1\tstates', '#define\tstates1\tunsigned long')
            small = small.replace('#define\tonestate\tint', '#define\tonestate\tunsigned long')
            small = small.replace('(unsigned)', '(unsigned long)').replace('1 << (n)', '1UL << (n)')
            source = small + large
        if name=='regex2.h':
            # Keep strip opcodes in the original unsigned 32-bit field.
            source = source.replace('<<OPSHIFT', 'U<<OPSHIFT')
        return re.sub(
            r'^#include (?:"([^"]+)"|<(regex\.h)>|<[^>]+>)',
            lambda m: expand(m[1] or m[2]) if m[1] or m[2] else '', source, flags=re.M)

    prefix = '''/* K64 adaptation of DJ Delorie's MenuetLibC regex for LP64 and standalone linking. */
typedef unsigned long size_t;
typedef long off_t;
#define NULL ((void *)0)
#define assert(expr) ((void)0)
void *malloc(size_t);
void *realloc(void *, size_t);
void free(void *);
int memcmp(const void *, const void *, size_t);
void *memcpy(void *, const void *, size_t);
void *memmove(void *, const void *, size_t);
void *memset(void *, int, size_t);
size_t strlen(const char *);
int strcmp(const char *,const char *);
int strncmp(const char *,const char *,size_t);
char *strcpy(char *,const char *);
char *strncpy(char *,const char *,size_t);
int sprintf(char *,const char *,...);
''' + (app/'include/limits.h').read_text() + (app/'include/ctype.h').read_text()
    return {name:prefix + '\n' + expand(name+'.c') + '\n'
            for name in ('regcomp','regexec','regerror','regfree')}


def command_library():
    """Build the in-tree Mesa and MenuetLibC sources in temporary strings."""
    mesa = 'contrib/sdk/sources/Mesa/mesa-10.6.0/src/getopt/'
    menuet = 'programs/develop/libraries/menuetlibc/'
    posix = menuet+'src/libc/posix/'
    for local, upstream in (
        ('include/getopt.h', mesa+'getopt.h'),
        ('getopt/getopt_long.c', mesa+'getopt_long.c'),
        ('include/fnmatch.h', menuet+'include/fnmatch.h'),
        ('menuetlibc/fnmatch.c', posix+'fnmatch/fnmatch.c'),
        ('menuetlibc/glob.c', posix+'glob/glob.c'),
        ('menuetlibc/globfree.c', posix+'glob/globfree.c'),
        ('menuetlibc/glob.h', menuet+'include/glob.h'),
        ('menuetlibc/COPYING.DJ', menuet+'src/libc/copying.dj')):
        if (args.source/upstream).exists():
            assert (app/local).read_bytes()==(args.source/upstream).read_bytes(), local

    # Injected runtime units do not depend on the user's -I or -nostdinc.
    def unit(*files):
        return re.sub(r'^#include [^\n]*', '', '\n'.join(
            (app/path).read_text() for path in files), flags=re.M)+'\n'

    types = '''typedef unsigned long size_t;
#define NULL ((void *)0)
size_t strlen(const char *);
int strcmp(const char *,const char *);
int strncmp(const char *,const char *,size_t);
char *strchr(const char *,int);
'''
    getopt = types + '''typedef struct K64File FILE;
extern FILE *stderr;
int fprintf(FILE *,const char *,...);
''' + unit('include/getopt.h', 'getopt/getopt_long.c', 'getopt/subopt.c')
    # K64 receives a command tail, without a process environment block.
    # The upstream '+' prefix still selects POSIX argument ordering.
    getopt = getopt.replace('(getenv("POSIXLY_CORRECT") != NULL)', '0')

    fn = types + 'int toupper(int);\n' + unit('include/fnmatch.h','menuetlibc/fnmatch.c')
    fn = fn.replace('/* Copyright (C) 1995 DJ Delorie, see COPYING.DJ for details */',
                    '/* Copyright (C) 1995 DJ Delorie. K64 adaptation for periods and escapes. See COPYING.DJ. */')
    # A star cannot match the empty prefix before a protected leading
    # period. Test at component boundaries, not again after every '*'.
    fn = fn.replace('fnmatch(const char *pattern, const char *string, int flags)',
                    'match_path(const char *pattern, const char *string, int flags, const char *start)').replace(
        'int\nmatch_path(', 'static int\nmatch_path(')
    fn = fn.replace('  for (;;)\n    switch',r'''  for (;;)
  {
    if ((flags & FNM_PERIOD) && *string == '.' &&
        (string == start || ((flags & FNM_PATHNAME) && isslash(string[-1]))) &&
        *pattern != '.' && !(*pattern == '\\' && !(flags & FNM_NOESCAPE) && pattern[1] == '.'))
      return FNM_NOMATCH;
    switch''').rstrip()[:-1]+'  }\n}\n'
    fn = fn.replace('if (fnmatch(pattern, string, flags) == 0)',
                    'if (match_path(pattern, string, flags, start) == 0)')
    fn += '''int fnmatch(const char *pattern,const char *string,int flags) {
  return match_path(pattern,string,flags,string);
}
'''
    fn = fn.replace('pattern[1] && strchr("*?[\\\\", pattern[1])',
                    '*pattern && strchr("*?[.\\\\", *pattern)')
    fn = fn.replace('toupper(', 'toupper((unsigned char)').replace(
        'int toupper((unsigned char)int);', 'int toupper(int);')
    # Preserve the upstream result list and comparator. Make the search
    # state local so an error callback may invoke glob() independently.
    original = unit('menuetlibc/glob.c')
    listing = original[:original.index('static Save *save_list;')]
    listing += '''/* K64 adaptation of the DJ Delorie result list. */
typedef struct {
  Save *head;
  size_t count;
  int flags;
  int (*error)(const char *,int);
  char path[PATH_MAX];
} GlobSearch;
'''
    collect = original[original.index('static int\nadd('):original.index('static int\nglob_dirs(')]
    listing += collect.replace('add(const char *path)', 'add(GlobSearch *s,const char *path)').replace(
        'save_list','s->head').replace('save_count','s->count')
    listing += original[original.index('static int\nstr_compare('):original.index('int\nglob(')]
    glob = types + '''void *malloc(size_t);
void *realloc(void *,size_t);
void free(void *);
void *memcpy(void *,const void *,size_t);
void *memset(void *,int,size_t);
char *strcpy(char *,const char *);
void qsort(void *,size_t,size_t,int (*)(const void *,const void *));
''' + unit(*('include/'+name for name in ('errno.h','time.h','sys/types.h','sys/dir.h',
          'sys/dirent.h','sys/stat.h','fnmatch.h','glob.h'))) + listing + unit('menuetlibc/walk.c')
    release = unit('menuetlibc/globfree.c').replace('  int i;', '''  /* K64: gl_pathc excludes gl_offs, and both are size_t. */
  size_t i;''').replace('gl_pathv[i]', 'gl_pathv[_pglob->gl_offs+i]')
    glob += release.replace('  free(_pglob->gl_pathv);', '''  free(_pglob->gl_pathv);
  _pglob->gl_pathv = NULL;
  _pglob->gl_pathc = 0;''')
    return {'getopt':getopt,'fnmatch':fn,'glob':glob}


def menuet_ftw():
    """Compile the original MenuetLibC walk with K64 stat and UTF-8 names."""
    original = app/'menuetlibc/ftw.c'
    menuet = args.source/'programs/develop/libraries/menuetlibc'
    for path, source in ((original, 'src/libc/dos/dir/ftw.c'), (app/'include/ftw.h', 'include/ftw.h')):
        if (menuet/source).exists():
            assert path.read_bytes() == (menuet/source).read_bytes(), path
    text = original.read_text().split('#ifdef  TEST')[0]
    # No include path is needed when KTCC loads a built-in runtime unit.
    headers = ['errno.h','time.h','sys/types.h','sys/dir.h','sys/dirent.h','sys/stat.h','ftw.h']
    prelude = 'typedef unsigned long size_t;\n' + '\n'.join(
        (app/'include'/h).read_text() for h in headers)
    prelude += """
#define FILENAME_MAX PATH_MAX
size_t strlen(const char *);
char *strcpy(char *,const char *);
int strcmp(const char *,const char *);
"""
    text = re.sub(r'^#include [^\n]*', '', prelude+text, flags=re.M)
    # K64 stores the UTF-8 name, without DJGPP's one-byte d_namlen.
    start = text.index('      char lastc')
    end = text.index('      /* Append found name', start)
    text = text[:start]+"""      size_t name_len = strlen(de->d_name);
      if (!strcmp(de->d_name, ".") || !strcmp(de->d_name, ".."))
        continue;

"""+text[end:]
    text = text.replace('int pathlen = strlen(path);', 'size_t pathlen = strlen(path);')
    start = text.index('      if (path[pathlen-1]')
    end = text.index("      path[pathlen] = '/'", start)
    text = text[:start]+text[end:]
    # Normalize the join once. For "/" the prefix becomes empty, and
    # every entry still gets exactly one leading slash.
    loop = text.index('  for (errno = 0;')
    text = text[:loop]+r'''  while (pathlen && (path[pathlen-1] == '/' || path[pathlen-1] == '\\'))
    --pathlen;

'''+text[loop:]
    text = text.replace('pathlen + de->d_namlen + 1 > FILENAME_MAX',
                        'pathlen + name_len + 1 >= FILENAME_MAX')
    # K64 directory descriptors do not enumerate DOS volume labels.
    text = text.replace('      else if (S_ISLABEL(stbuf.st_mode))\n        flag = FTW_VL;\n','')
    text = text.replace('  struct stat stbuf;', '  struct stat stbuf = {0};')
    text = text.replace('  int flag;\n  unsigned char pathbuf[FILENAME_MAX];\n  int dirattr;\n  int len;',
                        '  char pathbuf[FILENAME_MAX];\n  struct stat root;')
    start = text.index('  strcpy(pathbuf, dir);')
    end = text.index('      errno = e;', start)
    text = text[:start]+"""  if (strlen(dir) >= sizeof(pathbuf))
    {
      errno = ENAMETOOLONG;
      return -1;
    }
  strcpy(pathbuf, dir);
  if (stat(pathbuf, &root) < 0)
    return -1;
  if (!S_ISDIR(root.st_mode))
    {
      errno = ENOTDIR;
      return -1;
    }
  else
    {
      int func_result;
"""+text[end:]
    text = text.replace('(*func)(pathbuf, &stbuf, flag)', '(*func)(pathbuf, &root, FTW_D)')
    assert '_chmod(' not in text and 'de->d_namlen' not in text
    return text


def generate_core(d):
    # On QEMU TCG we observed a split x87 store writing past the
    # physical page in the Pascal frontend. Give these long doubles
    # addressable slots in the native Clang build and check the actual
    # frame layout below. The guest compiler sources are unchanged.
    for unit, declaration in (('strntold.c','long double value=0;'),
                              ('tccgen.c','long double f1, f2;')):
        path=d/unit
        text=path.read_text()
        assert text.count(declaration)==1
        path.write_text(text.replace(declaration,'volatile '+declaration))
    asm = compile_c(d/'main.c',args.clang,extra_flags=('-std=gnu11','-Dfile=kt_file','-Dload=kt_load','-Dstore=kt_store','-Dinc=kt_inc','-Dch=kt_ch','-fno-strict-aliasing','-fwrapv','-Wno-pointer-sign','-Wno-incompatible-pointer-types','-Wno-unused-function','-Wno-int-conversion','-Wno-format','-ferror-limit=0'))
    out = fasm_source(asm,'ktcc','tool_bss',initialized_data=True,literal_chunk=64)
    # RBP is 16-byte aligned in the native SysV frames. A ten-byte
    # access starting 1..9 bytes before a 16-byte boundary could split.
    for offset in re.findall(r'tbyte\[rbp - (\d+)\]',out):
        if 0<int(offset)%16<10:
            raise SystemExit(f'KTCC x87 slot can cross a page at rbp - {offset}')
    if args.check:
        if (app/'core.inc').read_text()!=out:
            raise SystemExit('core.inc differs from generated output. Check the Clang version.')
        print('PASS TinyCC native generator, header layout, multi-unit link and error handling')
    else:
        (app/'core.inc').write_text(out)


with tempfile.TemporaryDirectory(prefix='ktcc64-') as tmp:
    d = Path(tmp)
    fork=Path(os.environ.get('FASM2_DIR',root.parent/'fasm2')).resolve()
    fasmg=Path(os.environ.get('FASMG',fork/'build/fasm2-bootstrap/fasmg-macos-x64')).resolve()
    # Assemble the input-only 40h drawing bridge once, for all KTCC frontends.
    subprocess.run([fasmg,"-iInclude 'fasm2.inc'",app/'fasm/draw40.asm',d/'draw40.bin'],
                   env=dict(os.environ,INCLUDE=str(fork/'include')),cwd=d,check=True)
    draw_pre,draw_post=(d/'draw40.bin').read_bytes().split(struct.pack('<I',0x12345678))
    for f in src.iterdir():
        if f.suffix in ('.c','.h','.def'):
            # The freestanding layer supplies only the C interfaces used by
            # the compiler. Keep all local TCC headers and target definitions.
            s = f.read_text(encoding='latin1')
            s = re.sub(r'^\s*#\s*include\s*<[^>]+>', '', s, flags=re.M)
            s = s.replace('sscanf(TCC_VERSION, "%d.%d.%d", &a, &b, &c);','a = 0; b = 9; c = 26;')
            s=ktcc_asm.patch(f.name,s)
            if f.name=='i386-tok.h':
                s=ktcc_gpr.tokens(ktcc_simd.tokens(s))
            if f.name=='x86_64-asm.h':
                s=ktcc_gpr.instructions(ktcc_simd.instructions(s))
                # Native thread trampolines use SYSCALL directly.
                marker='DEF_ASM_OP0(ud2, 0x0f0b)'
                assert s.count(marker)==1
                fixed = {'syscall': 0x0f05, 'xgetbv': 0x0f01d0, 'rdtscp': 0x0f01f9,
                         'lfence': 0x0faee8, 'mfence': 0x0faef0, 'sfence': 0x0faef8,
                         'pause': 0xf390, 'vzeroupper': 0xc5f877}
                s=s.replace(marker,marker+''.join(f'\n     DEF_ASM_OP0({name}, {code:#x})'
                                                for name,code in fixed.items()))
            if f.name=='i386-asm.c':
                # In long mode ModRM 00/101 is RIP-relative. Symbolic operands
                # use PC32, numeric disp32 uses a no-base SIB. RIP points past
                # the entire instruction, including any trailing immediate.
                def patch_asm(old,new):
                    assert s.count(old)==1, old
                    return s.replace(old,new)
                # CPUID dispatch in Intel SNA reads XCR0 with XGETBV.
                # Fixed three-byte opcodes include their ModRM byte.
                s=patch_asm('static const uint16_t op0_codes[]', 'static const uint32_t op0_codes[]')
                s=patch_asm('            if (b & 0xff00) \n                g(b >> 8);',
                            '            if (nb_ops) tcc_error("unexpected assembly operands");\n'
                            '            if (b > 0xffff) {\n'
                            '                g(b >> 16);\n'
                            '            }\n'
                            '            if (b > 0xff)\n                g(b >> 8);')
                # A VT_LLOCAL slot contains the address of an indirect
                # operand, even for an 8/16/32-bit pointee. Reload that
                # address at pointer width before a memory access or store.
                s=patch_asm('                    load(op->reg, &sv);\n                } else if (i >= nb_outputs',
                            '                    sv.type.t = VT_PTR;\n'
                            '                    load(op->reg, &sv);\n                } else if (i >= nb_outputs')
                s=patch_asm('                        load(out_reg, &sv);',
                            '                        sv.type.t = VT_PTR;\n'
                            '                        load(out_reg, &sv);\n'
                            '                        sv.type = op->vt->type;')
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
                s=ktcc_gpr.encoder(ktcc_simd.encoder(s))
                s=ktcc_simd.constraints(s, (app/'asm-xmm.c').read_text())
            if f.name=='x86_64-gen.c':
                s=ktcc_simd.replace_once(s, '#define NB_ASM_REGS     8', '#define NB_ASM_REGS     32')
                s=s.replace('ft &= ~(VT_VOLATILE | VT_CONSTANT);',
                            'ft &= ~(VT_VOLATILE | VT_CONSTANT | VT_ATOMIC);')
                # Capture the actual end of the named arguments, including
                # any implicit structure-return pointer and stack padding.
                # Keep the original frame layout for __va_start.
                prolog=s.rindex('void gfunc_prolog(CType *func_type)')
                first=s.index('    if (func_type->ref->c == FUNC_ELLIPSIS) {',prolog)
                last=s.index('        /* save all register passing arguments */',first)
                s=s[:first]+'''    int va_gp = 0, va_fp = 0, va_stack = 0;
    func_var = func_type->ref->c == FUNC_ELLIPSIS;
    if (func_var) {
        loc -= 16;
        /* Fill these displacements after assigning named parameters.
           Keep offsets, as the code buffer can move during emission. */
        o(0xf045c7);
        va_gp = ind;
        gen_le32(0);
        o(0xf445c7);
        va_fp = ind;
        gen_le32(0);
        o(0xf845c7);
        va_stack = ind;
        gen_le32(0);

'''+s[last:]
                # Save both halves for va_arg(vector), including unnamed arguments.
                pos=s.index('            loc -= 16;',s.index('/* save all register passing arguments */',first))
                end=s.index('        for (i = 0; i < REGN; i++)',pos)
                s=s[:pos]+'''            loc -= 16;
            k64_store_vector(loc, 7 - i);
        }
'''+s[end:]
                pos=s.index('#ifdef CONFIG_TCC_BCHECK',first)
                s=s[:pos]+'''    if (func_var) {
        write32le(cur_text_section->data + va_gp, reg_param_index * 8);
        write32le(cur_text_section->data + va_fp, 48 + sse_param_index * 16);
        write32le(cur_text_section->data + va_stack, addr);
    }

'''+s[pos:]
                marker='static X86_64_Mode classify_x86_64_inner(CType *ty)'
                assert s.count(marker)==1
                s=s.replace(marker,(app/'packed-abi.c').read_text()+'\n'+marker)
                marker='        if (size > 16) {\n            mode = x86_64_mode_memory;'
                assert s.count(marker)==1
                s=s.replace(marker,marker.replace('size > 16',
                            'size > 16 || ((ty->t & VT_BTYPE) == VT_STRUCT && k64_unaligned(ty, 0))'))
                # Preserve the two independent INTEGER/SSE register banks
                # instead of merging every field into one record class.
                marker='  x86_64_mode_x87\n} X86_64_Mode;'
                assert s.count(marker)==1
                s=s.replace(marker,'''  x86_64_mode_x87,
  x86_64_mode_int_sse,
  x86_64_mode_sse_int,
  x86_64_mode_sseup
} X86_64_Mode;''')
                first=s.index('static X86_64_Mode classify_x86_64_inner(')
                last=s.index('static X86_64_Mode classify_x86_64_arg(',first)
                scalar=s[first:last]
                scalar=scalar[:scalar.index('    X86_64_Mode mode;')]+scalar[scalar.index('    switch (ty->t'):]
                scalar=scalar[:scalar.index('    case VT_STRUCT:')]+'    }\n'+scalar[scalar.index('    assert(0);'):]
                s=s[:first]+scalar+(app/'mixed-abi.c').read_text()+'\n'+s[last:]
                marker='''            mode = classify_x86_64_inner(ty);
            switch (mode) {'''
                assert s.count(marker)==1
                s=s.replace(marker,'''            mode = (ty->t & VT_BTYPE) == VT_STRUCT ?
                   k64_record_mode(ty) : classify_x86_64_inner(ty);
            switch (mode) {
            case x86_64_mode_sseup:
                *reg_count = 1;
                ret_t = VT_STRUCT;
                break;
            case x86_64_mode_sse_int:
            case x86_64_mode_int_sse:
                *reg_count = 2;
                ret_t = VT_STRUCT; /* handled by k64_mixed_result */
                break;
''')
                marker='    case x86_64_mode_sse: return __va_float_reg;'
                assert s.count(marker)==1
                s=s.replace(marker,marker+'''
    case x86_64_mode_int_sse: return 3;
    case x86_64_mode_sse_int: return 4;
    case x86_64_mode_sseup: return 5;''')
                first=s.rindex('void gfunc_call(int nb_args)')
                pos=s.rindex('/* Generate function call.',0,first)
                s=s[:pos]+(app/'call-abi.c').read_text()+'\n'+s[pos:]
                first=s.rindex('void gfunc_call(int nb_args)')
                begin=s.index('    int size, align, r, args_size',first)
                last=s.index('    /* XXX This should be superfluous.',begin)
                s=s[:begin]+'''    int size, align, r, args_size, i, reg_count;
    int nb_reg_args = 0, nb_sse_args = 0, sse_reg, gen_reg;
    int saved_sp = 0;
    args_size = k64_place_arguments(&nb_args, &nb_reg_args, &nb_sse_args, &saved_sp);
    gen_reg = nb_reg_args;
    sse_reg = nb_sse_args;

'''+s[last:]
                pos=s.index('        /* Alter stack entry type', first)
                s=s[:pos]+'''        if (mode == x86_64_mode_sseup) {
            k64_load_vector(--sse_reg);
            vtop--;
            continue;
        }
        if (k64_mixed(mode)) {
            k64_load_mixed(mode, arg_prepare_reg(--gen_reg), --sse_reg);
            vtop--;
            continue;
        }
'''+s[pos:]
                # A destination starting at XMM1 overlaps the low pair.
                move=s.index('                    /* movaps %xmm0, %xmmN */',first)
                mid=s.index('                    /* movaps %xmm1, %xmmN */',move)
                end=s.index('                }',mid)
                s=s[:move]+s[mid:end]+s[move:mid]+s[end:]
                pos=s.index('        case x86_64_mode_sse:',s.rindex('    /* define parameters */'))
                s=s[:pos]+'''        case x86_64_mode_sseup:
            if (sse_param_index < 8) {
                loc = (loc - 16) & -16;
                param_addr = loc;
                k64_store_vector(loc, sse_param_index++);
            } else {
                addr = (addr + align - 1) & -align;
                param_addr = addr;
                addr += size;
            }
            break;

        case x86_64_mode_int_sse:
        case x86_64_mode_sse_int:
            if (reg_param_index < REGN && sse_param_index < 8) {
                loc = (loc - 16) & -align;
                param_addr = loc;
                k64_store_mixed(mode, loc, arg_regs[reg_param_index++], sse_param_index++);
            } else {
                addr = (addr + align - 1) & -align;
                param_addr = addr;
                addr += size;
            }
            break;

'''+s[pos:]
                s=s.replace('    if (args_size)\n        gadd_sp(args_size);',
                            '    if (saved_sp)\n        gen_vla_sp_restore(saved_sp);\n'
                            '    else if (args_size)\n        gadd_sp(args_size);')
                s=s.replace('addr = (addr + align - 1) & -align;',
                            'addr = 16 + ((addr - 16 + align - 1) & -align);')
                s=s.replace('    /* We align to 16 bytes rather than align */\n'
                            '    /* and ~15, %rsp */\n    o(0xf0e48348);',
                            '    if (align > 16)\n        oad(0xe48148, -align);\n'
                            '    else\n        o(0xf0e48348); /* and ~15, %rsp */')
                # SSE-to-x87 promotion must spill a live ST(0) by its
                # register number. RC_ST0 is the register class mask.
                assert s.count('save_reg(RC_ST0);')==2
                s=s.replace('save_reg(RC_ST0);','save_reg(TREG_ST0);')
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
            if f.name=='libtcc.c':
                marker='        ch = file->buf_ptr[0];'
                assert s.count(marker)==1
                s=s.replace(marker,'        k64_preinclude();\n        ch = file->buf_ptr[0];')
                marker='    tcc_free(s1->deps_outfile);'
                assert s.count(marker)==1
                s=s.replace(marker,'''    tcc_free(s1->k64_headers);
    tcc_free(s1->k64_dep_kind);
    dynarray_reset(&s1->k64_targets, &s1->k64_target_count);
'''+marker)
                marker='    func_old_type.ref = sym_push(SYM_FIELD, &int_type, FUNC_CDECL, FUNC_OLD);'
                assert s.count(marker)==1
                s=s.replace(marker,marker+'''
    /* An implicit call is a forward declaration, not a definition. */
    func_old_type.ref->a.func_proto = 1;
    /* Some K&R compilers pass pointers through implicit return types.
       Keep the default C dialect and explicitly typed calls unchanged. */
    if (s1->implicit_long)
        func_old_type.ref->type.t = VT_LLONG | VT_LP64_LONG;
    k64_init_va_list();''')
                marker='static const FlagDef flag_defs[] = {'
                assert s.count(marker)==1
                s=s.replace(marker,marker+'\n    { offsetof(TCCState, implicit_long), 0, "implicit-long" },')
                marker='    define_push(TOK___TIME__, MACRO_OBJ, NULL, NULL);'
                assert s.count(marker)==1
                s=s.replace(marker,marker+'''
    /* A function-like builtin has the usual argument list, but a
       null replacement list, unlike an empty user-defined macro. */
    define_push(TOK_K64_HAS_BUILTIN, MACRO_FUNC, NULL,
                sym_push2(&define_stack, tok_alloc("x", 1)->tok | SYM_FIELD, 0, 0));''')
                marker='    tcc_define_symbol(s, "__x86_64__", NULL);'
                assert s.count(marker)==1
                s=s.replace(marker,marker+'\n    tcc_define_symbol(s, "__SSE__", "1");'
                                           '\n    tcc_define_symbol(s, "__SSE2__", "1");')
                orders=('RELAXED', 'CONSUME', 'ACQUIRE', 'RELEASE', 'ACQ_REL', 'SEQ_CST')
                s=s.replace(marker,marker+''.join(
                    f'\n    tcc_define_symbol(s, "__ATOMIC_{name}", "{i}");'
                    for i, name in enumerate(orders))+''.join(
                    f'\n    tcc_define_symbol(s, "__GCC_HAVE_SYNC_COMPARE_AND_SWAP_{width}", "1");'
                    for width in (1, 2, 4, 8)))
                s=s.replace('    size_type.t = VT_LLONG;',
                            '    size_type.t = VT_LLONG | VT_LP64_LONG;')
                # Even an empty section needs a header in the file. Keep
                # section counts bounded before growing the pointer array.
                marker='        sec->sh_num = s1->nb_sections;'
                assert s.count(marker)==1
                s=s.replace(marker,'''        if (s1->nb_sections >= KT_OBJECT_LIMIT / sizeof(Elf64_Shdr))
            tcc_error("too many ELF sections");
'''+marker)
            if f.name=='tccelf.c':
                # SHT_GROUP sh_info references the symbol table, just like
                # RELA records. Remap it when locals move ahead of globals.
                marker='        if (sr->sh_type == SHT_RELX && sr->link == s) {'
                pos=s.index(marker,s.index('static void sort_syms('))
                s=s[:pos]+"""        if (sr->sh_type == SHT_GROUP && sr->link == s)
            sr->sh_info = old_to_new_syms[sr->sh_info];
"""+s[pos:]
                # x86-64 instrumentation records use signed PC-relative
                # 64-bit offsets between data sections.
                pos=s.index('        case R_X86_64_64:',s.index('ST_FUNC void relocate_section('))
                s=s[:pos]+'''        case R_X86_64_SIZE32:
        case R_X86_64_SIZE64:
            /* Z + A. The final definition may have superseded an
               earlier tentative declaration during archive extraction. */
            val = sym->st_size + rel->r_addend;
            if (type == R_X86_64_SIZE64) {
                write64le(ptr, val);
            } else {
                if (val != (unsigned)val)
                    tcc_error("symbol size relocation exceeds 32 bits");
                write32le(ptr, val);
            }
            break;
        case R_X86_64_PC64:
            write64le(ptr, read64le(ptr) + val - addr);
            break;
'''+s[pos:]
                # K64APP01 lives above 4 GiB. A 32-bit absolute relocation
                # to a normal function cannot represent its address.
                start=s.index('        case R_X86_64_32S:',s.index('ST_FUNC void relocate_section('))
                pos=s.index('            write32le(ptr, read32le(ptr) + val);',start)
                s=s[:pos]+"""            if (type == R_X86_64_32 ? val != (unsigned)val :
                val != (addr_t)(int)val)
                tcc_error("absolute relocation exceeds 32 bits");
"""+s[pos:]
            if f.name=='tccasm.c':
                s=ktcc_simd.inline_operands(s)
                marker='    case TOK_ASMDIR_ascii:'
                assert s.count(marker)==1 and '    case TOK_ASMDIR_string:\n'+marker in s
                s=s.replace('    case TOK_ASMDIR_string:','''    case TOK_ASMDIR_incbin:
        {
            int offset = 0, count = -1;
            char *path;
            next();
            if (tok != TOK_STR || tokc.str.size < 2 ||
                strlen(tokc.str.data) != tokc.str.size - 1)
                expect("binary file name");
            path = tcc_strdup(tokc.str.data);
            next();
            if (tok == ',') {
                next();
                offset = asm_int_expr(s1);
                if (tok == ',') {
                    next();
                    count = asm_int_expr(s1);
                    if (count < 0)
                        tcc_error("negative .incbin count");
                }
            }
            k64_incbin(path, offset, count);
            tcc_free(path);
        }
        break;
    case TOK_ASMDIR_string:''')
                marker='    ret = tcc_assemble_internal(s1, do_preprocess);'
                assert s.count(marker)==1
                s=s.replace(marker,'    if (do_preprocess) k64_preinclude();\n    ret = tcc_assemble_internal(s1, do_preprocess);')
                # Parse inline assembly in a discarded GNU statement
                # expression, but leave its operands and registers alone.
                marker='    /* save all values in the memory */\n    save_regs(0);'
                assert s.count(marker)==1
                s=s.replace(marker,'''    if (nocode_wanted) {
        for (i = 0; i < nb_operands; ++i) {
            tcc_free(operands[i].constraint);
            vpop();
        }
        cstr_free(&astr);
        next();
        return;
    }
'''+marker)
                marker='    tcc_assemble_inline(tcc_state, astr1.data, astr1.size - 1);'
                assert s.count(marker)==1
                bridge='''    if (!strcmp(astr1.data, "int $0x40")) {
        /* Only translate calls with a known, input-only register ABI.
           Never execute a 32-bit OS interrupt in the 64-bit guest. */
        static const unsigned char pre[] = {PRE_BYTES}, post[] = {POST_BYTES};
        unsigned mask = 0;
        int service = -1, operation = 0;
        for (i = 0; i < nb_operands; ++i) {
            ASMOperand *op = operands + i;
            if (op->reg < 0 || op->reg > 7 || op->is_memory ||
                op->constraint[0] != "acdb--SD"[op->reg] || op->constraint[1])
                tcc_error("invalid int 0x40 register");
            mask |= 1u << op->reg;
            if (op->reg == 0 && op->vt->r == VT_CONST)
                service = op->vt->c.i;
        }
        /* A/B/C/D for pixel, rectangle and line. Text adds SI and
           optionally DI, defaulting to a zero background. */
        if (!nb_outputs && mask == 15 && nb_operands == 4) {
            if (service == 1) operation = 156;
            if (service == 13) operation = 157;
            if (service == 38) operation = 158;
        }
        if (!nb_outputs && service == 4 &&
            ((mask == 79 && nb_operands == 5) || (mask == 207 && nb_operands == 6)))
            operation = 159;
        if (!operation)
            tcc_error("unsupported int 0x40 service or operands");
        for (i = 0; i < sizeof(pre); ++i) g(pre[i]);
        gen_le32(operation);
        if (!(mask & 128)) {
            g(0x45); g(0x31); g(0xc9); /* xor r9d,r9d */
        }
        for (i = 0; i < sizeof(post); ++i) g(post[i]);
'''
                bridge=bridge.replace('PRE_BYTES',','.join(map(str,draw_pre))).replace(
                    'POST_BYTES',','.join(map(str,draw_post)))
                s=s.replace(marker,bridge+'''    } else {
        tcc_assemble_inline(tcc_state, astr1.data, astr1.size - 1);
    }''')
                # Share the same operand checks and fasm2 bytes with the
                # original driver without rewriting its upstream tccasm.c.
                draw=app/'tinycc/k64/draw.h'
                body='''/* Generated by tools/gen-ktcc.py from fasm/draw40.asm. */
static void native_drawing(ASMOperand *operands, int nb_operands, int nb_outputs, CString astr1)
{
    int i;
'''+bridge+'''        /* The original assembler still consumes the buffer and owns it. */
        memset(astr1.data, ' ', astr1.size-1);
    }
}
'''
                if args.check:
                    if draw.read_text()!=body:
                        raise SystemExit('TinyCC drawing bridge differs from generated output')
                else:
                    draw.write_text(body)
            if f.name=='tccpp.c':
                s=ktcc_wchar.literals(s)
                marker='            file->include_next_index = i + 1;'
                assert s.count(marker)==1
                s=s.replace(marker,marker+'''
            /* Search slots 0 and 1 are absolute and relative includes.
               A quoted include within a system header inherits its status. */
            file->k64_system = i >= 2 + s1->nb_include_paths ||
                               file->prev->k64_system;
            k64_record_header(s1, file->k64_system);''')
                marker='    preprocess_init(s1);\n    ch = file->buf_ptr[0];'
                assert s.count(marker)==1
                s=s.replace(marker,'    preprocess_init(s1);\n    k64_preinclude();\n    ch = file->buf_ptr[0];')
                # As for __LINE__, a special macro has no stored body.
                marker='if (s && !macro_is_equal(s->d, str->str))'
                assert s.count(marker)==1
                s=s.replace(marker,'if (s && (!s->d || !macro_is_equal(s->d, str->str)))')
                marker='/* do macro substitution of current token with macro'
                assert s.count(marker)==1
                s=s.replace(marker,'''/* The generated __builtin_, __atomic_ and __sync_ token block
   contains only implemented operations. Do not claim arbitrary
   names by prefix or report C keywords. */
static int k64_has_builtin(int id)
{
    return (id >= TOK_builtin_types_compatible_p && id <= TOK_builtin_expect) ||
           id == TOK_builtin_choose_expr ||
           (id >= TOK_K64_ALLOCA && id <= TOK_K64_ALLOCA_MAX) ||
           (id >= TOK_builtin_bswap16 && id <= TOK_builtin_va_arg_types);
}

'''+marker)
                marker='            /* now subst each arg */'
                assert s.count(marker)==1
                s=s.replace(marker,'''            /* Query the unexpanded identifier. A wrapper macro can
               expand its own arguments before it calls this builtin. */
            if (s->v == TOK_K64_HAS_BUILTIN && !s->d) {
                int *p = args->d;
                if (*p == TOK_NOSUBST)
                    ++p;
                if (*p < TOK_IDENT || p[1])
                    tcc_error("__has_builtin requires a single identifier");
                cstrval = k64_has_builtin(*p) ? "1" : "0";
                tok_str_free(args->d);
                sym_free(args);
                t1 = TOK_PPNUM;
                goto add_cstr1;
            }

'''+marker)
                # The backend uses the same 64-bit registers for long and
                # long long. Keep their different C ranks through token
                # buffering, including inline functions and macro expansion.
                assert s.count('    case TOK_CLLONG:')==4
                s=s.replace('    case TOK_CLLONG:',
                            '    case TOK_CLONG:\n    case TOK_CULONG:\n    case TOK_CLLONG:')
                marker='        if (tok == TOK_CINT || tok == TOK_CUINT)'
                assert s.count(marker)==1
                s=s.replace(marker,'''        if (lcount < 2) {
            if (tok == TOK_CLLONG) tok = TOK_CLONG;
            if (tok == TOK_CULLONG) tok = TOK_CULONG;
        }
'''+marker)
                # A redefinition leaves the shadowed symbol on the stack.
                # Dump only the active entry when listing the environment.
                s=s.replace('        define_print(top->v);',
                            '        if (define_find(top->v) == top)\n            define_print(top->v);')
                # Macro replacement tokens and identifiers can exceed the
                # fixed diagnostic buffer used by the guest fprintf.
                s=s.replace('fprintf(pr,"%s", get_tok_str(t, &cval));',
                            'fputs(get_tok_str(t, &cval), pr);')
                s=s.replace('fprintf(pr,"%s", get_tok_str(a->v & ~SYM_FIELD, NULL));',
                            'fputs(get_tok_str(a->v & ~SYM_FIELD, NULL), pr);')
                s=s.replace('fprintf(pr, "// #define %s", get_tok_str(v, NULL));',
                            'fputs("// #define ", pr);\n    fputs(get_tok_str(v, NULL), pr);')
                s=s.replace('fprintf(pr, "// #undef %s\\n", get_tok_str(s->v, NULL));',
                            'fputs("// #undef ", pr);\n    fputs(get_tok_str(s->v, NULL), pr);\n    fputs("\\n", pr);')
                first=s.index('/* we use 64 bit numbers */')
                last=s.index('/* parse number in null terminated string',first)
                s=s[:first]+(app/'binary-float.c').read_text()+'\n'+s[last:]
                s=s.replace('unsigned int bn[BN_SIZE];','BinaryLiteral bn={0};')
                s=s.replace('            bn_zero(bn);\n','')
                s=s.replace('bn_lshift(bn, shift, t);','binary_digit(&bn, shift, t);')
                s=s.replace("exp_val = exp_val * 10 + ch - '0';",
                            "if (exp_val < 100000) exp_val = exp_val * 10 + ch - '0';")
                first=s.index('            /* now we can generate the number */')
                last=s.index('            /* decimal floats */',first)
                s=s[:first]+'''            t = toup(ch);
            long double value = binary_value(&bn, exp_val - frac_bits, t);
            if (t == 'F') {
                ch = *p++;
                tok = TOK_CFLOAT;
                tokc.f = (float)value;
            } else if (t == 'L') {
                ch = *p++;
                tok = TOK_CLDOUBLE;
                tokc.ld = value;
            } else {
                tok = TOK_CDOUBLE;
                tokc.d = (double)value;
            }
        } else {
'''+s[last:]
            if f.name=='tcc.h':
                marker='    int old_struct_init_code;'
                assert s.count(marker)==1
                s=s.replace(marker,'    int implicit_long; /* legacy untyped declarations */\n'+marker)
                marker='    char *deps_outfile; /* option -MF */'
                assert s.count(marker)==1
                s=s.replace(marker,marker+'''
    char *k64_headers; /* ordered -include directives */
    int k64_headers_len, k64_headers_cap, k64_use_headers;
    int k64_user_deps, k64_phony;
    unsigned char *k64_dep_kind;
    int k64_dep_capacity;
    char **k64_targets;
    int k64_target_count;''')
                marker='    int include_next_index; /* next search path */'
                assert s.count(marker)==1
                s=s.replace(marker,marker+'\n    int k64_system; /* inherited system include */')
                # This frontend has no TLS backend. Dedicate its unused
                # qualifier bit below the bit-field position instead.
                s=s.replace('#define VT_TLS     0x00040000  /* thread-local storage */',
                            '#define VT_ATOMIC  0x00040000  /* scalar atomic qualifier */')
                # Use the spare bits in Attribute for byte alignments up
                # to a page, keeping the attribute word at 32 bits.
                s=s.replace('aligned       : 5, /* alignement (0..16) */',
                            'aligned       : 13, /* bytes, 0..4096 */')
                s=s.replace('visibility    : 2,\n        fill          : 8; // 8 bits left to fit well in union below',
                            'visibility    : 2;')
                s=s.replace('    CValue c;              /* constant',
                            '    int object_align;      /* explicit alignment of an lvalue */\n'
                            '    CValue c;              /* constant')
                s=s.replace('    int alias_target;    /* token */',
                            '    unsigned c_alignment:13, alignas_seen:1, register_object:1, realign:1;\n'
                            '    int alias_target;    /* token */')
                s=s.replace('    struct Sym *prev; /* prev symbol in stack */',
                            '    union {\n'
                            '        struct { unsigned object_align:13, strict_align:1, initialized:1, is_vector:1; };\n'
                            '        unsigned long asm_size; /* assembly labels only */\n'
                            '    };\n'
                            '    struct Sym *prev; /* prev symbol in stack */')
                marker='typedef struct Sym {\n    int v;    /* symbol token */\n    int asm_label;    /* associated asm label */'
                assert s.count(marker)==1
                s=s.replace(marker,marker.rsplit('\n',1)[0]+'''
    union {
        int asm_label;     /* associated asm label */
        int packed_offset; /* temporary alternative for a struct field */
    };''')
                s=s.replace('#define VT_STRUCT_SHIFT 19',
                            '#define VT_LP64_LONG ((int)0x80000000) /* above bitfield width */\n'
                            '#define VT_STRUCT_SHIFT 19')
                s=s.replace('#define TOK_LINENUM 0xc0',
                            '#define TOK_CLONG   0xcd\n#define TOK_CULONG  0xce\n'
                            '#define TOK_LINENUM 0xc0')
                # A function identifier does not use Sym.next. Its argument
                # list resides in the distinct function type (type.ref).
                for marker,addition in (
                    ('/* GNUC attribute definition */',
                     '\ntypedef struct { unsigned init, fini; } CallbackAttributes;'),
                    ('typedef struct AttributeDef {','\n    CallbackAttributes callbacks;'),
                    ('long jnext; /* next jump label */',
                     '\n        CallbackAttributes callbacks; /* function identifier */')):
                    assert s.count(marker)==1
                    s=s.replace(marker,marker+addition)
            if f.name=='tcctok.h':
                marker=' DEF_ASMDIR(ascii)'
                assert s.count(marker)==1
                s=s.replace(marker,marker+'\n DEF_ASMDIR(incbin)')
                marker='''#ifdef TCC_TARGET_PE
     DEF(TOK_builtin_va_start, "__builtin_va_start")
#else'''
                assert s.count(marker)==1
                s=s.replace(marker,'''     DEF(TOK_builtin_va_start, "__builtin_va_start")
#ifndef TCC_TARGET_PE''')
                marker='     DEF(TOK_builtin_expect, "__builtin_expect")'
                assert s.count(marker)==1
                s=s.replace(marker,marker+'''
     DEF(TOK_K64_HAS_BUILTIN, "__has_builtin")
     DEF(TOK_K64_VA_LIST, "__builtin_va_list")
     DEF(TOK_K64_GENERIC, "_Generic")
     DEF(TOK_K64_COMPLEX, "_Complex")
     DEF(TOK_builtin_choose_expr, "__builtin_choose_expr")
     DEF(TOK_K64_STATIC_ASSERT, "_Static_assert")
     DEF(TOK_K64_ALLOCA, "__builtin_alloca")
     DEF(TOK_K64_ALLOCA_ALIGN, "__builtin_alloca_with_align")
     DEF(TOK_K64_ALLOCA_MAX, "__builtin_alloca_with_align_and_max")
     DEF(TOK_K64_ATOMIC, "_Atomic")
     DEF(TOK_K64_ALIGNAS, "_Alignas")
     DEF(TOK_K64_ALIGNOF, "_Alignof")'''+''.join(
                    f'\n     DEF(TOK_builtin_{name}, "__builtin_{name}")'
                    for name, _, _ in bit_builtins+overflow_builtins)+''.join(
                    f'\n     DEF(TOK_k64_{name}, "__{name}")' for name in atomic_builtins)+''.join(
                    f'\n     DEF(TOK_builtin_{name}, "__builtin_{name}")'
                    for name in (*fp_builtins, *memory_builtins, *cpu_builtins, *hint_builtins,
                                 *control_builtins, *va_builtins)))
            if f.name=='tccgen.c':
                marker='if (l == VT_LOCAL || tok < TOK_DEFINE)\n                break;\n            btype.t = VT_INT;'
                assert s.count(marker)==1
                s=s.replace(marker,marker.replace('= VT_INT;', '= tcc_state->implicit_long ? (VT_LLONG | VT_LP64_LONG) : VT_INT;'))
                # Keep the C implementation in both the native compiler
                # and the self-hosted source. A prototype records metadata
                # only. Only its definition owns a relocation.
                def insert_gen(marker, before='', after=''):
                    assert s.count(marker)==1, marker
                    return s.replace(marker,before+marker+after)
                s=insert_gen('            /* symbol + constant case */',after='''
            /* Addressing modes and LEA only accept signed disp32. Keep
               full ELF64 addends for static initializers, but compute a
               larger runtime sum in registers before load/store. */
            uint64_t displacement = vtop[-1].c.i + (op == '-' ? -l2 : l2);
            if (!const_wanted && !nocode_wanted &&
                displacement != (uint64_t)(int64_t)(int)displacement)
                goto general_case;''')
                s=insert_gen('ST_FUNC void gen_op(int op)\n{',
                             before=(app/'vector.c').read_text()+'\n',after='''
    if (k64_vector(&vtop[-1].type) || k64_vector(&vtop->type)) {
        k64_vector_binary(op);
        return;
    }''')
                s=insert_gen('static void gen_cast(CType *type)\n{',after='''
    if ((type->t & VT_BTYPE) != VT_VOID && k64_vector(type) != k64_vector(&vtop->type))
        tcc_error("invalid vector cast");''')
                s=insert_gen('        return (type1->ref == type2->ref);',before='''
        if (k64_vector(type1) && k64_vector(type2)) {
            CType *a = k64_element(type1), *b = k64_element(type2);
            return !((a->t ^ b->t) & VT_LP64_LONG) && is_compatible_types(a, b);
        }
''')
                marker="        } else if (tok == '[') {\n            next();\n            gexpr();"
                assert s.count(marker)==1
                s=s.replace(marker,marker.replace('            next();','''            if (k64_vector(&vtop->type)) {
                CType element = *k64_element(&vtop->type);
                element.t |= vtop->type.t & (VT_CONSTANT | VT_VOLATILE);
                gaddrof();
                mk_pointer(&element);
                vtop->type = element;
            }
            next();'''))
                s=insert_gen('ST_FUNC void unary(void)\n{',before='''
static void k64_mixed_result(CType *type, int returning);
static void k64_mixed_va(CType *type, int gp_offset, int align);

''')
                s=insert_gen('            /* return value */\n            for (r = ret.r',before='''
            if (ret_nregs && (ret.type.t & VT_BTYPE) == VT_STRUCT) {
                k64_mixed_result(&s->type, 0);
                continue;
            }
''')
                s=insert_gen('                } else {\n                    /* returning structure packed into registers */',
                             before='''                } else if ((ret_type.t & VT_BTYPE) == VT_STRUCT) {
                    k64_mixed_result(&func_vt, 1);
''')
                s=insert_gen('/* enum/struct/union declaration.',
                             before='static void k64_static_assert(void);\n\n')
                s=insert_gen('                parse_btype(&btype, &ad1);',before='''                if (tok == TOK_K64_STATIC_ASSERT) {
                    k64_static_assert();
                    continue;
                }
''')
                s=insert_gen('        if (!parse_btype(&btype, &ad)) {\n            if (is_for_loop_init)',
                             before='''        if (tok == TOK_K64_STATIC_ASSERT && !is_for_loop_init) {
            k64_static_assert();
            continue;
        }
''')
                # Preserve the legacy ABI compatibility checks on existing
                # declarations while exposing the actual rank to selectors.
                s=insert_gen('    t2 = type2->t & VT_TYPE;', after='''
    t1 &= ~VT_LP64_LONG;
    t2 &= ~VT_LP64_LONG;''')
                marker='        t = (t & ~VT_BTYPE) | VT_LLONG;\n#endif\n    type->t = t;'
                assert s.count(marker)==1
                s=s.replace(marker,marker.replace('VT_LLONG;', 'VT_LLONG | VT_LP64_LONG;'))
                s=insert_gen('    case TOK_CLLONG:',before='''    case TOK_CLONG:
    case TOK_CULONG:
        vpush_tokc(VT_LLONG | VT_LP64_LONG | (tok == TOK_CULONG ? VT_UNSIGNED : 0));
        next();
        break;
''')
                s=insert_gen('        t = bt1 == VT_LLONG ? VT_LLONG : VT_INT;\n',
                             after='        if (bt1 == VT_LLONG) t |= t1 & VT_LP64_LONG;\n')
                s=s.replace('if ((t1 & (VT_BTYPE | VT_UNSIGNED)) == (t | VT_UNSIGNED))',
                            'if ((t1 & (VT_BTYPE | VT_UNSIGNED)) == ((t & VT_BTYPE) | VT_UNSIGNED))')
                for indent, target in ((' '*8, 't'), (' '*16, 'type.t')):
                    s=insert_gen(indent+'/* cast to biggest op */\n'+indent+target+' = VT_LLONG;',
                        after=f'''
{indent}if ((bt1 != VT_LLONG || (t1 & VT_LP64_LONG)) &&
{indent}    (bt2 != VT_LLONG || (t2 & VT_LP64_LONG)))
{indent}    {target} |= VT_LP64_LONG;''')
                s=insert_gen('            gen_op(TOK_PDIV);',
                             after='\n            vtop->type.t |= VT_LP64_LONG;')
                s=insert_gen('    case TOK_builtin_expect:',before='''    case TOK_K64_GENERIC:
        k64_generic();
        break;
    case TOK_builtin_choose_expr:
        k64_choose_expr();
        break;
    case TOK_K64_ALIGNOF:
        k64_alignof();
        break;
    case TOK_K64_ALLOCA: k64_stackalloc(0); break;
    case TOK_K64_ALLOCA_ALIGN: k64_stackalloc(1); break;
    case TOK_K64_ALLOCA_MAX: k64_stackalloc(2); break;
''')
                begin = s.index('    case TOK_builtin_types_compatible_p:')
                end = s.index('    case TOK_builtin_constant_p:', begin)
                s = s[:begin]+'''    case TOK_builtin_types_compatible_p:
        k64_compatible_types();
        break;
'''+s[end:]
                # An unevaluated expression can still have a nonconstant
                # left or right operand. Never retain the other operand's
                # VT_CONST marker or emit branches for a discarded arm.
                for call, indent in (('gen_opi(op);', ' '*12), ('gen_opf(op);', ' '*8)):
                    s=insert_gen(call+'\n'+indent+'} else {\n'+indent+'    vtop--;',
                                 after='\n'+indent+'    vtop->r = VT_LOCAL;')
                for inv, expr in ((1,'expr_land'), (0,'expr_lor')):
                    s=insert_gen('''        } else {
            int t = 0;
            save_regs(1);
            for(;;) {
                t = gvtst('''+str(inv)+', t);', before=f'''        }} else if (nocode_wanted) {{
            vpop();
            next();
            {expr}();
            vpop();
            vseti(VT_LOCAL, 0);
''')
                s=s.replace('            if (vtop != vstack) {\n                /* needed to avoid',
                            '            if (!nocode_wanted && vtop != vstack) {\n                /* needed to avoid')
                s=s.replace("            if (tok == ':' && gnu_ext) {\n                gv_dup();",
                            """            if (nocode_wanted) {
                tt = 0;
                if (tok != ':' || !gnu_ext) {
                    vpop();
                    gexpr();
                }
            } else if (tok == ':' && gnu_ext) {
                gv_dup();""")
                s=s.replace('            u = gjmp(0);\n            gsym(tt);\n            expr_cond();',
                            '            u = nocode_wanted ? 0 : gjmp(0);\n            gsym(tt);\n            expr_cond();')
                s=insert_gen('            /* now we convert second operand */', before='''
            if (nocode_wanted) {
                vtop->type = type;
                vtop->r = VT_LOCAL | (islv ? VT_LVAL : 0);
                vtop->r2 = VT_CONST;
                return;
            }
''')
                # An unselected reference must not pull a static inline
                # body (and possibly an otherwise undefined symbol) in.
                s=s.replace('if (!s->c)\n                put_extern_sym(s, text_section, 0, 0);',
                            'if (!s->c && nocode_wanted != K64_DISCARDED)\n                put_extern_sym(s, text_section, 0, 0);')
                # GNU statement expressions can contain control flow.
                # In particular a return in a discarded block must not
                # enter the containing function's return jump chain.
                s=insert_gen('ST_FUNC int gvtst(int inv, int t)\n{',after='''
    if (nocode_wanted) {
        vpop();
        return t;
    }''')
                s=insert_gen('            gen_assign_cast(&func_vt);',after='''
            if (nocode_wanted) {
                vpop();
                skip(';');
                return;
            }''')
                s=s.replace('        rsym = gjmp(rsym); /* jmp */',
                            '        if (!nocode_wanted) rsym = gjmp(rsym);')
                s=s.replace('            ggoto();','            if (nocode_wanted) vpop(); else ggoto();')
                end=s.index('                gjmp_addr(s->jnext);')+len('                gjmp_addr(s->jnext);')
                begin=s.rindex('            vla_sp_restore_root();',0,end)
                s=s[:begin]+'            if (!nocode_wanted) {\n'+''.join(
                    '    '+line+'\n' for line in s[begin:end].splitlines())+'            }'+s[end:]
                s=insert_gen('static void init_putz(CType *t, Section *sec, unsigned long c, int size)\n{',
                             after='\n    if (nocode_wanted) return;')
                s=insert_gen("""ST_FUNC void gexpr(void)
{
    while (1) {
        expr_eq();
        if (tok != ',')
            break;""",after='''
        if (const_wanted)
            k64_note_effect();''')
                # newlib tgmath.h tests whether (typeof(x))1.5 == 1.
                s=insert_gen('            /* XXX: also handles tests ? */', before='''
        case TOK_EQ: case TOK_NE: case TOK_LT: case TOK_GT: case TOK_LE: case TOK_GE:
            v1->c.i = op == TOK_EQ ? f1 == f2 : op == TOK_NE ? f1 != f2 :
                      op == TOK_LT ? f1 < f2 : op == TOK_GT ? f1 > f2 :
                      op == TOK_LE ? f1 <= f2 : f1 >= f2;
            vtop--;
            return;
''')
                # An ignored operand of an overflow predicate can still
                # contain a call or store, even inside a comma expression.
                s=insert_gen('/* store vtop in lvalue pushed on stack */',
                             before=(app/'expression-effects.c').read_text()+'\n')
                s=insert_gen('    ft = vtop[-1].type.t;', before='    k64_note_effect();\n')
                s=insert_gen('                vtop -= (nb_args + 1);',
                             before='                k64_note_effect();\n')
                # stackalloc.c reconciles VLA scope exits with function-
                # lifetime allocations. Keep the upstream declaration.
                marker='''static void vla_sp_restore(void) {
    if (vlas_in_scope) {
        gen_vla_sp_restore(vla_sp_loc);
    }
}
'''
                assert s.count(marker)==1
                s=s.replace(marker,'')
                s=insert_gen('ST_FUNC void unary(void)\n{',
                             before=''.join((app/name).read_text()+'\n'
                                            for name in ('builtins.c', 'overflow.c', 'generic.c',
                                                         'atomic.c', 'stackalloc.c', 'fp-builtins.c',
                                                         'memory-builtins.c', 'cpu-builtins.c', 'hints.c',
                                                         'varargs.c')))
                s=insert_gen('    case TOK_builtin_va_arg_types:', before=''.join(
                    f'    case TOK_builtin_{name}:\n' for name in ('va_start', *va_builtins))+
                    '        k64_va_builtin(tok);\n        break;\n')
                s=insert_gen('    case TOK_builtin_expect:', before=''.join(
                    f'    case TOK_builtin_{name}:\n' for name in cpu_builtins)+
                    '        k64_cpu_builtin(tok);\n        break;\n')
                # Only anonymous narrow string literals are immutable.
                # A named array or a compound literal can be written later.
                s=insert_gen('        decl_initializer_alloc(&type, &ad, VT_CONST, 2, 0, 0);',
                             after='''
        if ((t & VT_BTYPE) == VT_BYTE)
            vtop->sym->r |= K64_LITERAL;''')
                s=insert_gen('    case TOK_builtin_expect:', before=''.join(
                    f'    case TOK_builtin_{name}:\n' for name in memory_builtins)+
                    '        k64_memory_builtin(tok);\n        break;\n')
                s=insert_gen('    case TOK_builtin_expect:', before=''.join(
                    f'    case TOK_builtin_{name}: {call}; break;\n'
                    for name, call in fp_builtins.items()))
                begin = s.index("            /* In IEEE negate(x)")
                end = s.index("\t} else\n\t    vpushi(0);", begin)
                s=s[:begin]+'''            k64_fp_negate(t);
            break;
'''+s[end:]
                s=insert_gen('    case TOK_builtin_expect:',before=''.join(
                    f'    case TOK_builtin_{name}: k64_bit_builtin(K64_{op}, {width}); break;\n'
                    for name, op, width in bit_builtins))
                s=insert_gen('    case TOK_builtin_expect:',before=''.join(
                    f'    case TOK_builtin_{name}: k64_overflow(K64_{op}, {kind}); break;\n'
                    for name, op, kind in overflow_builtins))
                s=insert_gen('    case TOK_builtin_expect:',before=''.join(
                    f'    case TOK_k64_{name}: k64_atomic(K64_A_{op}, '
                    f'{3 if name in generic_atomics else 2 if name.startswith("c11_") else int(name.startswith("atomic_"))}, {int(name.endswith("_fetch"))}); break;\n'
                    for name, op in atomic_builtins.items()))
                s=insert_gen('    case TOK_builtin_expect:', before=''.join(
                    f'    case TOK_builtin_{name}:\n' for name in control_builtins)+
                    '        k64_control_builtin(tok);\n        break;\n')
                # Replace the old no-op __builtin_expect. Its dedicated
                # logical expression parser has no other callers.
                begin = s.index('    case TOK_builtin_expect:')
                end = s.index('    case TOK_builtin_types_compatible_p:', begin)
                s = s[:begin] + ''.join(f'    case TOK_builtin_{name}:\n'
                                         for name in ('expect', *hint_builtins)) + (
                    '        k64_hint_builtin(tok);\n        break;\n') + s[end:]
                s = s.replace('static void expr_lor_const(void);\n', '')
                begin = s.index('/* XXX: fix this mess */\nstatic void expr_land_const(')
                end = s.index('static void expr_land(void)\n{', begin)
                s = s[:begin] + s[end:]
                s=insert_gen('/* Parse GNUC __attribute__ extension.',
                             before=(app/'callbacks.c').read_text()+'\n'+
                                    (app/'modes.c').read_text()+'\n')
                # Process mode only after the complete scalar declarator,
                # including its suffix. The recursive parser uses a
                # placeholder type while resolving parentheses.
                begin=s.index('        case TOK_MODE:')
                end=s.index('        case TOK_DLLEXPORT:', begin)
                s=s[:begin]+'''        case TOK_MODE:
            k64_parse_mode(ad);
            break;
'''+s[end:]
                begin=s.index('            if (ad->a.mode) {')
                end=s.index('            break;', begin)
                s=s[:begin]+s[end:]
                marker='static void type_decl(CType *type, AttributeDef *ad, int *v, int td)\n{\n    Sym *s;'
                assert s.count(marker)==1
                s=s.replace(marker,marker.replace('type_decl','k64_decl_body'))
                s=s.replace('        type_decl(&type1, ad, v, td);',
                            '        k64_decl_body(&type1, ad, v, td);')
                s=insert_gen('                /* parse one last attribute list, after asm label */',
                             after='\n                unsigned inherited_mode = ad.a.mode;')
                s=insert_gen('                parse_attribute(&ad);', after='''
                k64_apply_mode(&type, ad.a.mode);
                ad.a.mode = inherited_mode;''')
                s=insert_gen('            if (tcc_state->warn_unsupported)',
                             before='''            if (!strcmp(get_tok_str(t, NULL), "vector_size") ||
                !strcmp(get_tok_str(t, NULL), "__vector_size__")) {
                k64_parse_vector(ad);
                break;
            }
            if (!strcmp(get_tok_str(t, NULL), "mode")) {
                k64_parse_mode(ad);
                break;
            }
            if (k64_callback_attribute(ad, t)) break;
''')
                s=insert_gen('    if (!type1.t)', before='''    if ((td & TYPE_ABSTRACT) && k64_has_callbacks(ad->callbacks))
        tcc_error("callback attribute requires a function declaration");
''')
                s=insert_gen('        while (1) { /* iterate thru each declaration */',
                             before='        CallbackAttributes common_callbacks = ad.callbacks;\n',
                             after='\n            ad.callbacks = common_callbacks;')
                s=insert_gen('            if (ad.a.weak)', before='''            if (k64_has_callbacks(ad.callbacks))
                k64_check_callback(&type, l, &ad);
''')
                s=insert_gen('                        sym->asm_label = ad.asm_label;', after='''
                        if (k64_has_callbacks(ad.callbacks))
                            k64_merge_callbacks(sym, &ad);''')
                s=insert_gen('                /* static inline functions are just recorded', before='''                k64_merge_callbacks(sym, &ad);
                if (k64_has_callbacks(sym->callbacks)) {
                    k64_check_callback(&type, l, &ad);
                    /* The array takes the address even if user code never
                       references this static inline function. */
                    type.t &= ~VT_INLINE;
                    sym->type.t &= ~VT_INLINE;
                }
''')
                s=insert_gen('                    gen_function(sym);', after='''
                    k64_emit_callback(sym, sym->callbacks.init, SHT_INIT_ARRAY);
                    k64_emit_callback(sym, sym->callbacks.fini, SHT_FINI_ARRAY);''')
                # The old alias path indexes a native symbol table as
                # Elf32_Sym. Keep tokens until all local definitions exist.
                s=insert_gen('/* \'l\' is VT_LOCAL or VT_CONST to define default storage type */',
                             before=(app/'aliases.c').read_text()+'\n')
                s=insert_gen('    int v, has_init, r;',after='\n    K64Aliases aliases = {0};')
                s=insert_gen('            ad->alias_target = /* save string as token, for later */',
                             before='''            if (ad->alias_target || tokc.str.size < 2 ||
                strlen(tokc.str.data) != tokc.str.size - 1)
                tcc_error("invalid alias target");
''')
                s=insert_gen('        CallbackAttributes common_callbacks = ad.callbacks;',
                             after='\n        int common_alias = ad.alias_target, common_weak = ad.a.weak;')
                s=insert_gen('            ad.callbacks = common_callbacks;',after='''
            ad.alias_target = common_alias;
            ad.a.weak = common_weak;''')
                s=insert_gen('            if (ad.a.weak)',before='''            if (ad.alias_target && (l != VT_CONST || (type.t & VT_TYPEDEF) ||
                ((type.t & VT_BTYPE) != VT_FUNC && !(type.t & VT_EXTERN)) ||
                tok == '=' || tok == '{' || ad.section))
                tcc_error("invalid alias declaration");
''')
                s=s.replace('            if (ad.a.weak)', '            if (ad.a.weak && !ad.alias_target)')
                first=s.index('                        if (ad.alias_target) {')
                last=s.index('\n                        }',first)+len('\n                        }')
                assert 'Elf32_Sym' in s[first:last]
                s=s[:first]+'''                        if (ad.alias_target)
                            k64_record_alias(&aliases, sym, &ad);'''+s[last:]
                s=insert_gen('    return 0;\n}\n\nST_FUNC void decl(int l)',
                             before='    k64_resolve_aliases(&aliases);\n')
                # TinyCC flattens anonymous structures and unions into one
                # field list. Equal offsets cannot identify all the aliases
                # of e.g. union { struct { int x,y; }; short xy[4]; }.
                # Field symbols have no register. Use r to count the entries
                # skipped when advancing a positional initializer, preserving
                # named access and nested anonymous aggregates.
                marker='    Sym *s, *ss, *ass, **ps;'
                assert s.count(marker)==1
                s=s.replace(marker,marker+'''
    int union_fields = 0, member_align = 1;
    int packed_size = 0, packed_offset = 0;''')
                s=insert_gen('/* enum/struct/union declaration.',
                             before=(app/'packed.c').read_text()+'\n')
                s=insert_gen('                parse_btype(&btype, &ad1);',
                             after='\n                struct Attribute field_attributes = ad1.a;')
                s=insert_gen('                    bit_size = -1;',
                             before='                    ad1.a = field_attributes;\n')
                begin=s.index('                                c = (c + align - 1) & -align;')
                end=s.index('                            } else {',begin)
                s=s[:begin]+'''                                offset = k64_add_field(&c, size, align);
                                packed_offset = k64_add_field(&packed_size, size,
                                                              ad1.a.aligned);
'''+s[end:]
                # parse_attribute consumes its own closing parenthesis.
                # Keep the following tag or opening brace for struct_decl.
                marker="        parse_attribute(ad);\n        next();\n    }"
                assert s.count(marker)==1
                s=s.replace(marker,marker.replace('        next();\n',''))
                s=insert_gen('                    if (ad1.a.aligned) {',
                             after='''
                        if (member_align < ad1.a.aligned)
                            member_align = ad1.a.aligned;''')
                s=s.replace('                    } else if (ad1.a.packed) {',
                            '                    } else if (ad1.a.packed || ad->a.packed) {')
                marker='                    if (v == 0 && (type1.t & VT_BTYPE) == VT_STRUCT) {'
                assert s.count(marker)==1
                s=s.replace(marker,'                    Sym **member = ps;\n'+marker)
                marker='sym_push(ass->v, &ass->type, 0, offset + ass->c)'
                assert s.count(marker)==1
                s=s.replace(marker,marker.replace(', 0,',', ass->r,'))
                marker="                    if (tok == ';' || tok == TOK_EOF)"
                assert s.count(marker)==1
                s=s.replace(marker,"""                    if (a == TOK_UNION) {
                        /* Every path ending this alternative must continue
                           after the entire union, even after a designator. */
                        int remaining = 0;
                        for (ss = *member; ss; ss = ss->next) ++remaining;
                        union_fields += remaining;
                        for (ss = *member; ss; ss = ss->next)
                            if (ss->r == --remaining) ss->r = -1;
                    } else {
                        /* Flattening keeps the nested object's own layout. */
                        for (ss = *member; ss; ss = ss->next)
                            ss->packed_offset = packed_offset + (ss->c - offset);
                    }
"""+marker)
                marker='            /* store size and alignment */'
                assert s.count(marker)==1
                s=s.replace(marker,"""            parse_attribute(ad);
            if (ad->a.packed)
                maxalign = member_align;
            if (maxalign < ad->a.aligned)
                maxalign = ad->a.aligned;
            if (a == TOK_UNION) {
                for (ss = s->next; ss; ss = ss->next) {
                    --union_fields;
                    if (ss->r < 0) ss->r = union_fields;
                }
            } else if (ad->a.packed) {
                c = packed_size;
                for (ss = s->next; ss; ss = ss->next)
                    ss->c = ss->packed_offset;
            }
            /* The attributes describe the aggregate, not pointers to it. */
            ad->a.packed = ad->a.aligned = 0;
            if (c > 0x7fffffff - (maxalign - 1))
                tcc_error("aggregate too large");
"""+marker)
                first=s.index('            /* gr: skip fields from same union')
                end=s.index('            if (no_oblock && f == NULL)',first)
                s=s[:first]+"""            /* Follow the field layout, including anonymous unions. */
            for (int skip_fields = f->r; skip_fields; --skip_fields)
                f = f->next;
            f = f->next;
"""+s[end:]
                # C99 5.1.2.2.3. Every explicit return already jumps to
                # rsym, so only the fallthrough path executes this assignment.
                marker='    gsym(rsym);'
                assert s.count(marker)==1
                s=s.replace(marker, """    if ((func_vt.t & VT_BTYPE) == VT_INT && !strcmp(funcname, "main")) {
        vpushi(0);
        gv(RC_IRET);
        vpop();
    }
"""+marker)
                # Tentative definitions need the same ELF COMMON resolution
                # as imported objects. Internal-linkage objects stay in BSS.
                old='else if (tcc_state->nocommon)'
                assert s.count(old)==1
                s=s.replace(old,'else if (tcc_state->nocommon || (type->t & (VT_STATIC | VT_WEAK)))')
                start=s.index('ElfW(Sym) *esym;\n                /* put a common area */')
                end=s.index('esym->st_shndx = SHN_COMMON;',start)+len('esym->st_shndx = SHN_COMMON;')
                s=s[:start]+'k64_put_common(sym, align, size);'+s[end:]
                # Keep the C11 request separate until the declarator
                # reveals the object type, including array and pointer.
                s=insert_gen('static void k64_static_assert(void);',
                             before=(app/'alignas.c').read_text()+'\n')
                # Keep atomicity on declared lvalues until the point of
                # assignment. The converted scalar result is unqualified.
                s=insert_gen('ST_FUNC void vstore(void)\n{', before='''
static void k64_atomic_assign(int op, int post);
''')
                s=insert_gen('    ft = vtop[-1].type.t;', after='''
    if (ft & VT_ATOMIC) {
        k64_atomic_assign('=', 0);
        return;
    }''')
                s=insert_gen('            /* address of memcpy() */', before='''
            /* One full-width load before the store preserves self-copy.
               The SysV expression allocator uses XMM0..7. XMM15 is
               scratch outside inline asm. A packed parent may still
               place an aligned field at an unaligned address. */
            if (size == 16 && align >= 16) {
                vpushv(vtop - 1);
                vtop->type.t = VT_PTR;
                gaddrof();
                gv(RC_RAX);
                o(0x6f0f44f3);
                g(0x38); /* movdqu xmm15,[rax] */
                vpop();
                gv(RC_RAX);
                o(0x7f0f44f3);
                g(0x38); /* movdqu [rax],xmm15 */
                vpop();
                return;
            }
''')
                s=insert_gen('    vdup(); /* save lvalue */', before='''    if (vtop->type.t & VT_ATOMIC) {
        vpushi(1);
        k64_atomic_assign(c > TOK_MID ? '+' : '-', post);
        return;
    }
''')
                s=insert_gen('        t = tok;\n        next();\n        if (t == \'=\') {', before='''        if (vtop->type.t & VT_ATOMIC) {
            t = tok;
            next();
            expr_eq();
            k64_atomic_assign(t == '=' ? t : t & 0x7f, 0);
            return;
        }
''')
                s=insert_gen('        case TOK_EXTENSION:\n            /* currently, we really ignore extension */',
                             before='''        case TOK_K64_ATOMIC:
            next();
            if (tok == '(') {
                AttributeDef atom;
                int id;
                next();
                if (!parse_btype(&type1, &atom))
                    tcc_error("expected a type in _Atomic");
                /* An empty abstract function argument list is otherwise
                   parsed as a grouping by this version of TinyCC. */
                if (tok == '(') {
                    next();
                    if (tok == ')')
                        tcc_error("atomic function type");
                    unget_tok('(');
                }
                type_decl(&type1, &atom, &id, TYPE_ABSTRACT);
                skip(')');
                if ((type1.t & (VT_STORAGE | VT_ATOMIC | VT_CONSTANT | VT_VOLATILE)) ||
                    (t & VT_ATOMIC))
                    tcc_error("invalid qualified atomic type");
                type1.t |= VT_ATOMIC;
                goto basic_type2;
            }
            t |= VT_ATOMIC;
            break;
''')
                s=insert_gen('    type->t = t;\n    return type_found;', before='''    if ((t & VT_ATOMIC) && ((t & (VT_ARRAY | VT_VLA)) ||
        (!is_integer_btype(t & VT_BTYPE) && (t & VT_BTYPE) != VT_BOOL &&
         (t & VT_BTYPE) != VT_PTR && (t & VT_BTYPE) != VT_ENUM &&
         (t & VT_BTYPE) != VT_FLOAT && (t & VT_BTYPE) != VT_DOUBLE)))
        tcc_error("unsupported atomic object type");
''')
                s=insert_gen('            qualifiers |= VT_CONSTANT;\n            goto redo;', after='''
        case TOK_K64_ATOMIC:
            qualifiers |= VT_ATOMIC;
            goto redo;''')
                s=s.replace('t1 &= ~(VT_CONSTANT | VT_VOLATILE);\n        t2 &= ~(VT_CONSTANT | VT_VOLATILE);',
                            't1 &= ~(VT_CONSTANT | VT_VOLATILE | VT_ATOMIC);\n'
                            '        t2 &= ~(VT_CONSTANT | VT_VOLATILE | VT_ATOMIC);')
                s=insert_gen('        case TOK_EXTENSION:\n            /* currently, we really ignore extension */',
                             before='''        case TOK_K64_ALIGNAS:
            k64_alignas(ad);
            break;
''')
                s=s.replace('        case TOK_REGISTER:\n        case TOK_AUTO:',
                            '        case TOK_REGISTER:\n            ad->register_object = 1;\n'
                            '            next();\n            break;\n        case TOK_AUTO:')
                s=insert_gen('    unsigned inherited = ad->a.mode;',after='''
    if (td == TYPE_ABSTRACT && ad->alignas_seen)
        tcc_error("_Alignas in type name");''')
                s=insert_gen('                    l = FUNC_NEW;',before='''                    if (ad1.alignas_seen)
                        tcc_error("_Alignas on parameter");
''')
                s=insert_gen('            expect("declaration list");',after='''
        if (ad.alignas_seen)
            tcc_error("_Alignas on parameter");''')
                s=insert_gen('        CallbackAttributes common_callbacks = ad.callbacks;',
                             before='        unsigned common_alignment = ad.a.aligned;\n')
                s=s.replace('            ad.a.aligned = 0;', '            ad.a.aligned = common_alignment;')
                s=s.replace('            ad->a.aligned = n;', '''            if (n > 4096)
                tcc_error("alignment exceeds 4096");
            if (ad->a.aligned < n)
                ad->a.aligned = n;''')
                s=insert_gen('            if (k64_has_callbacks(ad.callbacks))\n                k64_check_callback(&type, l, &ad);',
                             before='            k64_object_alignment(&type, &ad, v, l);\n')
                s=insert_gen('                    if (ad1.a.aligned) {',
                             before='                    k64_apply_alignment(&type1, &ad1, bit_size >= 0);\n')
                s=insert_gen('                    k64_apply_alignment(&type1, &ad1, bit_size >= 0);', after='''
                    if (type1.t & VT_ATOMIC) {
                        if (bit_size >= 0)
                            tcc_error("atomic bit-field");
                        if (ad1.a.aligned < align)
                            ad1.a.aligned = align;
                    }''')
                s=insert_gen('    s->asm_label = 0;',
                             after='\n    s->object_align = s->strict_align = s->initialized = s->is_vector = 0;')
                s=s.replace('                    if (!has_init)\n                        goto no_alloc;',
                            '                    if (!has_init && !ad->realign)\n                        goto no_alloc;')
                s=s.replace('                    if ((btype.t & VT_EXTERN) || ((type.t & VT_BTYPE) == VT_FUNC) ||',
                            '''                    if ((btype.t & VT_EXTERN) && has_init) {
                        if (l != VT_CONST)
                            tcc_error("initialized extern object in block scope");
                        type.t &= ~VT_EXTERN;
                    }
                    if (((btype.t & VT_EXTERN) && !has_init && !ad.realign) ||
                        ((type.t & VT_BTYPE) == VT_FUNC) ||''')
                s=insert_gen('                           ss = sym_push(ass->v, &ass->type, ass->r, offset + ass->c);',
                             after='\n                           ss->object_align = ass->object_align;')
                s=insert_gen('                        ss = sym_push(v | SYM_FIELD, &type1, 0, offset);',
                             after='\n                        ss->object_align = ad1.a.aligned;')
                s=insert_gen('                        sym = external_sym(v, &type, r);',after='''
                        if ((type.t & VT_BTYPE) != VT_FUNC) {
                            sym->object_align = ad.a.aligned;
                            if (ad.c_alignment) sym->strict_align = 1;
                        }''')
                s=insert_gen('            /* update symbol definition */',before='''            sym->object_align = ad->a.aligned;
            if (ad->c_alignment) sym->strict_align = 1;
            if (has_init) sym->initialized = 1;
''')
                # GNU expression alignment queries see the object or member
                # alignment. C11 _Alignof(type) still sees only its type.
                s=insert_gen('    vtop->c = *vc;',after='\n    vtop->object_align = 0;')
                for func in ('gaddrof','indir'):
                    s=insert_gen('ST_FUNC void '+func+'(void)\n{',
                                 after='\n    vtop->object_align = 0;')
                s=insert_gen('ST_FUNC void gen_op(int op)\n{',
                             after='\n    vtop[-1].object_align = vtop->object_align = 0;')
                s=insert_gen('static void gen_cast(CType *type)\n{',
                             after='\n    vtop->object_align = 0;')
                s=s.replace('static void unary_type(CType *type)','static int unary_type(CType *type)')
                s=s.replace('    unary();\n    *type = vtop->type;\n    vpop();\n    nocode_wanted = a;',
                            '    unary();\n    int align = vtop->object_align;\n    *type = vtop->type;\n'
                            '    vpop();\n    nocode_wanted = a;\n    return align;')
                s=s.replace('        unary_type(&type); // Perform a in_sizeof = 0;',
                            '        int object_align = unary_type(&type);')
                s=insert_gen('            vpushs(align);',
                             before='            if (align < object_align) align = object_align;\n')
                s=insert_gen('            vtop->type = s->type;\n            vtop->type.t |= qualifiers;',
                             after='\n            vtop->object_align = s->object_align;')
                # Allocate extra room in fixed frames for alignments greater
                # than the SysV RBP guarantee. Keep each VLA base pointer in
                # an ordinary slot and align its actual dynamic allocation.
                s=s.replace('        vset(&s->type, r, s->c);','''        if ((r & VT_VALMASK) == VT_LOCAL && !(s->type.t & VT_VLA))
            k64_frame_value(&s->type, r, s->c, s->c, s->object_align);
        else
            vset(&s->type, r, s->c);
        vtop->object_align = s->object_align;''')
                s=s.replace('        loc = (loc - size) & -align;\n        addr = loc;',
                            '        addr = k64_frame_slot(size, (type->t & VT_VLA) ? PTR_SIZE : align);')
                s=s.replace('            sym_push(v, type, r, addr);',
                            '            sym_push(v, type, r, addr)->object_align = align;')
                s=s.replace('            vset(type, r, addr);',
                            '            k64_frame_value(type, r, addr, addr, align);')
                s=s.replace('        decl_initializer(type, sec, addr, 1, 0);','''        int old_base = k64_init_base, old_align = k64_init_align;
        k64_init_base = addr;
        k64_init_align = align;
        decl_initializer(type, sec, addr, 1, 0);
        k64_init_base = old_base;
        k64_init_align = old_align;''')
                s=s.replace('        vset(&dtype, VT_LOCAL|VT_LVAL, c);',
                            '        k64_frame_value(&dtype, VT_LOCAL|VT_LVAL, c, k64_init_base, k64_init_align);')
                s=s.replace('        vseti(VT_LOCAL, c);',
                            '        k64_frame_value(&size_type, VT_LOCAL, c, k64_init_base, k64_init_align);')
                s=s.replace('        gen_vla_alloc(type, a);','''        a = k64_natural_alignment(type);
        gen_vla_alloc(type, a > k64_init_align ? a : k64_init_align);''')
                s=s.replace('                    loc = (loc - size) & -align;\n                    ret.type = s->type;',
                            '                    int base = k64_frame_slot(size, align);\n                    ret.type = s->type;')
                s=s.replace('                    vseti(VT_LOCAL, loc);\n                    ret.c = vtop->c;',
                            '                    k64_frame_value(&size_type, VT_LOCAL, base, base, align);\n'
                            '                    ret.c.i = base;')
                s=insert_gen('            /* return value */\n            for (r = ret.r',before='''
            if (!ret_nregs) {
                type_size(&ret.type, &align);
                k64_frame_value(&ret.type, ret.r, ret.c.i, ret.c.i, align);
                continue;
            }
''')
                # C aggregate initialization without inner braces. A single
                # assignment expression may initialize an entire subobject.
                # Carry the already parsed value down the first-member chain
                # when the expression instead starts a brace-elided list.
                assert s.count('int first, int size_only)') == 2
                s=s.replace('int first, int size_only)', 'int first, int size_only, int pending)')
                for init_args in ('sec, c, 0, size_only', 'sec, c, first, size_only',
                             'NULL, 0, 1, 1', 'sec, addr, 1, 0'):
                    call='decl_initializer(type, '+init_args+')'
                    assert s.count(call)==1
                    s=s.replace(call,call[:-1]+', 0)')
                s=insert_gen('#define EXPR_ANY   2', after='\n#define EXPR_STACK 3')
                s=insert_gen('    case EXPR_ANY:\n        expr_eq();\n        break;',after='''
    case EXPR_STACK:
        break;''')
                s=insert_gen('    int size1, align1, expr_type;\n    Sym *s, *f;\n    CType *t1;\n',after='''
    /* Compatible structures and unions are copied as one value, including
       in an array of inferred length. The sizing pass emits no code. */
    if (!pending && !first && !sec && (!size_only || local_stack) &&
        (type->t & VT_BTYPE) == VT_STRUCT &&
        tok != '{' && tok != TOK_STR && tok != TOK_LSTR) {
        int saved = nocode_wanted;
        if (size_only)
            nocode_wanted = K64_DISCARDED;
        expr_eq();
        nocode_wanted = saved;
        pending = 1;
    }
    if (pending && !(type->t & VT_ARRAY) &&
        ((type->t & VT_BTYPE) != VT_STRUCT ||
         is_compatible_parameter_types(type, &vtop->type))) {
        if ((vtop->type.t & VT_BTYPE) == VT_STRUCT &&
            (type->t & VT_BTYPE) != VT_STRUCT)
            tcc_error("incompatible aggregate initializer");
        if (size_only)
            --vtop; /* type only, no code or register to release */
        else
            init_putv(type, sec, c, 0, EXPR_STACK);
        return;
    }
''')
                for dest, pos, start in [('t1', '&index, NULL', 'c'), ('&f->type', 'NULL, &f', 'c + f->c')]:
                    indent=' '*(12 if dest=='t1' else 8)
                    call=f'decl_designator(type, sec, c, {pos}, size_only);'
                    marker=indent+"while (tok != '}') {\n"+indent+'    '+call
                    assert s.count(marker)==1
                    block=["while (pending || tok != '}') {", "    if (pending) {"]
                    if dest!='t1':
                        block.append('        if (!f) tcc_error("too many field init");')
                    block.extend([f'        decl_initializer({dest}, sec, {start}, 0, size_only, 1);',
                                  '        pending = 0;', '    } else {', '        '+call, '    }'])
                    s=s.replace(marker,'\n'.join(indent+line for line in block))
                # The original N_FUN and N_SLINE sites have both the active
                # source location and the section-relative instruction offset.
                # Keep the latter in ELF64 local labels, not 32-bit STABS.
                for marker in ('/* put debug symbol */', '/* generate line number info */'):
                    assert s.count(marker)==1
                    s=s.replace(marker,marker+'\n    if (k64_debug_lines) k64_debug_line();')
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
                # The upstream guard rejects symbolic 64-bit integers. On
                # LP64 a uintptr_t initializer needs the same 8-byte RELA
                # record as a pointer. Never emit one into a narrow field.
                old='             bt == VT_LLONG ||\n             (bt == VT_INT && bit_size != 32)'
                assert s.count(old)==1
                s=s.replace(old,'             bt == VT_INT ||\n             (bt == VT_LLONG && (type->t & VT_BITFIELD))')
                old='            *(long long *)ptr |= (vtop->c.i & bit_mask) << bit_pos;'
                assert s.count(old)==1
                s=s.replace(old,'''            if (vtop->r & VT_SYM)
                greloca(sec, vtop->sym, c, R_DATA_PTR, vtop->c.i);
            else
    '''+old)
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
#ifndef K64_EMBEDDED
#define LIBTCCAPI static
#endif
#define PUB_FUNC static
''')
    for f in ('platform.h','platform.c','main.c','image.h','run.h','arrays.h','ldscript.h','outputs.h','publish.h','object.c','def.c','module.c','host.h','strntold.c'):
        shutil.copyfile(app/f,d/f)
    frontend = root/'user/cmm_compiler'
    shutil.copyfile(frontend/'frontend.c',d/'frontend.c')
    pascal = root/'user/xdpk'
    shutil.copyfile(pascal/'frontend.c',d/'xp_frontend.c')
    for name in ('dialog','libimg','tinygl'):
        shutil.copyfile(pascal/(name+'.inc'),d/(name+'.inc'))
    def xp_header(name):
        text=(pascal/(name+'.h')).read_text()
        if name=='libimg':
            image=(app/'include/clayer/libimg.h').read_text()
            text=text.replace('/* XDPK_KTCC_LIBIMG */',re.sub(r'^#include.*$', '', image, flags=re.M))
        if name=='dialog':
            native=(root/'user/proc_lib/dialog.h').read_text()
            native=native.replace('#include "color-dialog.h"',(root/'user/common/color-dialog.h').read_text())
            text=text.replace('/* XDPK_PROC_LIB */',native.replace('#pragma once',''))
        return f'static const char xp_{name}[] = '+json.dumps(text)+';\n'
    (d/'xp_runtime.inc').write_text(''.join(xp_header(name) for name in
        ('runtime','kolibri','crt','network','libini','files','sets','dialog','libimg','tinygl')))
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
    # Copy only the three metadata words saved by gfunc_prolog, without
    # reading the caller's saved RBP as an unused fourth member.
    first=varargs.index('    memset(ap, 0, sizeof(__va_list_struct));')
    last=varargs.index('    ap->reg_save_area',first)
    varargs=varargs[:first]+'''    const unsigned int *meta = (const unsigned int *)((char *)fp - 16);
    ap->gp_offset = meta[0];
    ap->fp_offset = meta[1];
    ap->overflow_arg_area = (char *)fp + meta[2];
'''+varargs[last:]
    first=varargs.index('        if (ap->fp_offset < 128 + 48)')
    last=varargs.index('    case __va_stack:',first)
    varargs=varargs[:first]+'''        /* An SSE aggregate of two eightbytes uses two XMM slots.
           Their low halves are the only live bytes for scalar SysV
           arguments. Join the halves in the first slot's spare space. */
        if (ap->fp_offset + 2 * size <= 128 + 48) {
            char *slot = ap->reg_save_area + ap->fp_offset;
            ap->fp_offset += 2 * size;
            if (size == 16) memcpy(slot + 8, slot + 16, 8);
            return slot;
        }
        goto use_overflow_area;

'''+varargs[last:]
    crtmain = (app/'crtmain.c').read_text()
    runtime = (app/'runtime.c').read_text().replace('/* TCC_VARARGS */',varargs)
    heap, alloc = ktcc_heap.build(app,args.source)
    runtime = ktcc_wchar.change(runtime, '/* K64_HEAP */', heap)
    streams, perror_source = (app/'streams.c').read_text().split('/* K64_PERROR */')
    # User-supplied FILE storage must match the embedded and archive runtimes.
    stdio = (app/'include/stdio.h').read_text()
    file_types = stdio[stdio.index('#ifndef K64_FILE_DECLARED'):stdio.index('#pragma pack(pop)')]
    file_types += (app/'include/errno.h').read_text()+'\n'+(app/'include/fcntl.h').read_text()+'\n'
    # Use the same CP866 scalar table and UTF-8 validator as window titles.
    # Paths have stricter error handling and a different byte limit.
    window = (app/'include/sys/window.h').read_text()
    text_helpers = window[window.index('static inline unsigned k64_title_cp866'):
                          window.index('static inline const char *k64_title_text')]
    runtime = runtime.replace('/* K64_STREAMS */',file_types+text_helpers+streams)
    descriptors = ('typedef unsigned long size_t;\n'+file_types+
                   streams[:streams.index('/* Export the objects')]+(app/'descriptors.c').read_text())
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
    # Expose the callback-based number reader only in the CRT. The
    # compiler's own copy in platform.c still has internal linkage.
    fp = (app/'strntold.c').read_text()
    runtime += itoa + '#define fp_number __k64_fp_number\n'
    runtime += ktcc_wchar.change(fp, 'static int fp_number(', 'int fp_number(')
    for unit in ('strtold','strtod','strtof','atof'):
        code = re.sub(r'^#include.*$', '', libc_source('stdlib/'+unit+'.c'),
                      flags=re.M).replace('UINT_MAX','(size_t)-1')
        # Parse straight to the destination precision. Casting a rounded
        # x87 value can change the low bit near a binary32/64 midpoint.
        if unit in ('strtod','strtof'):
            call = 'strntold(s, sret, (size_t)-1)'
            assert code.count(call)==1
            code = code.replace(call, 'fp_string(s, sret, (size_t)-1, %d)' %
                                (53 if unit=='strtod' else 24))
        runtime += code
    runtime += (app/'scan.c').read_text()
    calendar = (app/'include/time.h').read_text()
    runtime += calendar[calendar.index('typedef long time_t'):calendar.index('#endif')]
    runtime += (app/'calendar.c').read_text()
    for unit in ('ctype/tolower.c','ctype/toupper.c','stdlib/abs.c','stdlib/labs.c',
                 'stdlib/llabs.c','stdlib/rand.c','string/memccpy.c','string/strcoll.c'):
        runtime += libc_source(unit)
    # Also export the libgen entry points for separately compiled clients
    # that declare the functions without including the inline versions.
    gen = (app/'include/libgen.h').read_text()
    runtime += gen[gen.index('static inline'):gen.rindex('#endif')].replace('static inline ', '')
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
    ftw = menuet_ftw()
    commands = command_library()
    commands.update(regex_library())
    command_sources = ''.join('static const char '+name+'_source[] = '+json.dumps(source)+';\n'
                              for name,source in commands.items())
    # Keep directory snapshots and the original libc error table out of
    # executables that need neither. Host and guest use identical headers.
    directory = '#define NULL ((void *)0)\ntypedef unsigned long size_t;\n'
    # fstat/isatty inspect live FILE flags, including redirected standard streams.
    directory += file_types + streams[:streams.index('/* Export the objects')]
    for header in ('time.h','sys/types.h','sys/dir.h','sys/dirent.h','sys/stat.h','unistd.h','utime.h'):
        directory += re.sub(r'^#include .*$', '', (app/'include'/header).read_text(), flags=re.M)
    native = (app.parent/'common/dirent.h').read_text()
    directory += native[native.index('typedef struct'):native.index('_Static_assert')]
    directory += native[native.index('static void alias_name'):]
    directory += (app/'directory.c').read_text()
    for unit in ('readdir','closedir','telldir','seekdir','rewinddir'):
        directory += libc_source('sys/'+unit+'.c')
    directory += libc_source('string/strerror.c').replace('int __errno;', '').replace(
        'default:', 'case EEXIST: return "File exists"; case EBUSY: return "Resource busy"; '
        'case EBADF: return "Bad descriptor"; case ESPIPE: return "Illegal seek"; '
        'case ENOTTY: return "Not a terminal"; '
        'case EISDIR: return "Is a directory"; case ENOTDIR: return "Not a directory"; '
        'case EPIPE: return "Broken pipe"; case EOVERFLOW: return "Value too large"; default:')
    directory += '\n' + perror_source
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
    loader=(app/'dlfcn.c').read_text().replace('#include <dlfcn.h>',(app/'include/dlfcn.h').read_text())
    pipe_source=(app/'posix-pipe.c').read_text()
    socket_header=(app/'include/sys/socket.h').read_text()
    socket_names=re.findall(r'^int (\w+)\(',socket_header,re.M)
    socket_names.remove('close')  # shared file, pipe and socket dispatcher
    socket_source='typedef unsigned long size_t;\n'+(app/'include/errno.h').read_text()
    socket_source+=re.sub(r'^#include .*$', '', socket_header+'\n'+(app/'socket.c').read_text(),flags=re.M)
    network_source=(app/'network.c').read_text()
    network_names=re.findall(r'^(?:unsigned |char \*|int |void )(\w+)\(',network_source,re.M)
    assert len(network_names)==7
    shell_source=(app/'shell.c').read_text()
    shell_names=re.findall(r'^(?:unsigned |char \*|int |void |size_t )(shell_\w+)\(',shell_source,re.M)
    assert len(shell_names)==10
    sdl=root/'user/lib/sdl'
    # Keep the embedded compiler and libSDL.a on the same source. KTCC's
    # in-memory runtime compilation has no source directory for local includes.
    audio_header=(sdl/'SDL_audio.h').read_text().replace('#include "SDL.h"','')
    sdl_header=(sdl/'SDL.h').read_text().replace('#include "SDL_audio.h"',audio_header)
    audio_source=(sdl/'SDL_audio.c').read_text().replace('#include "SDL_audio.h"','')
    sdl_names=re.findall(r'\b(SDL_\w+)\([^;{}]*\);',sdl_header)
    assert {'SDL_OpenAudio','SDL_MixAudio','SDL_LoadWAV','SDL_LockAudio'} <= set(sdl_names)
    sdl_source=(sdl/'SDL.c').read_text().replace('#include "SDL.h"',sdl_header)
    sdl_source=sdl_source.replace('#include "SDL_audio.c"',audio_source)
    sdl_source+='\n'+(app/'sdl.c').read_text()
    pipe_names=re.findall(r'^int (_ksys_posix_\w+)\(',driver_header,re.M)
    assert len(pipe_names)==4
    gui_header = (app/'include/sys/gui.h').read_text()
    names = re.findall(r'\b(_ksys_\w+)\(', gui_header)
    names.remove('_ksys_clear_window_title') # macro
    gui = gui_header + '\n' + (app/'gui.c').read_text()
    # The background map is shared by all C translation units in a
    # process. Link one implementation with the on-demand GUI runtime.
    background_header = (app/'include/sys/background.h').read_text()
    names.extend(re.findall(r'\b(_ksys_bg_\w+)\(', background_header))
    background = background_header + '\n' + (app/'background.c').read_text()
    gui += '\n' + re.sub(r'^#include .*$', '', background, flags=re.M)
    command_sources += 'static const char alloc_source[] = '+json.dumps(alloc)+';\n'
    command_sources += ('static const char *const alloc_symbols[] = {'+
                        ','.join(map(json.dumps,ktcc_heap.EXPORTS))+',0};\n')
    text_units = {**ktcc_wchar.build(app,args.source), **ktcc_string.build(app,args.source)}
    text_exports = {**ktcc_wchar.EXPORTS, **ktcc_string.EXPORTS}
    for unit, code in text_units.items():
        command_sources += 'static const char '+unit+'_source[] = '+json.dumps(code)+';\n'
        exports = text_exports[unit]
        command_sources += ('static const char *const '+unit+'_symbols[] = {'+
                            ','.join(map(json.dumps,exports))+',0};\n')
    (d/'runtime.inc').write_text(command_sources+'static const char runtime_source[] = '+json.dumps(runtime)+';\n'
                                 'static const char crtmain_source[] = '+json.dumps(crtmain)+';\n'
                                 'static const char timefmt_source[] = '+json.dumps(fmt)+';\n'
                                 'static const char ftw_source[] = '+json.dumps(ftw)+';\n'
                                 'static const char directory_source[] = '+json.dumps(directory)+';\n'
                                 'static const char descriptor_source[] = '+json.dumps(descriptors)+';\n'
                                 'static const char conversion_source[] = '+json.dumps(conversions)+';\n'
                                 'static const char *const conversion_symbols[] = {'+
                                 ','.join(map(json.dumps,conversion_names))+',0};\n'
                                 'static const char loader_source[] = '+json.dumps(loader)+';\n'
                                 'static const char pipe_source[] = '+json.dumps(pipe_source)+';\n'
                                 'static const char shell_source[] = '+json.dumps(shell_source)+';\n'
                                 'static const char *const shell_symbols[] = {'+
                                 ','.join(map(json.dumps,shell_names))+',0};\n'
                                 'static const char network_source[] = '+json.dumps(network_source)+';\n'
                                 'static const char *const network_symbols[] = {'+
                                 ','.join(map(json.dumps,network_names))+',0};\n'
                                 'static const char socket_source[] = '+json.dumps(socket_source)+';\n'
                                 'static const char *const socket_symbols[] = {'+
                                 ','.join(map(json.dumps,socket_names))+',0};\n'
                                 'static const char sdl_source[] = '+json.dumps(sdl_source)+';\n'
                                 'static const char *const sdl_symbols[] = {'+
                                 ','.join(map(json.dumps,sdl_names))+',0};\n'
                                 'static const char *const pipe_symbols[] = {'+
                                 ','.join(map(json.dumps,pipe_names))+',0};\n'
                                 'static const char math_source[] = '+json.dumps(math_source)+';\n'
                                 'static const char *const math_symbols[] = {'+
                                 ','.join(map(json.dumps,math_names))+',0};\n'
                                 'static const char gui_source[] = '+json.dumps(gui)+';\n'
                                 'static const char *const gui_symbols[] = {'+
                                 ','.join(map(json.dumps,names))+',0};')
    # Both the standalone driver and the embedded compiler must start
    # their output with the exact fasm2-generated native entry stubs.
    for include in ('process.inc','volumes.inc','clipboard.inc'):
        shutil.copyfile(root/'user/common'/include,d/include)
    shutil.copyfile(app/'startup.inc',d/'startup.inc')
    (d/'startup.asm').write_text("""use64
org 0x100400000
include 'process.inc'
include 'volumes.inc'
include 'clipboard.inc'
include 'startup.inc'
""")
    subprocess.run([fasmg,"-iInclude 'fasm2.inc'",'startup.asm','startup.bin'],
                   env=dict(os.environ,INCLUDE=str(fork/'include')),cwd=d,check=True)
    startup=(d/'startup.bin').read_bytes()
    assert len(startup)==224 and startup[:8]==b'K64APP01'
    (d/'host-startup.inc').write_text(','.join(map(str,startup)))
    if args.core_only:
        shutil.copytree(app/'include', d/'include')
        generate_core(d)
        raise SystemExit(0)
    # Install the patched upstream x86-64 source and embedded runtime
    # sources. The manifest maps our handwritten driver and frontends
    # directly so edits cannot leave behind a second, stale implementation.
    if not (args.host_only or args.xdpk or args.tool_clients_only or args.sdk_library):
        mem=runtime[runtime.index('void *memset('):runtime.index('void *memmove(')]
        va=varargs[:varargs.index('//This should')] + varargs[varargs.index('#undef __va_start'):]
        va=va.replace('enum __va_arg_type arg_type','int arg_type').replace('enum __va_arg_type {','enum {')
        (d/'support.inc').write_text(mem+'\n'+va)
        generated = ('config.h libtcc.h libtcc.c tcc.h tccpp.c tccgen.c tccelf.c '
                     'tcctok.h tccasm.c x86_64-gen.c i386-asm.c i386-tok.h '
                     'x86_64-asm.h elf.h stab.h stab.def support.inc '
                     'runtime.inc xp_runtime.inc bindings.inc host-startup.inc').split()
        target=app/'source'
        # Unlike Clang, this TinyCC revision emits every static function.
        # Leave out the alternate driver and OS ELF loader/writer, whose
        # stdio and process APIs are supplied only on a POSIX host. main.c,
        # object.c and module.c implement these operations for KolibriOS64.
        def guest_source(name):
            text=(d/name).read_text()
            if name=='libtcc.c':
                # Use the compiler's pooled allocator inside libtcc, while
                # its caller and any generated code use ordinary libc.
                first=text.index('#undef realloc')+len('#undef realloc')
                last=text.index('#define free(p)',first)
                text=text[:first]+'''
#ifdef K64_EMBEDDED
#define malloc kt_alloc
#define free kt_free
#define realloc kt_resize
#endif
'''+text[first:last]+'''
#ifdef K64_EMBEDDED
#undef malloc
#undef free
#undef realloc
#endif
'''+text[last:]
                for first,after in (
                    ('ST_FUNC int tcc_add_file_internal(', 'LIBTCCAPI int tcc_add_library_path('),
                    ('static int tcc_add_library_internal(', 'LIBTCCAPI int tcc_add_symbol('),
                    ('LIBTCCAPI int tcc_set_output_type(', 'LIBTCCAPI void tcc_set_lib_path(')):
                    start=text.index(first)
                    text=text[:start]+text[text.index(after,start):]
                text=text[:text.index('static int strstart(')]
                # Let the library adapter enforce the lifetime of the
                # single TinyCC state and its associated executable mapping.
                for method in ('new','delete','compile_string','add_symbol'):
                    signature=next(x for x in text.splitlines()
                                   if x.startswith('LIBTCCAPI ') and 'tcc_'+method+'(' in x)
                    private=signature.replace('LIBTCCAPI','static').replace('tcc_'+method,'core_'+method)
                    text=text.replace(signature,'#ifdef K64_EMBEDDED\n'+private+
                                      '\n#else\n'+signature+'\n#endif',1)
            if name=='tccelf.c':
                start=text.index('LIBTCCAPI void *tcc_get_symbol(')
                end=text.index('\n}',start)+2
                text=text[:start]+'#ifndef K64_EMBEDDED\n'+text[start:end]+'\n#endif'+text[end:]
                merge=text[text.index('typedef struct SectionMergeInfo {'):
                           text.index('} SectionMergeInfo;')+len('} SectionMergeInfo;')]
                start=text.index('static int get_be32(')
                be32=text[start:text.index('\n}',start)+2]
                text=text[:text.index('/* put dynamic tag */')]+merge+'\n'+be32
            # Several upstream helpers have external linkage even in
            # ONE_SOURCE mode. Keep them private in the SDK archive.
            text=re.sub(r'^(int|void) (get_file_info|is_dir|is_same_file|parse_string|paste_tokens|gen_le64|orex)\(',
                        r'ST_FUNC \1 \2(',text,flags=re.M)
            return text
        if not args.check:
            target.mkdir(exist_ok=True)
        for name in generated:
            data='\n'.join(line.rstrip() for line in guest_source(name).split('\n')).rstrip()+'\n'
            if args.check:
                if (target/name).read_text()!=data:
                    raise SystemExit(f'guest compiler source {name} is stale')
            else:
                (target/name).write_text(data)
        if {p.name for p in target.iterdir()} != set(generated):
            raise SystemExit('unexpected files in guest compiler source directory')
    host_flags=['-DK64_HOST', '-DK64_HOST_INCLUDE='+json.dumps(str(app/'include'))]
    subprocess.run([args.clang, *host_flags, '-std=gnu11', '-Wno-pointer-sign',
                    '-fno-strict-aliasing', '-fwrapv', '-O1', 'main.c', '-o', 'host', '-lm'],
                   cwd=d, check=True)
    if args.host_only is not None:
        shutil.copy2(d/'host',args.host_only)
        raise SystemExit(0)
    if args.xdpk is not None:
        raise SystemExit(subprocess.run([d/'host','--xdpk',args.xdpk]).returncode)
    shutil.copytree(app/'include', d/'include')
    (d/'include/SDL').mkdir(exist_ok=True)
    for folder in (d/'include',d/'include/SDL'):
        for header in ('SDL.h','SDL_audio.h'):
            shutil.copyfile(sdl/header,folder/header)
    shutil.copyfile(root/'user/proc_lib/dialog.h',d/'include/clayer/proc_lib.h')
    shutil.copyfile(root/'user/common/color-dialog.h',d/'include/clayer/color-dialog.h')
    shutil.copyfile(root/'user/boxlib/box.h',d/'include/clayer/box.h')
    shutil.copyfile(root/'user/libhttp/http.h',d/'include/clayer/k64_http.h')
    shutil.copyfile(root/'user/inputbox/inputbox.h',d/'include/clayer/inputbox_native.h')

    def verify(name):
        blob = (d/name).read_bytes()
        magic, header, start, flags, entry, data, count = struct.unpack_from('<8sIIQQII',blob)
        assert (magic,header,start,flags)==(b'K64APP01',24,40,1)
        assert 0x1004000e0<=entry<0x100400000+data
        assert data+count==len(blob)
        return blob

    def compile_client(name, directory=None, filename='core.inc'):
        # Reassemble the common startup with the client's entry and data offsets.
        folder = app.parent/(directory or name)
        shutil.copyfile(folder/(name+'.c'), d/'client.c')
        subprocess.run([d/'host','-Werror -Iinclude client.c -o client.bin'],cwd=d,check=True)
        emit_client(name+'.c', folder/filename)

    def emit_client(source, target):
        blob = verify('client.bin')
        entry, data, count = struct.unpack_from('<QII',blob,24)
        assert 0x100400000+224 <= entry < 0x100400000+data
        lines = ['; Generated by tools/gen-ktcc.py from '+source,
                 f'kt_entry = {entry:#x}', f'kt_source = {data}', f'kt_count = {count}']
        for offset in range(224,len(blob),32):
            lines.append('db '+','.join(map(str,blob[offset:offset+32])))
        output = '\n'.join(lines)+'\n'
        if args.check:
            if target.read_text()!=output:
                raise SystemExit(f'{target} differs from generated output')
        else:
            target.write_text(output)

    if not args.sdk_library:
        for client in ('tiny_impdef', 'tiny_libmaker'):
            compile_client(client, 'ktcc', client+'.inc')
    def compile_sdk_tools():
        # Mirror installed names, including C adaptation files exposed as
        # private headers. Run the very same response files as the guest.
        sdk = '/kolibrios/develop/tcc/'
        manifest = json.loads((root/'user/desktop-manifest.json').read_text())
        recipes = ('tinycc', 'i386', 'opjluts')
        inputs = {'include/openjpeg.h', *('build/'+r+'.rsp' for r in recipes)}
        for path, source in manifest.items():
            if not path.lower().startswith(sdk):
                continue
            relative = path.lower()[len(sdk):]
            if relative not in inputs and not relative.startswith(('tinycc/', 'libopenjpeg/')):
                continue
            dest = d/relative
            dest.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(root/source, dest)
        # -B controls the compiler's implicit SETJMP.O and LIBTCC1.A.
        (d/'LIB').mkdir(exist_ok=True)
        shutil.copyfile(d/'setjmp.o', d/'LIB/SETJMP.O')
        shutil.copyfile(d/'libtcc1.a', d/'LIB/LIBTCC1.A')
        for name in recipes:
            recipe = 'build/'+name+'.rsp'
            command = (d/recipe).read_text().replace(sdk, '')
            (d/'tool.rsp').write_text(command)
            subprocess.run([d/'host','-B. -Iinclude -L. @tool.rsp -o client.bin'], cwd=d, check=True)
            emit_client(sdk+recipe, app/(name+'.inc'))

    if args.tool_clients_only:
        for lib in ('libc', 'libm', 'libtcc1'):
            subprocess.run([fasmg,"-iInclude 'fasm2.inc'",app/'lib'/(lib+'.inc'),d/(lib+'.a')],
                           env=dict(os.environ, INCLUDE=str(fork/'include')), cwd=d, check=True)
        subprocess.run([fasmg,"-iInclude 'fasm2.inc'",app/'fasm/setjmp.asm',d/'setjmp.o'],
                       env=dict(os.environ, INCLUDE=str(fork/'include')), cwd=d, check=True)
        compile_sdk_tools()
        raise SystemExit(0)

    # Use the same target compiler and archive writer as the guest. Keep
    # generated fasm2 inputs so a normal build needs no host C compiler.
    subprocess.run([args.clang,'-DK64_HOST','-std=c11','-O2',app/'tiny_libmaker.c',
                    '-o','libmaker'],cwd=d,check=True)
    def sdk_library(name,units,extra=()):
        if args.sdk_library and name!=args.sdk_library:
            return
        objects=[]
        for unit,source in units.items():
            (d/(unit+'.c')).write_text(source)
            subprocess.run([d/'host',f'-Werror -Iinclude -c {unit}.c'],cwd=d,check=True)
            objects.append(unit+'.o')
        objects.extend(extra)
        archive='lib'+name+'.a'
        subprocess.run([d/'libmaker','rcs',archive,*objects],cwd=d,check=True)
        blob=(d/archive).read_bytes()
        assert blob[:10]==b'!<arch>\n/ ' and struct.unpack_from('>I',blob,68)[0]>0
        if name=='tcc':
            count=struct.unpack_from('>I',blob,68)[0]
            exported=set(blob[72+4*count:68+int(blob[56:66])].rstrip(b'\0').split(b'\0'))
            api=set(re.findall(rb'\b(tcc_[a-z_]+)\(',(app/'source/libtcc.h').read_bytes()))
            assert len(api)==19 and api==exported, api^exported
        if name in ('c','sound','img','network','console','box_lib','http'):
            if name=='sound':
                symbols=args.source/'contrib/sdk/sources/sound/symbols'
                names={line.split()[-1] for line in symbols.read_bytes().splitlines() if line.strip()}
            else:
                symbols=src.parent/'bin/lib'/('libc.def' if name=='c' else name+'.def')
                rows=symbols.read_bytes().split(b'EXPORTS',1)[1].splitlines()
                names={row.split(b';',1)[0].strip() for row in rows}-{b''}
                if name=='http':
                    names.remove(b'prefix')
                if name=='c':
                    assert len(names)==175, sorted(names)
                if name=='box_lib':
                    assert len(names)==95, sorted(names)
            count=struct.unpack_from('>I',blob,68)[0]
            exported=set(blob[72+4*count:68+int(blob[56:66])].split(b'\0'))
            assert names and names<=exported, names-exported
            if args.check:
                print('PASS',archive,len(names),'upstream entry points in the symbol index')
        lines=['; Generated by tools/gen-ktcc.py from '+', '.join(units)+' for '+archive]
        for offset in range(0,len(blob),48):
            lines.append('db '+','.join(map(str,blob[offset:offset+48])))
        output='\n'.join(lines)+'\n'
        target=app/'lib'/('lib'+name.lower()+'.inc')
        if args.check:
            if target.read_text()!=output:
                raise SystemExit(f'{target} differs from generated output')
        else:
            target.parent.mkdir(exist_ok=True)
            target.write_text(output)
        if args.sdk_library:
            raise SystemExit(0)

    sdk_library('gb',{'gb':(app/'gb.c').read_text()})
    sdk_library('network',{'network':network_source,'socket':(app/'socket.c').read_text()})
    sdk_library('SDL',{'sdl':sdl_source})
    sdk_library('sound',{'sound':(app/'sound.c').read_text()})
    # libc.def also covers sockets, the console, math and context switching.
    # Keep each optional unit separate for clients also using the split archives.
    # Export the legacy data alias at the actual errno offset in crt.o, so
    # external ELF linkers need no knowledge of the KTCC startup aliases.
    if args.sdk_library in (None, 'c'):
        subprocess.run([fasmg,"-iInclude 'fasm2.inc'",'-iK64_ARCHIVE_CONTEXT = 1',
                        app/'fasm/setjmp.asm',d/'setjmp.o'],
                       env=dict(os.environ,INCLUDE=str(fork/'include')),cwd=d,check=True)
        libc_runtime = runtime + '\nextern int __errno __attribute__((weak,alias("errno")));\n'
        sdk_library('c',{'crt':libc_runtime,'crtmain':crtmain,'dlfcn':loader,'gui':gui,
                         'directory':directory,'descriptors':descriptors,'pipe':pipe_source,'timefmt':fmt,
                         'ftw':ftw, 'alloc':alloc, **text_units, **commands, 'console':(app/'console.c').read_text(), 'socket':(app/'socket.c').read_text(),
                         'math':math_source}, ['setjmp.o'])
    sdk_library('m',{'math':math_source})
    for name in ('box_lib','img','console','http'):
        units={name:(app/(name+'.c')).read_text()}
        if name=='box_lib':
            for widget in ('tree_list','menubar','filebrowser','tooltip','t_edit','ted_ui','ted_syntax'):
                units[widget]=(app/(widget+'.c')).read_text()
            # Use the same 7-Zip SDK and KPCK decoder as the KPack application.
            decoder=args.source/'contrib/other/kpm/7z'
            for header in ('7zTypes.h', 'LzmaDec.h'):
                shutil.copyfile(decoder/header,d/header)
            shutil.copyfile(root/'user/kpack/filters.h',d/'filters.h')
            code=(decoder/'LzmaDec.c').read_text().replace('#include "Precomp.h"','')
            code=code.replace('#include <stdio.h>', '#define printf(...) ((void)0)')
            units['ted_kpck']=code+'\n'+(root/'user/kpack/decoder.c').read_text()+'\n'+(app/'ted_kpck.c').read_text()
        sdk_library(name,units)
    sdk_library('shell',{'shell':shell_source})
    subprocess.run([fasmg,"-iInclude 'fasm2.inc'",app/'fasm/alloca.asm',d/'alloca.o'],
                   env=dict(os.environ,INCLUDE=str(fork/'include')),cwd=d,check=True)
    sdk_library('tcc1',{'conversions':conversions},['alloca.o'])
    shutil.copytree(app/'source',d/'compiler')
    for name in ('platform.h','platform.c','main.c','image.h','run.h','arrays.h','ldscript.h','outputs.h','publish.h','object.c','def.c','module.c','embed.c'):
        shutil.copyfile(app/name,d/'compiler'/name)
    shutil.copyfile(app/'source/libtcc.h',d/'include/libtcc.h')
    sdk_library('tcc',{'embed':'#include "compiler/embed.c"\n'})
    shutil.copyfile(src/'tests/libtcc_test.c',d/'libtcc_test.c')
    subprocess.run([fasmg,"-iInclude 'fasm2.inc'",app/'fasm/setjmp.asm',d/'setjmp.o'],
                   env=dict(os.environ,INCLUDE=str(fork/'include')),cwd=d,check=True)
    subprocess.run([d/'host','-Iinclude -L. libtcc_test.c -ltcc setjmp.o -o libtest.bin'],cwd=d,check=True)
    compile_sdk_tools()
    # The samples embed KTCC's runtime. Refresh them on CRT changes even
    # when the external archive and upstream sources have not changed.
    clients = d/'mbed-clients'
    clients.mkdir()
    shutil.copytree(app/'mbedtls/include',clients/'include')
    shutil.copytree(app/'include',clients/'sdk')
    shutil.copyfile(d/'libnetwork.a',clients/'libnetwork.a')
    subprocess.run([fasmg,"-iInclude 'fasm2.inc'",app/'lib/libmbedtls.inc',clients/'libmbedtls.a'],
                   env=dict(os.environ, INCLUDE=str(fork/'include')),cwd=clients,check=True)
    sample_build = runpy.run_path(str(root/'tools/gen-ktcc-mbedtls.py'))
    sample_build['build_clients'](d/'host',clients,args.check)
    bootstrap_native(root, d/'native', d/'host', args.clang, args.check)
    compile_client('reclevel')
    compile_client('drv_test')
    compile_client('backy')
    for filename in ('flpybird.c', 'images.h'):
        original = args.source/'programs/games/flpybird'/filename
        local = app.parent/'flpybird'/filename
        if original.read_bytes() != local.read_bytes():
            raise SystemExit(f'{local} differs from the upstream input')
    shutil.copyfile(app.parent/'flpybird/images.h', d/'images.h')
    compile_client('flpybird')
    (d/'images.h').unlink()
    compile_client('binclock','bcc_lib','binclock.inc')
    if args.check:
        # The CLI snapshot embeds the C runtime. Catch a stale copy before
        # the longer guest transaction and journal-recovery checks run.
        subprocess.run([sys.executable, '-B', app/'sqlite/build.py', '--check',
                        '--source', args.source, '--host', d/'host'], check=True)
        original_pascal = args.source/'programs/develop/XDPascal/xdpk/projects2025'
        check_pascal_tinygl(original_pascal.parent/'units/TinyGL.pas', pascal/'tinygl.inc')
        check_native_units(original_pascal.parent/'units', pascal/'native/units')
        check_native_tinygl(original_pascal.parent/'units/TinyGL.pas',
                            pascal/'native/units/TinyGL.pas', app.parent/'tinygl/exports.inc')
        installed=json.loads((app.parent/'desktop-manifest.json').read_text())
        examples=pascal/'examples'
        originals={f.name for f in original_pascal.glob('*.pas')}
        assert originals=={f.name for f in examples.glob('*.pas')}
        for name in sorted(originals|{'background.png'}):
            path='/KOLIBRIOS/DEVELOP/XDPASCAL/PROJECTS2025/'+name.upper()
            assert installed[path]=='user/xdpk/examples/'+name,path
            assert (examples/name).read_bytes()==(original_pascal/name).read_bytes(),name
        for example in sorted(examples.glob('*.pas')):
            shutil.copyfile(example,d/example.name)
            subprocess.run([d/'host','--xdpk',example.name],cwd=d,check=True)
            verify(example.stem+'.kex')
        demos = pascal/'projects2026'
        upstream = original_pascal.parent/'projects2026'
        assert {p.name for p in demos.glob('*.pas')}=={p.name for p in upstream.glob('*.pas')}
        for example in sorted(demos.glob('*.pas')):
            path='/KOLIBRIOS/DEVELOP/XDPASCAL/PROJECTS2026/'+example.name.upper()
            assert installed[path]=='user/xdpk/projects2026/'+example.name,path
            assert example.read_bytes()==(upstream/example.name).read_bytes(),example
            shutil.copyfile(example,d/example.name)
            for flags in ('', ' -nosmart'):
                subprocess.run([d/'host','--xdpk',example.name+flags],cwd=d,check=True)
                verify(example.stem+'.kex')
        rush = (d/'XDRUSH.pas').read_bytes()
        saved = verify('XDRUSH.kex')
        for original, invalid in ((b'$56, $B8, $37', b'$56, $B8, $38'),
                                  (b'$8B, $4C, $24, $08', b'$8B, $4C, $24, $0C'),
                                  (b'NoteBuf: Pointer', b'NoteBuf: Integer'),
                                  (b'ModeVal: Integer', b'ModeVal: Pointer')):
            assert rush.count(original)==1
            (d/'invalid.pas').write_bytes(rush.replace(original, invalid))
            result = subprocess.run([d/'host','--xdpk','invalid.pas -o XDRUSH.kex'],
                                    cwd=d,capture_output=True)
            assert result.returncode==1 and b'error:' in result.stderr, result
            assert (d/'XDRUSH.kex').read_bytes()==saved
        print('PASS 2026 projects, i386 wrapper signatures and output preservation')
        for source in sorted((pascal/'examples/Compiler').glob('*.pas')):
            # The upstream backend emits i386 instructions. Its Pascal port
            # uses explicit 32-bit target sizes in Common and Parser.
            if source.stem not in ('Common','Parser'):
                assert source.read_bytes()==(original_pascal/'Compiler'/source.name).read_bytes(), source
            shutil.copyfile(source,d/source.name)
        subprocess.run([d/'host','--xdpk','XDPK.pas -o cross.kex'],cwd=d,check=True)
        verify('cross.kex')
        for unit in sorted((pascal/'units').glob('*.pas')):
            assert unit.read_bytes()==(original_pascal.parent/'units'/unit.name).read_bytes(), unit
        (d/'useunit.pas').write_text("program Test; uses SysUtils; begin WriteLn(IntToStr(21)) end.")
        subprocess.run([d/'host','--xdpk','useunit.pas -nosmart'],cwd=d,check=True)
        verify('useunit.kex')
        saved=verify('hello.kex')
        for bad in ('program p; uses unknown; begin end.',
                    'program p; var a: array[-2..2] of integer; begin a[3]:=0 end.',
                    'program p; begin WriteLn(#256) end.',
                    'program p; begin {unfinished',
                    'program p; begin end. trailing',
                    'program p; begin '+('('*100)+'0'+(')'*100)+' end.',
                    'program p; begin end.\\0'):
            (d/'bad.pas').write_bytes(bad.encode())
            result=subprocess.run([d/'host','--xdpk','bad.pas -o hello.kex'],cwd=d,capture_output=True)
            assert result.returncode==1 and b'error:' in result.stderr, result
            assert (d/'hello.kex').read_bytes()==saved
        print('PASS XD Pascal original samples, diagnostics and output preservation')
        shutil.copyfile(root/'tests/stage2-desktop/ktcc-thread-stack.c',d/'stack.c')
        subprocess.run([d/'host','-Werror -Iinclude stack.c -o stack.bin'],cwd=d,check=True)
        verify('stack.bin')
        # Mirror data/Tupfile.lua's sample paths and check the complete C
        # inventory of the supplied 32-bit checkout, including subdirectories.
        original=src.parent/'libc.obj/samples'
        samples=sorted(f.relative_to(original).with_suffix('').as_posix()
                       for f in original.rglob('*.c'))
        manifest=json.loads((app.parent/'desktop-manifest.json').read_text())
        # Reconstruct the same include tree that will be installed on
        # FAT32. Compile from this tree, never from Clang's build folder.
        kit=d/'kit'
        kit.mkdir()
        base='/KOLIBRIOS/DEVELOP/TCC/SOURCE'
        for path,source in manifest.items():
            if path==base:
                shutil.copytree(root/source,kit,dirs_exist_ok=True)
            elif path.startswith(base+'/'):
                shutil.copyfile(root/source,kit/path[len(base)+1:].lower())
        for mode in ('', '-DXDPK_FRONTEND', '-DCMM_FRONTEND'):
            subprocess.run([d/'host',f'-Werror -nostdlib -Iinclude {mode} -c kit/bootstrap.c -o boot.o'],
                           cwd=d,check=True)
            assert (d/'boot.o').read_bytes()[:6]==b'\x7fELF\x02\x01'
        print('PASS guest C compiler sources and both language frontends')
        shipped={p.split('/SAMPLES/')[1].lower()[:-2]:v for p,v in manifest.items()
                 if p.startswith('/KOLIBRIOS/DEVELOP/TCC/SAMPLES/') and p.endswith('.C')}
        assert set(samples)==set(shipped),sorted(set(samples)^set(shipped))
        def sample_links(script):
            links={}
            for line in script.read_text().splitlines():
                tokens=line.split()
                flags=[word for word in tokens if word.startswith('-l')]
                if flags:
                    source,=[word for word in tokens if word.endswith('.c')]
                    links[source.split('/samples/')[-1]]=flags
            return links
        original_links=sample_links(original/'build_all.sh')
        assert original_links and sample_links(app/'build_all.sh')==original_links
        includes=src.parent/'libc.obj/include'
        for group in ('','sys','clayer'):
            headers=sorted((includes/group).glob('*.h'))
            for header in headers:
                filename=header.relative_to(includes).as_posix()
                path='/KOLIBRIOS/DEVELOP/TCC/INCLUDE/'+filename.upper()
                assert manifest[path]=='user/ktcc/include/'+filename,filename
            print('PASS all',len(headers),'upstream',group or 'top-level','header paths')
        shutil.copyfile(root/'tests/stage2-desktop/ktcc-headers.c',d/'headers.c')
        subprocess.run([d/'host','-Werror -Iinclude -c headers.c'],cwd=d,check=True)
        for sample in samples+['tiny_libmaker']:
            if sample in shipped:
                assert shipped[sample]=='user/ktcc/'+sample+'.c',sample
            shutil.copyfile(app/(sample+'.c'),d/'sample.c')
            subprocess.run([d/'host','-Werror -Iinclude sample.c -o sample.bin'],cwd=d,check=True)
            image=verify('sample.bin')
            # stat() is also used by Tiny Libmaker to reject output/input aliases.
            needs_directory = sample in ('stdio_test','dir_example','defgen','tiny_libmaker')
            assert (b'File exists' in image)==needs_directory,sample
            if sample=='thread_work': assert b'Create thread!' in image
            if sample=='basic_gui': assert b'POP pressed' in image
        print('PASS all',len(samples),'upstream KTCC C samples and desktop paths')
        # Mirror the TinyCC compiler's own examples in addition to the
        # separate Kolibri libc.obj sample tree. Resolve every public
        # tcclib.h function, even ones the five examples never call.
        sdk='/KOLIBRIOS/DEVELOP/TCC/'
        for header in ('tcclib.h','dlfcn.h','xmmintrin.h','emmintrin.h','tmmintrin.h','smmintrin.h'):
            assert manifest[sdk+'INCLUDE/'+header.upper()]=='user/ktcc/include/'+header
        examples=sorted((src/'examples').glob('*.c'))
        assert len(examples)==5
        for original in examples:
            path=app/'examples'/original.name
            assert manifest[sdk+'EXAMPLES/'+path.name.upper()]==str(path.relative_to(root))
            if path.name in ('ex1.c','ex3.c','ex5.c'):
                assert path.read_bytes()==original.read_bytes()
            shutil.copyfile(path,d/'example.c')
            subprocess.run([d/'host','-Iinclude example.c -o example.bin'],cwd=d,check=True)
            verify('example.bin')
        api=re.findall(r'^[A-Za-z][^();\n]*?\b([a-z_][a-z_0-9]*)\([^;]*\);',
                       (src/'tcclib.h').read_text(),re.M)
        assert len(set(api))==47 and 'fdopen' in api and 'vasprintf' in api
        (d/'tcclib.c').write_text('#include <tcclib.h>\nvoid *api[]={'+
            ','.join('(void *)&'+fn for fn in api)+'};\nint main(void){return !api[0];}\n')
        for flags in ('',' -L. -lc'):
            subprocess.run([d/'host','-Werror -Iinclude tcclib.c -o api.bin'+flags],cwd=d,check=True)
            verify('api.bin')
        print('PASS TinyCC examples and all',len(api),'tcclib.h functions')
        for probe in ('socket','sdl','sound','sdl-audio','dialog','tmpdisk','libimg','gb','http',
                      'buf2d','inputbox','box-archive','img-archive','console-archive','stream-scan'):
            shutil.copyfile(root/f'tests/stage2-desktop/ktcc-{probe}.c',d/'probe.c')
            lib={'gb':'gb','socket':'network','sdl':'SDL','sound':'sound','sdl-audio':'SDL -lsound',
                 'box-archive':'box_lib','img-archive':'img','console-archive':'console -lm -lc',
                 'stream-scan':'c'}.get(probe)
            options=' -L. -l'+lib if lib else ''
            subprocess.run([d/'host','-Werror -Iinclude probe.c -o probe.bin'+options],cwd=d,check=True)
            verify('probe.bin')
        shutil.copyfile(root/'tests/stage2-desktop/ktcc-msgbox.c',d/'msgcheck.c')
        subprocess.run([d/'host','-Werror -Iinclude msgcheck.c -o msgcheck.bin'],cwd=d,check=True)
        assert b'\x0f\x05\x0f\x0b' in verify('msgcheck.bin')
        shutil.copyfile(root/'tests/stage2-desktop/ktcc-math.c',d/'mathcheck.c')
        subprocess.run([d/'host','-Werror -Iinclude mathcheck.c -o mathcheck.bin'],cwd=d,check=True)
        assert b'math OK' in verify('mathcheck.bin')
        shutil.copyfile(app/'hello.c', d/'hello.c')
        subprocess.run([d/'host','-Iinclude -DLIMIT=20 hello.c -o hello.bin'],cwd=d, check=True)
        # The date formatter should appear only for consumers of that unit.
        assert b'Wednesday\0' not in verify('hello.bin')
        # Including GUI declarations alone must not pull in the window runtime.
        for prefix in ('', '#include <math.h>\n', '#include <sys/ksys.h>\n',
                       '#include <clayer/network.h>\n', '#include <SDL.h>\n'):
            (d/'plain.c').write_text(prefix+'int main(void){return 0;}')
            subprocess.run([d/'host','-Werror -Iinclude plain.c -o plain.bin'],cwd=d,check=True)
            if not prefix:
                plain = verify('plain.bin')
            else:
                assert verify('plain.bin') == plain
        shutil.copyfile(root/'tests/stage2-desktop/ktcc-streams.c',d/'streams.c')
        subprocess.run([d/'host','-Werror -Iinclude streams.c -o streams.bin'],cwd=d,check=True)
        assert b'Wednesday\0' in verify('streams.bin')
        shutil.copyfile(app.parent/'tinybasic/TinyBasic.c',d/'basic.c')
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
        # Store each unit without the startup or runtime. Check resolution
        # both between two objects and with a source following an object.
        for command in ('-c library.c', '-c "main source.c" -o main.o',
                        'main.o library.o -o linked.bin',
                        'library.o "main source.c" -o mixed.bin'):
            subprocess.run([d/'host',command],cwd=d,check=True)
        verify('linked.bin')
        verify('mixed.bin')
        (d/'detail.h').write_text('#define VALUE (BASE + 2)\n')
        (d/'expand.c').write_text('#include "detail.h"\n/* keep this */\nint main(void){return VALUE;}\n')
        def host(command):
            return subprocess.run([d/'host',command],cwd=d,capture_output=True,check=True).stdout
        # All installed generated definitions must parse together. Unused
        # common names such as version need no conflict resolution.
        defs=sorted(set(value for name,value in manifest.items()
                        if name.startswith('/KOLIBRIOS/DEVELOP/TCC/LIB/') and name.endswith('.DEF')))
        if all((root/path).is_file() for path in defs):
            for path in defs:
                shutil.copyfile(root/path,d/Path(path).name)
            (d/'noimports.c').write_text('int main(void){return 0;}')
            host('noimports.c '+' '.join(Path(path).name for path in defs)+' -o none.bin')
            verify('none.bin')
            print('PASS KTCC parsing',len(defs),'native module definitions together')
        # Exercise guest link layouts with the upstream compiler on the host.
        # A DLL has no main, and can itself import other K64 libraries.
        (d/'unicode.def').write_bytes(b'LIBRARY unicode.obj\r\nEXPORTS\r\nutf8.count_codepoints\r\n')
        for stem in ('math','main'):
            shutil.copyfile(root/f'tests/stage2-desktop/ktcc-shared-{stem}.c', d/f'mod-{stem}.c')
        host('-c -fPIC mod-math.c')
        host('-shared -MD -o mod.k64 mod-math.o -L. -lunicode')
        mod=(d/'mod.k64').read_bytes()
        magic,size,nexp,rw,span,relocs,end,ndep,nimp=struct.unpack_from('<8s8I',mod)
        assert (magic,size,nexp,ndep,nimp)==(b'K64LIB03',len(mod),2,1,1)
        assert end<rw<size<span<=65536 and relocs and rw%4096==0
        assert b'/LIB/unicode.K64\0' in mod[:end] and b'utf8.count_codepoints\0' in mod[:end]
        assert b'./unicode.def' in (d/'mod.d').read_bytes()
        definition=(d/'mod.def').read_bytes()
        assert definition.splitlines()[-2:]==[b'advance',b'balance']
        host('-Werror -Iinclude mod-main.c mod.def -o use.bin')
        app_import=(d/'use.bin').read_bytes()
        magic,header,start,flags,deps,count,end,unused=struct.unpack_from('<8sIIQIIII',app_import)
        assert (magic,header,flags,deps,count,unused)==(b'K64APP01',40,3,1,3,0)
        assert start==((end+15)&~15)+40 and end<=4096
        for i in range(count):
            slot,index,name=struct.unpack_from('<III',app_import,44+i*12)
            assert index==0 and 44+12*count<=name<end and slot%8==0 and app_import[slot:slot+8]==bytes(8)
        # Reject incompatible input and malformed metadata before publishing.
        for bad in ('LIBRARY bad\nEXPORTS\na @256 NONAME\n', 'LIBRARY bad\nEXPORTS\nf=x\nf=y',
                    'LIBRARY /lib/../x\nEXPORTS\nf', 'LIBRARY bad\nEXPORTS\nbad\0name'):
            (d/'invalid.def').write_bytes(bad.encode())
            result=subprocess.run([d/'host','mod-math.o -shared -o mod.k64 invalid.def unicode.def'],
                                  cwd=d,capture_output=True)
            assert result.returncode==1 and (d/'mod.k64').read_bytes()==mod and (d/'mod.def').read_bytes()==definition
        print('PASS KTCC shared ELF64 input, K64 imports and module output protection')
        assert host('-dumpversion').strip()==b'0.9.26'
        expanded=host('-E -DBASE=40 expand.c')
        assert b'detail.h' in expanded and b'keep this' not in expanded and b'(40 + 2)' in expanded
        host('-E -P -C -DBASE=40 expand.c -o expand.i')
        result=(d/'expand.i').read_bytes()
        assert b'keep this' in result and b'#' not in result and b'(40 + 2)' in result
        host('expand.i -o expand.bin')
        verify('expand.bin')
        host('-c -MD -DBASE=40 expand.c library.c')
        assert 'library.c' in (d/'library.d').read_text()
        deps=(d/'expand.d').read_text()
        assert deps.startswith('expand.o:') and 'expand.c' in deps and 'detail.h' in deps
        host('-MD -MF deps.mk "main source.c" library.o -o app.bin')
        assert 'main\\ source.c' in (d/'deps.mk').read_text()
        app_image=verify('app.bin')
        def member(name,data):
            header=f'{name:16}{0:<12}{0:<6}{0:<6}{"100644":8}{len(data):<10}`\n'.encode()
            assert len(header)==60
            return header+data+(b'\n' if len(data)%2 else b'')
        magic=b'!<arch>\n'
        payload=member('library.o/',(d/'library.o').read_bytes())
        (d/'all.a').write_bytes(magic+payload)
        host('main.o all.a -o all.bin')
        verify('all.bin')
        # A second copy of main must stay unreferenced. Use a GNU name
        # table with odd size to exercise ar padding and ELF alignment.
        longnames=member('//',b'long_library_name.o/\n')
        names=b'calc\0answer\0main\0'
        start=8+len(member('/',bytes(16)+names))+len(longnames)
        index=struct.pack('>4I',3,start,start,start+len(payload))+names
        archive=magic+member('/',index)+longnames+payload+member('main.o/',(d/'main.o').read_bytes())
        (d/'libtest.a').write_bytes(archive)
        host('main.o -Lmissing -L . -ltest -MD -o fromlib.bin')
        verify('fromlib.bin')
        assert './libtest.a' in (d/'fromlib.d').read_text()
        for bad in (archive[:-1],archive[:72]+bytes(4)+archive[76:],
                    magic+member('/',b'\xff'*4),magic+member('/',index[:-1])):
            (d/'bad.a').write_bytes(bad)
            result=subprocess.run([d/'host','main.o bad.a -o app.bin'],cwd=d,capture_output=True)
            assert result.returncode==1 and b'invalid static archive' in result.stderr, result
            assert (d/'app.bin').read_bytes()==app_image
        for command in ('-L. -ltest main.o','main.o -lmissing','-c libtest.a',
                        'main.o -L. -ltest -o LIBTEST.A'):
            result=subprocess.run([d/'host',command],cwd=d,capture_output=True)
            assert result.returncode==1 and b'error:' in result.stderr, result
            assert (d/'libtest.a').read_bytes()==archive
        for command in ('-E -o DETAIL.H expand.c','-MD -MF detail.h -c expand.c',
                        '-MD -MF app.bin -o app.bin hello.c','-E -c hello.c',
                        '-MF file.d hello.c','-E -o expand.i bad-input.c'):
            result=subprocess.run([d/'host',command],cwd=d,capture_output=True)
            assert result.returncode==1 and b'error:' in result.stderr, result
            assert (d/'detail.h').read_text()=='#define VALUE (BASE + 2)\n'
            assert (d/'app.bin').read_bytes()==app_image
            assert b'keep this' in (d/'expand.i').read_bytes()
        obj=(d/'main.o').read_bytes()
        assert obj[:7]==b'\x7fELF\x02\x01\x01' and struct.unpack_from('<HH',obj,16)==(1,62)
        assert b'__k64_start' not in obj and b'calc\0' in obj
        shoff=struct.unpack_from('<Q',obj,40)[0]
        sections=list(struct.iter_unpack('<IIQQQQIIQQ',obj[shoff:]))
        rela=next(sh for sh in sections if sh[1]==4)
        assert struct.unpack_from('<q',obj,rela[4]+16)[0]==-4
        for kind in (10,11):
            narrow=bytearray(obj)
            struct.pack_into('<I',narrow,rela[4]+8,kind)
            (d/'bad.o').write_bytes(narrow)
            result=subprocess.run([d/'host','bad.o library.o -o app.bin'],cwd=d,capture_output=True)
            assert result.returncode==1 and b'exceeds 32 bits' in result.stderr, result
            assert (d/'app.bin').read_bytes()==app_image
        for off,fmt,value in ((4,'B',1),(18,'H',3),(40,'Q',2**64-8),(62,'H',65535),
                              (rela[4],'Q',2**64-1),(rela[4]+12,'I',0xffffffff),
                              (shoff+64*sections.index(rela)+44,'I',0xffffffff)):
            bad=bytearray(obj)
            struct.pack_into('<'+fmt,bad,off,value)
            (d/'bad.o').write_bytes(bad)
            result=subprocess.run([d/'host','bad.o library.o -o app.bin'],cwd=d,capture_output=True)
            assert result.returncode==1 and b'invalid ELF64 object' in result.stderr, result
            assert (d/'app.bin').read_bytes()==app_image
        for command in ('-c library.c hello.c -o app.bin','-c main.o -o app.bin',
                        'main.o library.o library.o -o app.bin','main.o -o app.bin'):
            result=subprocess.run([d/'host',command],cwd=d,capture_output=True)
            assert result.returncode==1 and b'error:' in result.stderr, result
            assert (d/'app.bin').read_bytes()==app_image
        for source in ('int main( {', 'int missing(void); int main(void){return missing();}',
                       'char bad[0x10000001]; int main(void){return bad[0];}'):
            (d/'bad.c').write_text(source)
            result = subprocess.run([d/'host','bad.c -o app.bin'],cwd=d,capture_output=True)
            assert result.returncode == 1 and b'error:' in result.stderr, result
            assert (d/'app.bin').read_bytes()==app_image
        result = subprocess.run([d/'host','hello.c -o ./HELLO.C'],cwd=d,capture_output=True)
        assert result.returncode == 1 and b'would replace' in result.stderr, result
    generate_core(d)
