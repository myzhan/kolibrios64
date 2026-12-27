#!/usr/bin/env python3
"""Read legacy KolibriOS COFF and native ELF64 tables, then import through KTCC."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE / 'check-ktcc-upstream.py'))
ROOT = suite['ROOT']
UPSTREAM = ROOT.parent / 'kolibrios/data/common/lib'
TOOL = '!/PROGRAMS/OBJ2DEF.BIN '
LEGACY = {
    'iconv': 'START version iconv_open iconv',
    'kmenu': ('START version kmenu_init kmenu_set_font kmainmenu_draw kmainmenu_dispatch_cursorevent '
              'kmainmenu_get_height ksubmenu_new ksubmenu_delete ksubmenu_draw ksubmenu_add '
              'ksubmenu_set_items_margin ksubmenu_set_items_padding kmenuitem_new kmenuitem_delete '
              'kmenuitem_draw kmenuitem_get_preffered_width kmenuitem_get_preffered_height '
              'kmenuitem_enable kmenuitem_disable kmenuitem_show kmenuitem_hide'),
    'pixlib': ('START version CreatePixmap DestroyPixmap LockPixmap UnlockPixmap GetPixmapPitch '
               'CreateHatch CreateMonoBrush DestroyBrush ClearPixmap Line DrawRect FillRect Blit '
               'TransparentBlit BlitAlpha'),
    'string': ('lib_pointer_library string.format string.extension string.cpy string.cat '
               'string.rtrim string.ltrim string.trim string.upper string.lower string.len'),
}
CLIENT = b'''extern unsigned long utf8_count_codepoints(const char *);
int main(void) { return 6*utf8_count_codepoints("Kolibri"); }
'''
SOURCE = b'''
struct Pair { const char *name; void (*value)(void); };
static void fn(void) {}
static const char names[] = "skip:utf8.count_codepoints";
const struct Pair EXPORTS[] = {{names+5,fn},{"utf8.validate",fn},{0,0}};
'''
LARGE = b'''
struct Pair { const char *name; void (*value)(void); };
static void fn(void) {}
static const struct {
    unsigned char prefix[9*1024*1024+33];
    char name[32];
} resource = {{1}, "utf8.count_codepoints"};
const struct Pair _EXPORTS[] = {
    {resource.name,fn}, {"decorated@8",fn}, {"EXPORTS",fn}, {"test;alias",fn}, {0,0}
};
'''


def definition(name, exports):
    return ('LIBRARY '+name+'\n\nEXPORTS\n'+'\n'.join(exports)+'\n').encode()


def overflow():
    # A real COFF overflow record precedes 65536 address relocations.
    # Both initial pointers have zero inline addends. All names are unique.
    n = 32768
    names = [f'service{i:05}' for i in range(n)]
    strings = b''.join(name.encode()+b'\0' for name in names)
    table = bytearray(16*(n+1))
    records = bytearray(struct.pack('<IIH', 2*n+1, 0, 0))
    for i in range(n):
        struct.pack_into('<Q', table, i*16, i*13)
        records.extend(struct.pack('<IIHIIH', i*16, 1, 1, i*16+8, 2, 1))
    blob = table+strings
    start = 60+len(blob)
    header = struct.pack('<HHIIIHH', 0x8664, 1, 0, start+len(records), 3, 0, 0)
    section = struct.pack('<8sIIIIIIHHI', b'.data', 0, 0, len(blob), 60, start,
                          0, 65535, 0, 0xc1100040)
    symbols = b''.join(struct.pack('<8sIhHBB', label, value, 1, 0, 2, 0) for label, value in
                       ((b'EXPORTS', 0), (b'names', len(table)), (b'entry', 0)))
    return header+section+blob+records+symbols+struct.pack('<I', 4), names


def check(work, bin_dir, require_upstream):
    files = fixture_manifest(suite['builder'], ROOT / 'user/desktop-manifest.json')
    extra = {k: files[k] for k in ('/PROGRAMS/OBJ2DEF.BIN', '/LIB/UNICODE.K64')}

    def put(name, data):
        path = work / name
        path.write_bytes(data)
        extra['/'+name] = path

    def compile_object(name, target, source):
        path = work / name
        subprocess.run([os.getenv('CLANG', 'clang'), '-target', target, '-ffreestanding', '-O0',
                        '-x', 'c', '-', '-c', '-o', path], input=source, check=True)
        extra['/'+name] = path
        return path.read_bytes()

    put('main.c', CLIENT)
    put('unit.c', SOURCE)
    huge, names = overflow()
    put('many.obj', huge)
    for name, target in [('win.obj', 'x86_64-windows-msvc'), ('linux.o', 'x86_64-linux-gnu')]:
        raw = compile_object(name, target, LARGE)
        assert raw.index(b'utf8.count_codepoints') > 9*1024*1024
    compile_object('legacy.obj', 'i686-windows-msvc', SOURCE)

    # These malformed copies share a destination with a successful KTCC
    # translation. Wrong relocation kind, invalid section range and missing
    # terminator must all leave that writable definition untouched.
    elf = compile_object('source.o', 'x86_64-linux-gnu', SOURCE)
    section = runpy.run_path(str(HERE / 'check-ktcc-archives.py'))['sections'](elf)
    rela = next(h for _, h in section.values() if h[1] == 4 and h[5] >= 24*4)
    errors = []
    for pos, value in [(rela[4]+8, 2), (rela[4]+12, 0xffffffff), (rela[4]+16, 0x7fffffff),
                       (section['.symtab'][0]+24, 0xffffffff), (rela[4]+24, 0)]:
        bad = bytearray(elf)
        struct.pack_into('<I', bad, pos, value)
        errors.append(bad)
    symbols = section['.symtab'][1]
    for i in range(symbols[4], symbols[4]+symbols[5], 24):
        if struct.unpack_from('<Q', elf, i+16)[0] == 48:
            truncated = bytearray(elf)
            struct.pack_into('<Q', truncated, i+16, 32)
            errors.append(truncated)
            break
    else:
        raise AssertionError('missing sized EXPORTS')
    for i, bad in enumerate(errors):
        put(f'bad{i}.obj', bad)
        put(f'bad{i}.o', elf)
    cases = [
        (TOOL+'-verbose', 0),
        (TOOL+'--library', 1),
        ('-c /unit.c -o /unit.o', 0),
        (TOOL+'/unit.o --library /lib/unicode.k64 -v', 0),
        ('/main.c /unit.def -o /proof.bin', 0), ('!/proof.bin', 42),
        (TOOL+'--library /lib/unicode.k64 /win.obj /linux.o', 0),
        ('/main.c /linux.def -o /proof2.bin', 0), ('!/proof2.bin', 42),
        (TOOL+'/legacy.obj /many.obj /lib/unicode.k64', 0),
        ('/main.c /lib/unicode.def -o /proof3.bin', 0), ('!/proof3.bin', 42),
    ]
    for i in range(len(errors)):
        cases.append((TOOL+f'/bad{i}.o /bad{i}.obj', 1))
    upstream = [name for name in LEGACY if (UPSTREAM / (name+'.obj')).is_file()]
    if require_upstream and len(upstream) != len(LEGACY):
        raise FileNotFoundError(UPSTREAM)
    if upstream:
        for name in upstream:
            extra['/'+name+'.obj'] = UPSTREAM / (name+'.obj')
        cases.append((TOOL+' '.join('/'+s+'.obj' for s in upstream), 0))

    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _ in cases], memory=128)
    for (cmd, expected), (status, log) in zip(cases, results):
        assert status == expected, (cmd, expected, status, log)
    assert b'No input file names supplied' in results[0][1]
    assert b'Wrote /unit.def' in results[3][1]
    read = suite['fat']['Fat32']((work / 'disk.img').read_bytes(), long_names=True).read
    basic = ['utf8.count_codepoints', 'utf8.validate']
    assert read('/UNIT.DEF') == definition('/lib/unicode.k64', basic)
    assert read('/LEGACY.DEF') == definition('/legacy.obj', basic)
    rich = ['utf8.count_codepoints', '"decorated@8"', '"EXPORTS"', '"test;alias"']
    assert read('/LINUX.DEF') == read('/WIN.DEF') == definition('/lib/unicode.k64', rich)
    print('PASS KTCC ELF64, >9 MiB Clang ELF64 and AMD64 COFF, i386, decorated exports')
    print('PASS KTCC linked and executed through object and native library definitions')
    assert read('/MANY.DEF') == definition('/many.obj', names)
    for i in range(len(errors)):
        assert read(f'/BAD{i}.DEF') == definition(f'/bad{i}.o', basic)
    print('PASS 32768 exports, 65536 relocations, invalid tables and write protection')
    for name in upstream:
        assert read('/'+name+'.def') == definition('/'+name+'.obj', LEGACY[name].split())
    if upstream:
        print('PASS upstream packed i386 libraries', ', '.join(upstream))
    else:
        print('SKIP upstream KPCK objects unavailable')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--require-upstream', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-obj2def-objects.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.require_upstream)
