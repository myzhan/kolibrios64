#!/usr/bin/env python3
"""Exercise direct, implicit, archived and embedded newlib byte-string code."""
import argparse
from pathlib import Path
import random
import runpy
import struct
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
symbols = runpy.run_path(str(HERE/'check-ktcc-options.py'))['symbols']
inspect = runpy.run_path(str(HERE/'check-ar.py'))['inspect']
ROOT, SDK = suite['ROOT'], suite['SDK']
LIB = SDK+'LIB/'
EXPORTS = runpy.run_path(str(ROOT/'tools/ktcc_string.py'))['EXPORTS']


def samples():
    rng = random.Random(64)
    sizes = (0, 1, 2, 3, 7, 8, 15, 16, 30, 31, 32, 33, 63, 64, 127, 257)
    for i in range(2048):
        k = sizes[i % len(sizes)]
        n = rng.choice((0, k, max(k-1,0), k+1, k+31, 512))
        alphabet = (b'aA', b'abCD', b'\0aB\x80\xff', b'ABcd\x80\xff')[i//16 % 4]
        s = bytes(rng.choices(alphabet, k=n))
        a = bytes(rng.choices(alphabet, k=k))
        if n >= k and i//64 % 4 != 0:
            pos = rng.randint(0,n-k) if i//64 % 4 == 1 else n-k
            a = s[pos:pos+k]
            if i//64 % 4 == 3:
                a = a.swapcase()
        def folded(x):
            return x.partition(b'\0')[0].lower()
        yield struct.pack('<4i',n,k,s.find(a),folded(s).find(folded(a)))+s+b'\0'+a+b'\0'


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p:f for p,f in files.items() if p.upper().startswith(SDK+'NEWLIB') or
             p in (LIB+'LIBC.A', LIB+'LIBTCC.A')}
    extra['/CRT.O'] = files[LIB+'CRT0.O']
    extra['/PROBE.C'] = HERE/'ktcc-bytes.c'
    extra['/CASES'] = work/'cases'
    extra['/CASES'].write_bytes(b''.join(samples()))
    client = work/'embed.c'
    client.write_text("""#include <libtcc.h>
int main(void) {
    TCCState *s=tcc_new();
    if (!s) return 1;
    int rc=tcc_set_output_type(s,TCC_OUTPUT_EXE) ||
        tcc_add_file(s,"/probe.c",TCC_FILETYPE_C) || tcc_output_file(s,"/embedded");
    tcc_delete(s);
    return rc;
}
""")
    extra['/EMBED.C'] = client
    commands = [
        '-Werror -c /probe.c -o /probe.o',
        '/probe.o -o /implicit', '!/implicit',
        '-nostdlib /crt.o /probe.o -lc -o /archive', '!/archive',
        '-Werror @'+SDK.lower()+'newlib/bytes.rsp -o /bytes.o',
        '-nostdlib /crt.o /probe.o /bytes.o -lc -o /direct', '!/direct',
        '/embed.c -ltcc -o /embed', '!/embed', '!/embedded',
    ]
    results = suite['run_batch'](work,bin_dir,extra,commands,memory=256)
    for cmd,(status,out) in zip(commands,results,strict=True):
        assert status == 0, (cmd,status,out[:500])
        if cmd.startswith('!') and cmd != '!/embed':
            assert b'byte string checks passed' in out, (cmd,out)
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    refs = symbols(fs.read('/probe.o'))
    raw = symbols(fs.read('/bytes.o'))
    entries, index = inspect(fs.read(LIB+'LIBC.A'))
    members, providers = dict(entries), dict(index)
    names = set()
    for unit, functions in EXPORTS.items():
        obj = unit+'.o'
        compiled = symbols(members[obj])
        for name in functions:
            assert refs[name][1] == 0 and providers[name] == obj, name
            for syms in (raw,compiled):
                assert syms[name][0] == 1 and syms[name][1], (name,syms[name])
            names.add(name)
    assert len(names) == 21
    print('PASS 21 newlib byte APIs, 2048 search pairs and 1024 alignment cases in four link modes')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='ktbytes.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
