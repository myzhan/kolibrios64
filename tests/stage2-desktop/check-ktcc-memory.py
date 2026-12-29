#!/usr/bin/env python3
"""Check GNU memory and string builtins in KTCC, self-hosted KTCC and libtcc."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']

SOURCE = br'''
/* No string.h prototypes are required. */
_Static_assert(__builtin_types_compatible_p(__typeof__(__builtin_strlen("")), unsigned long), "LP64");
_Static_assert(__builtin_types_compatible_p(__typeof__(__builtin_memchr("",0,1)), void *), "pointer");
_Static_assert(__builtin_types_compatible_p(__typeof__(__builtin_memcpy((void*)1,"",1)), void *), "destination");
_Static_assert(__builtin_types_compatible_p(__typeof__(__builtin_memcmp("","",1)), int), "comparison");
_Static_assert(__builtin_strlen("word" "s\0extra")==5, "concatenation");
_Static_assert(__builtin_strlen(&"abcdef"[4])==2, "offset");
_Static_assert(__builtin_strcmp("a\0b","a\0c")==0, "string terminator");
_Static_assert(__builtin_memcmp("a\0b","a\0c",3)<0, "binary comparison");
_Static_assert(__builtin_memcmp("\xff","\x01",1)>0, "unsigned byte");
static char *found=__builtin_memchr("ab\0cd",'c',5);
static void *missing=__builtin_memchr("abcd",'d',3);
static char global[]="abcdefgh";
static int visits;
static char *once(char *p) { ++visits; return p; }
static unsigned long width(void) { ++visits; return 5; }
void *move_bytes(void *dst, const void *src, unsigned long n) {
    return __builtin_memmove(dst,src,n);
}
unsigned long length(const char *s) { return __builtin_strlen(s); }
int check(char *buffer, const char *src, unsigned long n) {
    /* Local names do not capture compiler-generated libc calls. */
    int memcpy=1, strlen=1;
    if (found[0]!='c' || found[1]!='d' || missing) return 1;
    if (__builtin_memset(buffer,0x1ff,n+2)!=buffer || (unsigned char)buffer[0]!=255) return 2;
    if (__builtin_memcpy(once(buffer),once((char*)src),width())!=buffer || visits!=3) return 3;
    if (__builtin_memcmp(src,buffer,n)!=0 || (unsigned char)buffer[n]!=255) return 4;
    if (__builtin_memchr(buffer,0x1ff,n+2)!=buffer+n || __builtin_memchr(src,0x1ff,n)) return 5;
    if (__builtin_strlen(once(buffer))!=4 || visits!=4) return 6;
    if (__builtin_strcmp(src,buffer) || __builtin_strcmp(src,"abcd")<=0) return 7;
    if (sizeof(__builtin_memcpy(once(buffer),src,n))!=8 || visits!=4) return 8;
    global[3]=0;
    if (__builtin_strlen(global)!=3 || __builtin_memcmp(global,"abc\0efgh",8)) return 9;
    if (move_bytes(buffer+1,buffer,n)!=buffer+1 || __builtin_strcmp(buffer,"aaxcd")) return 10;
    if (move_bytes(buffer,buffer+1,n)!=buffer || __builtin_strcmp(buffer,"axcd")) return 11;
    if (__builtin_memcpy(buffer,src,0)!=buffer || __builtin_memset(buffer,1,(0))!=buffer) return 12;
    if (__builtin_memcmp(buffer,src,0) || __builtin_memchr(src,'a',0)) return 13;
    return 40+memcpy+strlen;
}
'''
MAIN = br'''
int check(char *, const char *, unsigned long);
void *move_bytes(void *, const void *, unsigned long);
unsigned long length(const char *);
int main(void) {
    char buffer[16];
    char initial[]="axcd";
    if (length(initial)!=4 || move_bytes(buffer, initial, 5)!=buffer) return 14;
    return check(buffer, initial, 5);
}
'''
EMBED = br'''
#include <libtcc.h>
int main(void) {
    TCCState *s=tcc_new();
    if (!s || tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
        tcc_compile_string(s,"char *find(char *out, const char *s) {"
                             "unsigned long n=__builtin_strlen(s);"
                             "__builtin_memcpy(out,s,n);"
                             "return __builtin_memchr(out,42,n);}") ||
        tcc_relocate(s,TCC_RELOCATE_AUTO)) return 1;
    char *(*find)(char *,const char *)=tcc_get_symbol(s,"find");
    char out[8];
    int n=find && find(out,"123*abc")==out+3 && out[6]=='c' ? 42 : 2;
    tcc_delete(s);
    return n;
}
'''
FOLD = br'''
/* No runtime imports for operations on literals. */
int f(void) {
    return __builtin_strlen("abcdef")+__builtin_strcmp("x","x")+
           __builtin_memcmp("a\0b","a\0c",2);
}
'''
HEADER = br'''
#include <string.h>
int main(int argc, char **argv) {
    char dst[16];
    int n=argc>0 ? 4 : 0;
    const char *src="cat";
    if (memcpy(dst,src,n)!=dst || strcmp(src,dst)) return 1;
    if (__builtin_memcpy(dst,src,n)!=dst || __builtin_strcmp(src,dst)) return 2;
    if (__builtin_strlen(dst)!=strlen(dst) || __builtin_memchr(dst,'a',n)!=memchr(dst,'a',n)) return 3;
    return 42;
}
'''


def sdk_source():
    sdk = suite['REFERENCE'].resolve().parents[2]/'contrib/sdk'
    scroll = sdk/'samples/freetype/txview/pxdraw/context.c'
    yycopy = sdk/'sources/Mesa/mesa-10.6.0/src/glsl/glcpp/glcpp-parse.c'
    pixlib = sdk/'sources/pixlib-3/pxgl.c'
    if not all(path.is_file() for path in (scroll, yycopy, pixlib)):
        return None  # The sparse upstream checkout can omit SDK sources.
    src = scroll.read_bytes()
    move = src[src.index(b'void scroll_context('):src.index(b'static int clip_rect(')]
    src = yycopy.read_bytes()
    copy = src[src.index(b'#   define YYCOPY(Dst, Src, Count)'):src.index(b'#  else', src.index(b'__builtin_memcpy (Dst'))]
    zero = next(line for line in pixlib.read_bytes().splitlines() if b'__builtin_memset(&fb,' in line)
    return (b'typedef struct { char *buffer; int pitch,dirty; } ctx_t;\n' + move + copy + br'''
int main(void) {
    char table[]="AAAA1000BBBB2000CCCC3000";
    unsigned long from[]={1,0x10000002aUL,3}, to[3];
    struct {unsigned long width,height;} fb={100,200};
    ctx_t context={table,8,0};
''' + zero + br'''
    YYCOPY(to,from,3);
    if (fb.width || fb.height || to[1]!=0x10000002aUL || to[2]!=3) return 1;
    scroll_context(&context,1,0,2);
    if (!context.dirty || __builtin_strcmp(table,"AAAA1000AAAA1000BBBB2000")) return 2;
    context.dirty=0;
    scroll_context(&context,0,1,2);
    return context.dirty && !__builtin_strcmp(table,"AAAA1000BBBB2000BBBB2000") ? 42 : 3;
}
''')


def check(work, binary, host):
    sdk = suite['SDK']
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p: f for p, f in files.items() if p.startswith(sdk+'SOURCE')
             or p in (sdk+'BOOT.TXT', sdk+'LIB/LIBTCC.A')}
    clang = [os.environ.get('CLANG', 'clang'), '-target', 'x86_64-unknown-linux-gnu',
             '-std=gnu11', '-ffreestanding', '-O0', '-fPIC', '-x', 'c', '-c', '-', '-o', '-']
    inputs = {'mem.c': SOURCE, 'main.c': MAIN, 'embed.c': EMBED, 'fold.c': FOLD, 'hdr.c': HEADER,
              'ref.o': subprocess.check_output(clang, input=SOURCE),
              'client.o': subprocess.check_output(clang, input=MAIN)}
    invalid = ['__builtin_memcpy(p,p)', '__builtin_memmove(2,p,4)', '__builtin_memset(p,p,4)',
               '__builtin_memcmp(p,p,p)', '__builtin_memchr(p,0,4,0)',
               '__builtin_strlen()', '__builtin_strcmp(p,3)']
    for i, call in enumerate(invalid):
        inputs[f'bad{i}.c'] = ('void f(char *p){'+call+';}').encode()
    cases = [
        ('ref.o -run main.c', 42), ('mem.c -run main.c', 42),
        ('-Werror -c mem.c -o /mem.o', 0), ('mem.o -run main.c', 42),
        ('-r mem.o client.o -o /combo.o', 0), ('combo.o -o /abi.bin', 0), ('!/abi.bin', 42),
        ('-c fold.c -o /fold.o', 0), ('-Wl,--whole-archive -ltcc -run embed.c', 42),
        ('@'+sdk+'BOOT.TXT -o /self.bin', 0), ('!/self.bin -c mem.c -o /self.o', 0),
        ('self.o -run main.c', 42),
        *[(f'-c bad{i}.c -o /mem.o', 1) for i in range(len(invalid))],
        ('mem.o -run main.c', 42), ('-static -Werror -o /hdr.bin hdr.c', 0), ('!/hdr.bin', 42),
    ]
    original = sdk_source()
    if original:
        inputs['sdk.c'] = original
        cases.append(('-run sdk.c', 42))
    for name, data in inputs.items():
        (work/name).write_bytes(data)
        extra['/'+name] = work/name
    if host:
        subprocess.run([host, '-c mem.c -o host.o'], cwd=work, check=True)
        extra['/host.o'] = work/'host.o'
        cases.append(('host.o -run main.c', 42))
    results = suite['run_batch'](work, binary, extra, [cmd for cmd, _ in cases], memory=256)
    for (cmd, expected), (rc, log) in zip(cases, results):
        assert rc == expected, (cmd, rc, log[:500])
        if expected == 1:
            assert b'error:' in log, (cmd, log[:500])
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    obj = disk.read('/mem.o')
    assert obj == disk.read('/self.o') and b'__builtin_' not in obj
    if host:
        assert obj == (work/'host.o').read_bytes()
    fold = disk.read('/fold.o')
    for name in (b'memcmp', b'strlen', b'strcmp'):
        assert name+b'\0' not in fold
    print('PASS', len(cases), 'GNU memory builtin cases including Clang ABI, libtcc and self-hosting')
    if original:
        print('PASS original FreeType scroll_context, Mesa YYCOPY and Pixlib clear')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--host', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-memory.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), args.host and args.host.resolve())
