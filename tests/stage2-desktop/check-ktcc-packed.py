#!/usr/bin/env python3
"""Check packed KTCC records against the original clayer types and Clang's AMD64 ABI."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']

LAYOUT = br'''
#define PACKED __attribute__((__packed__))
#define OFF(T, field) ((unsigned long)&((T*)0)->field)
typedef struct { unsigned char tag; unsigned long data; } PACKED Packet;
typedef struct { unsigned char tag; unsigned short data; } PACKED Tiny;
typedef struct { unsigned char tag; unsigned words[2]; } PACKED Words;
typedef struct { unsigned data; unsigned char tag; } PACKED Reg;
typedef struct { Reg regs[2]; } Repeated;
typedef struct { unsigned char tag; Packet child; } Outer;
typedef struct { unsigned char tag; union { int x; unsigned char bytes[4]; }; long n; } PACKED Flat;
struct __attribute__((packed)) Prefix { unsigned char tag; unsigned long data; };
struct Tail { char tag; unsigned n; unsigned char bytes[]; } __attribute__((packed));
struct Explicit { char tag; long data; } __attribute__((packed,aligned(8)));
struct Member {
    char tag;
    unsigned short x __attribute__((aligned(4))), y;
    char last;
} PACKED;
struct Pointer { char tag; Packet *ptr; };
#pragma pack(push,2)
struct Pair { char tag; int data; };
#pragma pack(pop)
struct Normal { char tag; int data; };
_Static_assert(sizeof(Packet)==9 && _Alignof(Packet)==1, "postfix");
_Static_assert(sizeof(struct Prefix)==9 && _Alignof(struct Prefix)==1, "prefix");
_Static_assert(sizeof(Tiny)==3 && sizeof(Words)==9 && sizeof(Reg)==5, "small");
_Static_assert(sizeof(Outer)==10 && sizeof(Repeated)==10, "nested packed layouts");
_Static_assert(sizeof(Flat)==13 && _Alignof(Flat)==1, "anonymous union");
_Static_assert(sizeof(struct Tail)==5 && _Alignof(struct Tail)==1, "flexible tail");
_Static_assert(sizeof(struct Explicit)==16 && _Alignof(struct Explicit)==8, "explicit alignment");
_Static_assert(sizeof(struct Member)==12 && _Alignof(struct Member)==4, "member alignment");
_Static_assert(sizeof(struct Pointer)==16 && _Alignof(struct Pointer)==8, "pointer to typedef");
_Static_assert(sizeof(struct Pair)==6 && _Alignof(struct Pair)==2, "pragma");
_Static_assert(sizeof(struct Normal)==8 && _Alignof(struct Normal)==4, "pragma restored");
Packet alter(int a, Packet p, int b);
Tiny small(Tiny p);
Reg change(Reg p);
unsigned long sum(Words w, Outer o, Repeated r, struct Pair p, int n);
'''

SOURCE = LAYOUT + br'''
Packet alter(int a, Packet p, int b) {
    p.tag += a;
    p.data += b;
    return p;
}
Tiny small(Tiny p) { p.data += p.tag; return p; }
Reg change(Reg p) { p.data += p.tag; return p; }
unsigned long sum(Words w, Outer o, Repeated r, struct Pair p, int n) {
    return o.child.data + o.tag + w.words[0] + w.words[1] +
           r.regs[0].data + r.regs[1].data + p.data + n;
}
'''

MAIN = LAYOUT + br'''
static Packet records[2]={{4,0x1934567800000000UL},{23,0x92abcdef00000100UL}};
static Flat flat={2,17,0x123456780000002aL};
int main(void) {
    Packet p;
    Reg a={37,5};
    Tiny b={2,40};
    Words w={0,{1,2}};
    Outer o={3,{5,0x1000000000000000UL}};
    Repeated r={{{4,5},{6,7}}};
    struct Pair v={8,9};
    if (OFF(Packet,data)!=1 || OFF(struct Prefix,data)!=1 || OFF(Flat,n)!=5) return 1;
    if (OFF(struct Member,x)!=4 || OFF(struct Member,y)!=6 || OFF(struct Member,last)!=8) return 2;
    if (OFF(struct Tail,bytes)!=5 || OFF(struct Explicit,data)!=1) return 3;
    if (OFF(struct Pointer,ptr)!=8 || OFF(struct Pair,data)!=2 || OFF(struct Normal,data)!=4) return 4;
    if (flat.x!=17 || flat.bytes[0]!=17 || flat.n!=0x123456780000002aL) return 5;
    if ((char *)&records[1].data-(char *)records!=10) return 6;
    p=alter(7,records[1],42);
    if (p.tag!=30 || p.data!=0x92abcdef0000012aUL || records[1].tag!=23) return 7;
    a=change(a);
    if (a.data!=42 || a.tag!=5) return 8;
    b=small(b);
    if (b.data!=42 || b.tag!=2) return 9;
    if (sum(w,o,r,v,17)!=0x100000000000002aUL) return 10;
    return 42;
}
'''

VARARGS = LAYOUT + br'''
#include <stdarg.h>
static int read_packet(int count, ...) {
    va_list ap;
    va_start(ap,count);
    Packet p=va_arg(ap,Packet);
    int tail=va_arg(ap,int);
    va_end(ap);
    return p.data==0x100000000000000aUL && tail==40 ? p.tag+tail : 1;
}
int main(void) {
    Packet p={2,0x100000000000000aUL};
    return read_packet(2,p,40);
}
'''

EMBED = br'''
#include <libtcc.h>
int main(void) {
    TCCState *s=tcc_new();
    if (!s || tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
        tcc_compile_string(s,"typedef struct {char t; long n;} __attribute__((packed)) P;"
                             "_Static_assert(sizeof(P)==9 && _Alignof(P)==1,\"layout\");"
                             "long f(P p){return p.n+p.t;}") ||
        tcc_relocate(s,TCC_RELOCATE_AUTO)) return 1;
    typedef struct { char t; long n; } __attribute__((packed)) P;
    P p={2,40};
    long (*f)(P)=tcc_get_symbol(s,"f");
    int n=f?f(p):2;
    tcc_delete(s);
    return n;
}
'''


def clayer():
    # Pull the actual typedefs without the unrelated 32-bit DLL imports.
    headers = suite['REFERENCE']/'libc.obj/include/clayer'
    source = b'#include <stdint.h>\ntypedef unsigned color_t;\n'
    for filename, names in [('buf2d.h', ('buf2d_struct',)),
                            ('boxlib.h', ('scrollbar', 'option_box', 'pathview')),
                            ('msgbox.h', ('msgbox',))]:
        path = headers/filename
        if not path.is_file():
            return None  # The sparse checkout can omit the original SDK.
        data = path.read_bytes()
        for name in names:
            suffix = (' '+name+';').encode()
            end = data.index(suffix) + len(suffix)
            source += data[data.rindex(b'typedef struct', 0, end):end] + b'\n'
    return source + br'''
#define OFF(T,f) ((unsigned long)&((T*)0)->f)
_Static_assert(sizeof(buf2d_struct)==25 && _Alignof(buf2d_struct)==1,"buf2d");
_Static_assert(sizeof(option_box)==48 && _Alignof(option_box)==1,"option");
_Static_assert(sizeof(scrollbar)==88 && _Alignof(scrollbar)==1,"scroll");
_Static_assert(sizeof(pathview)==48 && _Alignof(pathview)==1,"path");
_Static_assert(sizeof(msgbox)==3078 && _Alignof(msgbox)==1,"message");
int main(void) {
    char text[]="64";
    pathview row[2];
    row[1].text_pointer=text;
    if (OFF(buf2d_struct,width)!=12 || OFF(buf2d_struct,color_bit)!=24) return 1;
    if (OFF(option_box,text)!=32 || OFF(scrollbar,ar_offset)!=84) return 2;
    if (OFF(pathview,text_pointer)!=28 || OFF(pathview,work_area_pointer)!=36 ||
        OFF(pathview,temp_text_length)!=44) return 3;
    if (OFF(msgbox,top_stack)!=3074) return 4;
    return row[1].text_pointer==text && row[1].text_pointer[1]=='4' ? 42 : 5;
}
'''


def check(work, binary, host):
    sdk = suite['SDK']
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p: f for p, f in files.items() if p.startswith(sdk+'SOURCE')
             or p in (sdk+'BOOT.TXT', sdk+'LIB/LIBTCC.A')}
    clang = [os.environ.get('CLANG', 'clang'), '-target', 'x86_64-unknown-linux-gnu',
             '-std=gnu11', '-ffreestanding', '-O0', '-fPIC', '-x', 'c', '-c', '-', '-o', '-']
    inputs = {'packet.c': SOURCE, 'main.c': MAIN, 'embed.c': EMBED, 'va.c': VARARGS,
              'ref.o': subprocess.check_output(clang, input=SOURCE),
              'client.o': subprocess.check_output(clang, input=MAIN),
              'bad.c': b'struct S {char a[2147483647]; long b;} __attribute__((packed));'}
    cases = [
        ('ref.o -run main.c', 42), ('packet.c -run main.c', 42),
        ('-c packet.c -o /packet.o', 0), ('packet.o -run main.c', 42),
        ('-r packet.o client.o -o /combo.o', 0), ('combo.o -o /abi.bin', 0), ('!/abi.bin', 42),
        ('-run va.c', 42), ('-Wl,--whole-archive -ltcc -run embed.c', 42),
        ('@'+sdk+'BOOT.TXT -o /self.bin', 0), ('!/self.bin -c packet.c -o /self.o', 0),
        ('self.o -run main.c', 42), ('-c bad.c -o /packet.o', 1),
    ]
    original = clayer()
    if original:
        inputs['clayer.c'] = original
        inputs['original.o'] = subprocess.check_output(clang, input=original)
        cases.extend([('-run clayer.c', 42), ('original.o -o /orig.bin', 0), ('!/orig.bin', 42)])
    for name, data in inputs.items():
        (work/name).write_bytes(data)
        extra['/'+name] = work/name
    if host:
        subprocess.run([host, '-c packet.c -o host.o'], cwd=work, check=True)
        extra['/host.o'] = work/'host.o'
        cases.append(('host.o -run main.c', 42))
    results = suite['run_batch'](work, binary, extra, [cmd for cmd, _ in cases], memory=256)
    for (cmd, expected), (rc, log) in zip(cases, results):
        assert rc == expected, (cmd, rc, log[:500])
        if expected == 1:
            assert b'aggregate too large' in log, (cmd, log[:500])
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    assert disk.read('/packet.o') == disk.read('/self.o')
    if host:
        assert disk.read('/packet.o') == (work/'host.o').read_bytes()
    print('PASS', len(cases), 'packed record cases including Clang ABI, libtcc and self-hosting')
    if original:
        print('PASS original buf2d, scrollbar, option_box, pathview and msgbox layouts')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--host', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-packed.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), args.host and args.host.resolve())
