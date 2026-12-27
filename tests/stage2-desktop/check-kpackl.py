#!/usr/bin/env python3
"""Run the silent KPACKL packer on a writable application and execute it."""
import argparse
import lzma
from pathlib import Path
import runpy
import struct
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']
TOOL = '/SYS/DEVELOP/KPACKL'
PACK = '!'+TOOL+' '


def run(work, bin_dir, inputs, commands, expected, *, disk_mib=40):
    paths = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    files = {TOOL: paths[TOOL], '/PROGRAMS/KPACKL.BIN': paths['/PROGRAMS/KPACKL.BIN']}
    # Manifest entries are read-only. Create the editable copies inside K64.
    code = '''#include <stdio.h>
static unsigned char buf[32768];
int main(void) {
    FILE *src, *dst;
    size_t n;
'''
    for i, (name, data) in enumerate(inputs.items()):
        key = f'/s{i}.dat'
        path = work/key[1:]
        path.write_bytes(data)
        files[key] = path
        code += f'''
    src=fopen("{key}","rb"); dst=fopen("{name}","wb");
    if(!src || !dst) return 1;
    while((n=fread(buf,1,sizeof buf,src))) if(fwrite(buf,1,n,dst)!=n) return 2;
    if(ferror(src) || fclose(src) || fclose(dst)) return 3;
'''
    program = work/'copy.c'
    program.write_text(code+'    return 0;\n}\n')
    files['/copy.c'] = program
    cases = ['-run /copy.c', *commands]
    results = suite['run_batch'](work, bin_dir, files, cases, memory=256, disk_mib=disk_mib)
    for cmd, (rc, log), status in zip(cases, results, [0, *expected], strict=True):
        assert rc == status and not log, (cmd, rc, log[:300])
    return suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read


def check(work, bin_dir):
    # 12 MiB would require >64 MiB from the former single fixed heap.
    size = 12*1024*1024
    entry = size-64
    raw = bytearray(size)
    struct.pack_into('<8sIIQIIIIII', raw, 0, b'K64APP01', 48, entry, 5, 0, 0, 0, 0, size, 4096)
    raw[entry:entry+9] = bytes.fromhex('bf2a00000031c00f05')
    inputs = {'/far.bin': raw, '/my file.dat': b'abc'*5000, '/tiny': b'hello',
              '/kernel.mnt': b'not a kernel'*500, '/skip': b'x'*4096}
    commands = [PACK+'far.bin', '!/far.bin', '!/PROGRAMS/KPACKL.BIN "/my file.dat"',
                PACK+'/tiny', PACK+'/kernel.mnt', PACK+'/skip extra', PACK+'"/skip',
                PACK+'/s0.dat', PACK+'/missing', PACK.rstrip()]
    read = run(work, bin_dir, inputs, commands, [0, 42]+[0]*(len(commands)-2))
    for path in ('/far.bin', '/my file.dat'):
        blob = read(path)
        assert len(blob) < len(inputs[path])
        assert struct.unpack_from('<4sII', blob) == (b'KPCK', len(inputs[path]), 1)
        stream = blob[11:12]+blob[12:16][::-1]+blob[16:]
        decoder = lzma.LZMADecompressor(format=lzma.FORMAT_RAW,
                                        filters=[dict(id=lzma.FILTER_LZMA1, dict_size=1<<20)])
        assert decoder.decompress(stream, max_length=len(inputs[path])) == inputs[path]
    for path in ('/tiny', '/kernel.mnt', '/skip'):
        assert read(path) == inputs[path]
    assert read('/s0.dat') == raw
    print('PASS silent in-place KPACKL, 12 MiB segmented executable returned 42, independent LZMA')
    print('PASS spaces, relative name, ignored invalid commands, non-kernel and read-only protection')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-kpackl.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
