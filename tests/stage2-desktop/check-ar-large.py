#!/usr/bin/env python3
"""Exercise large native ELF64 archives and GNU ar response files under QEMU."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ar = runpy.run_path(str(HERE/'check-ar.py'))
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
sections = runpy.run_path(str(HERE/'check-ktcc-archives.py'))['sections']
ROOT = suite['ROOT']
SIZE = 9*1024*1024+256*1024+3
LONG = 'large_elf64_payload.o'
AR = '!/programs/ar.bin '
PACKED = 'KPCK'+'raw member bytes'*4096

# The batch uses a minimal 34 MiB disk. Inspect and unlink the intermediate
# partial link before extracting the library to make room for its replacement.
PROBE = r'''
#include <stdio.h>
#include <string.h>
#include <stdint.h>
typedef struct {
    uint32_t name, type;
    uint64_t flags, addr, offset, size;
    uint32_t link, info;
    uint64_t align, entsize;
} Section;
static unsigned char buf[65536], other[65536];
static int partial(void) {
    FILE *f=fopen("/partial.o","rb");
    uint64_t off;
    uint16_t count;
    Section s;
    if(!f || fread(buf,1,64,f)!=64 || memcmp(buf,"\177ELF\2",5)) return 1;
    memcpy(&off,buf+40,8);
    memcpy(&count,buf+60,2);
    if(fseek(f,off,SEEK_SET)) return 2;
    for(unsigned i=0;i<count;i++) {
        if(fread(&s,sizeof s,1,f)!=1) return 3;
        if(s.type!=1 || s.size!=PAYLOAD_SIZE || (s.flags&3)!=3) continue;
        if(fseek(f,s.offset,SEEK_SET) || fread(buf,1,3,f)!=3 ||
           buf[0]!=73 || buf[1]!=29 || buf[2]!=61) return 4;
        if(fseek(f,s.offset+s.size-1,SEEK_SET) || fgetc(f)!=0) return 5;
        if(fclose(f) || remove("/partial.o")) return 6;
        return 0;
    }
    return 7;
}
int main(int argc,char **argv) {
    if(argc==1) return partial();
    FILE *a=fopen("/src/LONG_NAME","rb"), *b=fopen("/LONG_NAME","rb");
    if(!a || !b) return 8;
    unsigned length=0;
    for(;;) {
        size_t n=fread(buf,1,sizeof buf,a);
        if(fread(other,1,sizeof other,b)!=n || memcmp(buf,other,n)) return 9;
        length+=n;
        if(n!=sizeof buf) break;
    }
    if(length<=PAYLOAD_SIZE || ferror(a) || ferror(b)) return 10;
    return fclose(a) || fclose(b);
}
'''


def check(work, bin_dir):
    manifest = fixture_manifest(suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {'/PROGRAMS/AR.BIN': manifest['/PROGRAMS/AR.BIN']}
    sources = {
        '/src/data.c': f'unsigned char payload[{SIZE}]={{73,29,61}};\n',
        '/src/seed.c': 'int answer(void) { return 42; }\n',
        '/check.c': PROBE.replace('PAYLOAD_SIZE', str(SIZE)).replace('LONG_NAME', LONG),
        '/run.c': 'int answer(void); int main(void){ return answer()!=42; }\n',
        '/src/first note.txt': 'abc',
        '/src/packed.dat': PACKED,
        '/src/second note.txt': 'test',
        '/build.rsp': 'rcS "/lib.a"\r\n@/in.rsp @/empty.rsp @/notes.rsp /src/packed.dat\n',
        '/empty.rsp': '\n\t  ',
        '/in.rsp': ' '*4800+f"'/src/{LONG}'\t/src/seed.o",
        '/notes.rsp': '"/src/first note.txt" /src/second\\ note.txt',
        '/loop.rsp': '@/next.rsp',
        '/next.rsp': '@/./LOOP.RSP',
        '/broken.rsp': "'/src/first note.txt",
        '/nul.rsp': '/src/seed.o\0bad',
        '/many.rsp': 'seed.o '*2049,
        '/pick.rsp': f"xv /lib.a '{LONG}'",
        '/guard.rsp': 'x /guard.a guard.rsp',
        '/guard.a': (ar['MAGIC']+ar['member']('guard.rsp/', b'protected')+
                     ar['member']('@literal/', b'ordinary member')).decode(),
    }
    for i, (name, data) in enumerate(sources.items()):
        path = work/f'source-{i}'
        path.write_bytes(data.encode())
        extra[name] = path
    errors = {
        AR+'q /lib.a @/loop.rsp': b'recursive response',
        AR+'q /lib.a @/broken.rsp': b'invalid response',
        AR+'q /lib.a @/nul.rsp': b'NUL in response',
        AR+'d /lib.a @/many.rsp': b'too many arguments',
        AR+'@/GUARD.RSP': b'would replace response file',
        AR+'q /lib.a'+(' /src/'+LONG)*6: b'archive too large',
    }
    cases = [
        (f'-c /src/data.c -o /src/{LONG}', 0),
        ('-c /src/seed.c -o /src/seed.o', 0),
        ('/check.c -o /check.bin', 0),
        (AR+'@/build.rsp', 0),
        (AR+'t /lib.a', 0),
        (AR+'s /lib.a', 0),
        (AR+'tv /lib.a', 0),
        ('-r -u payload /lib.a -o /partial.o', 0),
        ('!/check.bin', 0),
        ('/run.c /lib.a -o /run.bin', 0),
        ('!/run.bin', 0),
        (AR+'t /guard.a @literal', 0),
        *((cmd, 1) for cmd in errors),
        (AR+'@/pick.rsp', 0),
        ('!/check.bin compare', 0),
    ]
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _ in cases], memory=512)
    outputs = {}
    for (cmd, expected), (status, out) in zip(cases, results, strict=True):
        assert status == expected, (cmd, status, out[:512])
        outputs[cmd] = out
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    obj = read('/src/'+LONG)
    assert obj[:5] == b'\x7fELF\x02' and len(obj) > SIZE
    payload = sections(obj)['.data'][1]
    assert payload[5] == SIZE
    assert obj[payload[4]:payload[4]+SIZE] == bytes([73,29,61])+bytes(SIZE-3)
    assert read('/'+LONG) == obj
    records, index = ar['inspect'](read('/lib.a'))
    assert records == [(LONG, obj), ('seed.o', read('/src/seed.o')),
                       ('first note.txt', b'abc'), ('second note.txt', b'test'),
                       ('packed.dat', PACKED.encode())]
    assert index == [('payload', LONG), ('answer', 'seed.o')], index
    assert outputs[AR+'t /lib.a'].splitlines() == [n.encode() for n, _ in records]
    assert outputs[AR+'tv /lib.a'].splitlines() == [
        f'{len(data)} {n}'.encode() for n, data in records]
    assert outputs[AR+'@/pick.rsp'].splitlines() == [f'x - {LONG}'.encode()]
    print(f'PASS guest KTCC {len(obj)}-byte ELF64, ar rcS/t/s/tv/x, byte comparison and partial link')
    print('PASS executable linked against small member beyond 9 MiB, correct symbol directory offsets')
    assert outputs[AR+'t /guard.a @literal'].splitlines() == [b'@literal']
    assert read('/guard.rsp') == sources['/guard.rsp'].encode()
    for cmd, msg in errors.items():
        assert msg in outputs[cmd], (cmd, outputs[cmd])
    print('PASS nested response files, quoting, escapes, size and invalid-input rollback')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ar-large.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
