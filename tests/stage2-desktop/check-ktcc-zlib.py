#!/usr/bin/env python3
"""Rebuild the SDK's zlib with native KTCC, then exchange gzip members with Python."""
import argparse
import gzip
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']
gen = runpy.run_path(str(ROOT/'tools/gen-ktcc-zlib.py'))
INPUT = r'''
#include <string.h>
#include <zlib.h>
#include <stdio.h>
int main(void) {
    unsigned char buf[4096];
    gzFile f=gzopen("/python.gz","rb");
    if (!f || gzdirect(f)) return 1;
    for (int i=0;i<17;i++) {
        if (gzread(f,buf,sizeof buf)!=sizeof buf) return 2;
        for (int j=0;j<sizeof buf;j++)
            if (buf[j]!=(unsigned char)(i+j)) return 3;
    }
    if (gzgetc(f)!=-1 || !gzeof(f) || gzclose(f)!=Z_OK) return 4;
    f=gzopen("/raw.bin","rb");
    if (!f || !gzdirect(f) || gzseek(f,65536,SEEK_SET)!=65536) return 5;
    if (gzgetc(f)!=16 || gzclose(f)!=Z_OK) return 6;
    puts("Python gzip and direct read OK");
    return 0;
}
'''


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    lib, test, maker = SDK+'LIB/LIBZ.A', SDK+'ZLIB/SELFTEST.C', SDK+'TINY_LIBMAKER.C'
    extra = {p:files[p] for p in (lib, test, maker)}
    for path, source in files.items():
        if path.startswith(SDK+'ZLIB/'):
            extra[path] = source
            if path.endswith(('.C','.H')):
                extra['/zlib/'+path.split('/')[-1]] = source
    extra['/gzprint.h'] = files[SDK+'ZLIB/GZPRINT.H']
    (work/'read.c').write_text(INPUT)
    plain = bytes((i+j)&255 for i in range(17) for j in range(4096))
    (work/'raw.bin').write_bytes(plain)
    (work/'python.gz').write_bytes(gzip.compress(plain[:65519])+gzip.compress(plain[65519:]))
    extra.update({'/'+name:work/name for name in ('read.c','raw.bin','python.gz')})
    recipe = SDK+'ZLIB/BUILD.RSP'
    commands = [f'-Werror {test} -lz -o /sdk.bin','!/sdk.bin /sdk.gz',
                f'{maker} -o /maker.bin']
    units = gen['units']()
    for name in units:
        flags = gen['flags'](name)
        commands.append(f'-Werror {flags} -c zlib/{name}.c -o /{name}.o')
    commands += ['!/maker.bin rcs /local.a '+' '.join('/'+n+'.o' for n in units),
                 f'-Werror {test} /local.a -o /test.bin','!/test.bin /rebuilt.gz',
                 '-Werror /read.c /local.a -o /read.bin','!/read.bin',
                 '@'+recipe.lower()+' -MD -o /all.o',
                 f'-Werror {test} /all.o -o /all.bin', '!/all.bin /all.gz']
    results = suite['run_batch'](work, bin_dir, extra, commands, memory=256)
    for cmd, (code, log) in zip(commands, results, strict=True):
        assert code==0, (cmd, code, log[-640:])
    for i in (1,-6,-1):
        assert b'libz OK' in results[i][1], results[i]
    assert b'Python gzip and direct read OK' in results[-4][1]
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    assert fs.read('/ALL.O').startswith(b'\x7fELF\x02\x01')
    deps = fs.read('/ALL.D').upper()
    for unit in units:
        assert (SDK+'ZLIB/'+unit.upper()+'.C').encode() in deps, unit
    archive = fs.read('/LOCAL.A')
    gen['check_exports'](archive)
    assert archive == fs.read(lib), 'installed and rebuilt archives differ'
    expected = b'K64 64\n'+bytes((i*13+(i>>8))&255 for i in range(131073))+b'end'
    for path in ('/SDK.GZ','/REBUILT.GZ','/ALL.GZ'):
        assert gzip.decompress(fs.read(path)) == expected
    print('PASS zlib 1.2.8,', len(units), 'C units, 65 exports,', len(archive), 'identical bytes')
    print('PASS two-way gzip, checksums, flush, append, seek, direct and bounded formatting')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-zlib.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
