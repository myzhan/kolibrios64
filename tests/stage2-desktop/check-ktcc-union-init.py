#!/usr/bin/env python3
"""Exercise TinyCC aggregate initialization across flattened anonymous unions."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
LIB = '/KOLIBRIOS/DEVELOP/TCC/LIB/'

SOURCE = r'''
#include <stdio.h>
#include <string.h>
#include <assert.h>
#define NDEBUG
#include <assert.h>
typedef union {
    unsigned char bytes[18];
    struct { unsigned char name[8], value[4], metadata[6]; } symbol;
} Entry;
static_assert(sizeof(Entry)==18, "packed object symbol");
typedef struct { Entry object; const Entry *aux; const char *name; long id; } Record;
typedef struct { long first, second; } Pair;
static int calls;
static Pair make(long n) {
    ++calls;
    Pair p={n, n+1};
    return p;
}
static int copy_values(void) {
    const Entry item={{1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18}};
    Record r={item, &item, "object", 0x100000037L};
    if (memcmp(&r.object,&item,sizeof item) || r.aux!=&item ||
        strcmp(r.name,"object") || r.id!=0x100000037L) return 9;
    Record a[2]={{.object=(*r.aux), .id=13},r};
    if (a[0].object.bytes[17]!=18 || a[0].aux || a[0].name ||
        a[0].id!=13 || a[1].id!=r.id || a[1].aux!=r.aux) return 10;
    Pair p={41,42};
    Pair arr[]={p, make(43), *(const Pair *)&p, (Pair){45,46}};
    static_assert(sizeof(arr)==4*sizeof(Pair),"inferred length");
    if (calls!=1 || arr[0].second!=42 || arr[1].second!=44 ||
        arr[2].second!=42 || arr[3].first!=45) return 11;
    /* Brace elision descends into the first member only when needed. */
    struct { struct { Pair pair; long key; } sub; int tail; } nested={make(47),49,50};
    struct { struct { long x[2]; int z; } sub; int tail; } flat={(++calls),52,53,54};
    struct { struct { char name[5]; int i; } sub; int tail; } text={"abc",55,56};
    if (calls!=3 || nested.sub.pair.second!=48 || nested.sub.key!=49 ||
        nested.tail!=50 || flat.sub.x[0]!=3 || flat.sub.x[1]!=52 ||
        flat.sub.z!=53 || flat.tail!=54 || strcmp(text.sub.name,"abc") ||
        text.sub.i!=55 || text.tail!=56) return 12;
    return 0;
}
struct pair {
    int prefix;
    union {
        struct { unsigned x, y; };
        unsigned short rect[4];
        struct { int first, second, third; };
    };
    const char *label;
    int tail;
};
static struct pair cases[] = {
    {1, 2, 3, "one", 4},
    {.first=5, 6, 7, "two", 8},
    {.rect={9,0,10,0}, "three", 11}
};
struct nested {
    union {
        struct {
            union { struct { int x,y; }; int coords[2]; };
            int middle;
            union { int low; struct { int first,second; }; };
        };
        int alias[5];
    };
    int end;
};
static struct nested n = {12,13,14,15,16};
struct bits {
    unsigned a:3,b:5;
    union { unsigned c:4; unsigned d:4; };
    unsigned tail;
};
static struct bits bits = {2,3,4,5};
int main(void) {
    struct pair local={20,21,22,"local",23};
    struct nested other={.x=24,25,26, .first=27,28,29};
    struct { union { int a; short b; } named; int tail; } ordinary={{31},32};
    if (cases[0].prefix!=1 || cases[0].x!=2 || cases[0].y!=3 ||
        strcmp(cases[0].label,"one") || cases[0].tail!=4) return 1;
    if (cases[1].first!=5 || cases[1].second!=6 || cases[1].third!=7 ||
        strcmp(cases[1].label,"two") || cases[1].tail!=8) return 2;
    if (cases[2].x!=9 || cases[2].y!=10 || strcmp(cases[2].label,"three") ||
        cases[2].tail!=11) return 3;
    if (n.x!=12 || n.y!=13 || n.middle!=14 || n.low!=15 || n.end!=16) return 4;
    if (bits.a!=2 || bits.b!=3 || bits.c!=4 || bits.tail!=5) return 5;
    if (local.prefix!=20 || local.x!=21 || local.y!=22 ||
        strcmp(local.label,"local") || local.tail!=23) return 6;
    if (other.x!=24 || other.y!=25 || other.middle!=26 || other.first!=27 ||
        other.second!=28 || other.end!=29) return 7;
    if (ordinary.named.a!=31 || ordinary.tail!=32) return 8;
    int rc=copy_values();
    if (rc) return rc;
    puts("union layout OK");
    return 0;
}
'''
EXCESS = 'struct { union { int x; struct { int a,b; }; }; int tail; } bad={1,2,3};\n'


MISMATCH = '''struct A {int x;}; struct B {int x;};
int main(void) {
    struct A a={1};
    struct {struct B b;} wrong={a};
    return wrong.b.x;
}
'''


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN','/PROGRAMS/TERM.BIN','/PROGRAMS/TCC.BIN',LIB+'LIBC.A')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or p in paths}
    manifest['/CRT.O'] = files[LIB+'CRT0.O']
    for name, source in (('U.C',SOURCE), ('BAD.C',EXCESS), ('OTHER.C',MISMATCH)):
        (work/name).write_text(source)
        manifest['/'+name] = work/name
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest,include_roms=False)[0])
    art = work/'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)
        for flags in ('/u.c', '-nostdlib /crt.o /u.c -lc'):
            run(f'tcc -Werror {flags} -o /u.bin')
            line('TCC: /u.bin')
            line('[Program exited] Status 0')
            ui.key('esc')
            run('term --exec /u.bin')
            line('union layout OK')
            line('[Program exited] Status 0')
            ui.key('esc')
            print('PASS', flags, 'static and automatic aggregates, designators, bitfields, nested unions and whole-object copies')
        run('tcc -c /bad.c')
        line('/bad.c:1: error: too many field init')
        line('[Program exited] Status 1')
        ui.key('esc')
        run('tcc -c /other.c')
        line('/other.c:4: error: incompatible aggregate initializer')
        line('[Program exited] Status 1')
        print('PASS excess union initializer and incompatible record rejected')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-union-init.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
