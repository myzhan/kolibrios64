#!/usr/bin/env python3
"""Build the original RGB class and exercise SPHINX methods and exchange in the guest."""
import argparse
from pathlib import Path
import re
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
CMM = '/KOLIBRIOS/DEVELOP/C--/C--'


CLIENT = r'''
#ifndef CMM_USER_RGB
#error must use the source-defined RGB class
#endif
#include "..\lib\collection.h"
?define LOW_BITS 01010101b

struct Counter {
    dword sum;
    collection_int items;
    void add();
    void pair();
    dword read();
    void clear();
    dword shadow();
} total;

void Counter::add(dword n)
{
    items.add(n);
    sum+=n;
}
void Counter::pair(dword x,y)
{
    add(x);
    add(y);
}
dword Counter::read()
{
    EAX=sum;
    EAX+=items.get_last();
}
void Counter::clear()
{
    items.drop();
    sum=0;
}
dword Counter::shadow(dword sum)
{
    RETURN sum;
}

void message(char *s) {
    k64_write(s,strlen(s));
    k64_write("\r\n",2);
}

void main()
{
    _rgb x,y;
    x.DwordToRgb(0x123456);
    y.SetRgb(0xfe,0xcd,0xab);
    IF (x.r!=0x12) || (x.g!=0x34) || (x.b!=0x56) exit(11);
    IF (y.RgbToDword()!=0xfecdab) exit(12);
    rgb.DwordToRgb(MixColors(x.RgbToDword(),y.RgbToDword(),128));
    IF (rgb.RgbToDword()!=0x878080) exit(13);
    message("source RGB methods OK");

    Counter other=0;
    total.pair(10,20);
    other.pair(6,7);
    IF (total.read()!=50) || (other.read()!=20) || (total.shadow(7)!=7) exit(21);
    IF (total.sum!=30) || (other.sum!=13) exit(22);
    other.clear();
    total.clear();
    IF (total.sum!=0) || (other.sum!=0) exit(23);
    message("receivers and scopes OK");

    char text[]="pq=rs";
    addr val=#text+5;
    addr fixeq=#text+2;
    DSBYTE[val-1] >< DSBYTE[fixeq];
    IF (strcmp(text,"pqsr=")) exit(32);
    dword a=81,b=10;
    if (a>b) a >< b;
    IF (a!=10) || (b!=81) exit(33);
    byte data[32];
    int i=0;
    ESDWORD[#data+1]=LOW_BITS;
    DSWORD[#data+5]=1010101010101010B;
    ESQWORD[#data+7]=0x123456789abcdef0ULL;
    DSQWORD[#data+15]=0x1122334455667788ULL;
    DSQWORD[#data+7+i++*8] >< ESQWORD[#data+7+i++*8];
    IF (i!=2) || (DSDWORD[#data+1]!=85) || (ESWORD[#data+5]!=0xaaaa) exit(34);
    x.r >< y.r;
    IF (x.r!=0xfe) || (y.r!=0x12) exit(35);
    IF (strlen("101b >< Type::m()")!=17) exit(36);
    IF (CreateFile(22,#data+1,"/PROOF.BIN")) exit(37);
    message("exchange and DS ES OK");
}
'''


def memory_probe():
    """Derive all DS/ES spellings and access widths from the SPHINX compiler."""
    original = ROOT/'user/cmm_compiler/upstream'
    tokens = (original/'toka.cpp').read_text(encoding='latin1').split('char id2[ID2S][9]={')[1].split('};')[0]
    names = re.findall(r'"((?:DS|ES)[A-Z]+)"', tokens)
    sizes = (original/'tokc.cpp').read_text(encoding='latin1').split('int typesize(int vartype)')[1].split('}')[0]
    widths = {}
    for labels, width in re.findall(r'((?:case tk_\w+:\s*)+)return\s*\(?([1248])', sizes):
        for label in re.findall(r'tk_(\w+)', labels):
            widths[label.upper()] = int(width)
    assert len(set(names)) == len(names) == 18 and len(widths) == 9
    values = {
        'CHAR': ('b', -99), 'BYTE': ('B', 255), 'INT': ('h', -24011), 'WORD': ('H', 65432),
        'LONG': ('i', -7654321), 'DWORD': ('I', 3300000000), 'FLOAT': ('f', 1.25),
        'QWORD': ('Q', 0xfedcba9876543210), 'DOUBLE': ('d', -9.625),
    }
    checks = []
    expected = bytearray(b'\x55')
    for i, name in enumerate(names):
        suffix = name[2:]
        fmt, value = values[suffix]
        assert struct.calcsize('<'+fmt) == widths[suffix]
        offset = len(expected)
        literal = str(value) + ('ULL' if fmt == 'Q' else 'u' if fmt == 'I' else '')
        checks.append(f'{name}[cursor+{offset}]={literal};')
        checks.append(f'IF (sizeof({name}[cursor])!={widths[suffix]}) exit({10+i});')
        other = ('ES' if name.startswith('DS') else 'DS')+suffix
        checks.append(f'IF ({other}[cursor+{offset}]!={literal}) exit({30+i});')
        expected.extend(struct.pack('<'+fmt, value)+b'\x55')
    source = r'''
void main() {
    byte bytes[128];
    dword cursor=#bytes;
    IF (sizeof(cursor)!=8) || (cursor<=0xffffffffu) exit(1);
    memset(bytes,85,128);
    @CHECKS@
    IF (CreateFile(@SIZE@,cursor,"/typed.dat")) exit(2);
    DSFLOAT[cursor+1]=sum(1.5,-3.75);
    ESDOUBLE
        [cursor+7]=12.5;
    IF (read_at(cursor,7)!=12.5) exit(3);
    IF (ESFLOAT[cursor+1]!=-2.25) exit(4);
    ESBYTE[cursor]=7;
    int steps=0;
    DSDOUBLE[cursor+DSBYTE[cursor]+steps++] >< ESQWORD[cursor+24];
    IF (steps!=1) || (ESDOUBLE[cursor+24]!=12.5) exit(5);
    dword DSINT_suffix=73;
    IF (DSINT_suffix!=73) || (strlen("ESFLOAT[0]")!=10) exit(6);
}
float sum(float a,b)
float result;
{
    result=a+b;
    RETURN result;
}
double read_at(dword p,offset) {
    IF (sizeof(p)!=8) || (sizeof(offset)!=4) exit(7);
    RETURN DSDOUBLE[p+offset];
}
'''
    return source.replace('@CHECKS@', '\n'.join(checks)).replace('@SIZE@', str(len(expected))), expected


def check_memory(work, bin_dir):
    suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    source, expected = memory_probe()
    inputs = {'typed.c': source, 'bad.c': 'void main(){ DSINT=0; }',
              'mixed.c': 'void main(){ byte a[16]; DSFLOAT[#a] >< ESDOUBLE[#a+8]; }'}
    extra = {CMM: files[CMM]}
    for name, text in inputs.items():
        (work/name).write_text(text)
        extra['/'+name] = work/name
    compile_cmd = '!'+CMM+' -Werror -o /probe.bin /'
    commands = [compile_cmd+'typed.c', '!/probe.bin', compile_cmd+'bad.c', compile_cmd+'mixed.c', '!/probe.bin']
    results = suite['run_batch'](work, bin_dir, extra, commands)
    for cmd, (status, log), rc in zip(commands, results, (0, 0, 1, 1, 0), strict=True):
        assert status == rc, (cmd, status, log[:600])
    assert b"expected '[' after memory type" in results[2][1]
    fat = ktcc['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    image = fat.read('/probe.bin')
    assert image.startswith(b'K64APP01') and struct.unpack_from('<Q', image, 24)[0] > 0xffffffff
    assert fat.read('/typed.dat') == expected
    print('PASS all 18 SPHINX DS/ES names, signed widths, float and double, native pointers and exchange')


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    apps = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/CMM.BIN')
    manifest = {p: files[p] for p in apps}
    # cmm_apps d8a5b5d16d0b94a5c8103af1b562bc676172b529, lib/patterns/rgb.h.
    # Use its complete declarations and implementations, including MixColors.
    rgb = (ROOT / 'tools/cmm64/patterns/rgb.h').read_bytes()
    (work / 'test.c').write_bytes(rgb + b'\n' + CLIENT.encode())
    (work / 'bad.c').write_text('void main(){ byte a; a >< 1; }\n')
    manifest.update({'/TEST.C': work / 'test.c', '/BAD.C': work / 'bad.c'})
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    with setup['machine'](work / 'vm', bin_dir, disk, pcie=True):
        ui, run, line, binary = ktcc['compiler_session'](work / 'vm', disk)
        run('cmm -Werror -o /test.bin /test.c')
        line('C--: /test.bin')
        line('[Program exited] Status 0')
        ui.key('esc')
        image = binary()
        assert image.startswith(b'K64APP01')
        assert b'101b >< Type::m()' in image
        run('term --exec /test.bin')
        for text in ('source RGB methods OK', 'receivers and scopes OK', 'exchange and DS ES OK'):
            line(text)
        line('[Program exited] Status 0')
        ui.key('esc')
        fat = ktcc['Fat32'](disk.read_bytes(), long_names=True)
        assert fat.read('/PROOF.BIN') == struct.pack('<IHQQ', 85, 0xaaaa,
                                                      0x1122334455667788, 0x123456789abcdef0)
        run('cmm -o /test.bin /bad.c')
        line('[Program exited] Status 1')
        assert binary() == image
        ui.key('esc')
    print('PASS C-- stock RGB class, methods, binary suffix, exchange and DS/ES byte offsets')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-cmm-language.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
    with tempfile.TemporaryDirectory(prefix='k64-cmm-memory.', dir='/tmp') as tmp:
        check_memory(Path(tmp), args.bin_dir.resolve())
