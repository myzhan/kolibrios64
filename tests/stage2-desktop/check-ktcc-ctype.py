#!/usr/bin/env python3
"""Check KTCC's native ctype table against all 257 original libc.obj slots."""
import argparse
import os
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
LIB = '/KOLIBRIOS/DEVELOP/TCC/LIB/'


def upstream_table():
    # Run lengths of the original ctype/is.c initializer, including the
    # implicit zero tail. CI can run with only this repository checked out.
    runs = ((1,0), (9,4), (5,0x104), (18,4), (1,0x140), (15,0xd0),
            (10,0x459), (7,0xd0), (6,0x653), (20,0x253), (6,0xd0),
            (6,0x473), (20,0x073), (4,0xd0), (1,4), (128,0))
    table = [mask for count, mask in runs for _ in range(count)]
    reference = Path(os.environ.get('K64_KTCC_REFERENCE', ROOT.parent/'kolibrios/programs/develop/ktcc'))
    source = reference / 'libc.obj/source/ctype/is.c'
    if 'K64_KTCC_REFERENCE' in os.environ or source.is_file():
        init = source.read_text().split('{', 1)[1].split('}', 1)[0]
        init = re.sub(r'/\*.*?\*/', '', init, flags=re.S)
        values = [int(entry, 0) for entry in init.split(',') if entry.strip()]
        assert table == values + [0] * (257-len(values))
    return struct.pack('<257H', *table)


CLIENT = r'''
#include <stdio.h>
#include <ctype.h>
static unsigned short *table = __is;
static int (*classify[])(int) = {
    isalnum, isalpha, iscntrl, isdigit, isgraph, islower, isprint, ispunct,
    isspace, isupper, isxdigit
};
static int mask[] = {
    __ALNUM, __ALPHA, __CNTRL, __DIGIT, __GRAPH, __LOWER, __PRINT, __PUNCT,
    __BLANK, __UPPER, __XDIGIT
};
int main(void) {
    if (table != __is || sizeof(__is) != 514) return 1;
    FILE *out = fopen("/table", "wb");
    if (!out || fwrite(__is, 2, 257, out) != 257 || fclose(out)) return 2;
    for (int c=EOF; c<=255; c++) {
        for (int i=0; i<11; i++) {
            if (mask[i] != (1<<i)) return 3;
            if (classify[i](c) != (table[c+1] & mask[i])) return 4;
        }
        if (tolower(c) != (c>='A' && c<='Z' ? c+32 : c)) return 5;
        if (toupper(c) != (c>='a' && c<='z' ? c-32 : c)) return 6;
        if (!!isblank(c) != (c==' ' || c=='\t')) return 7;
        if (!!isascii(c) != (c>=0 && c<128) || toascii(c)!=(c&127)) return 8;
    }
    /* The API and direct external references must resolve to one table. */
    unsigned short saved = __is['Q'+1];
    table['Q'+1] = __DIGIT;
    int same = !isalpha('Q') && isdigit('Q')==__DIGIT && classify[3]('Q')==__DIGIT;
    __is['Q'+1] = saved;
    if (!same || isalpha('Q') != __ALPHA) return 9;
    puts("ctype table OK");
    return 0;
}
'''


def check(work, bin_dir):
    expected = upstream_table()
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    apps = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN', LIB+'LIBC.A')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or p in apps}
    (work / 'client.c').write_text(CLIENT)
    manifest.update({'/C.C': work / 'client.c', '/CRT.O': files[LIB+'CRT0.O']})
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)
        for flags in ('/c.c', '-nostdlib /crt.o /c.c -lc'):
            run(f'tcc -Werror {flags} -o /c.bin')
            line('TCC: /c.bin')
            line('[Program exited] Status 0')
            ui.key('esc')
            run('term --exec /c.bin')
            line('ctype table OK')
            line('[Program exited] Status 0')
            ui.key('esc')
            assert ktcc['Fat32'](disk.read_bytes(), long_names=True).read('/TABLE') == expected
            print('PASS', flags, '257 original ctype entries, masks, function pointers and case conversion')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ctype.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
