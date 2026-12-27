#!/usr/bin/env python3
"""Compile a project containing PaulCodeman's original C-- Base64 encoder."""
import argparse
import base64
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
EXAMPLES = '/KOLIBRIOS/DEVELOP/C--/EXAMPLES/'


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/CMM.BIN',
             EXAMPLES + 'ENCODE.C', EXAMPLES + 'BASE64.H')
    manifest = {p: files[p] for p in paths}
    # Check the installed input against the original cmm_apps lib/base64.h.
    assert (ROOT / manifest[EXAMPLES + 'BASE64.H']).read_bytes() == (HERE / 'cmm/base64.h').read_bytes()

    def add(path, data):
        local = work / ('payload' + str(len(manifest)))
        local.write_bytes(data)
        manifest[path] = local

    samples = {'large': bytes(range(256))*25 + b'\0\xff',
               'one': b'\0', 'two': b'\xff\0', 'empty': b''}
    for name, data in samples.items():
        add('/' + name.upper(), data)
    add('/SAFE', b'input')
    add('/SAFE.B64', b'preserve existing')
    add('/CYCLE.C', b'#include "dir/recursive.cmm"\nvoid main(){}\n')
    add('/DIR/RECURSIVE.CMM', b'#include "recursive.cmm"\n')
    add('/PROBE.C', br'''
        // #include "dir/recursive.cmm"
        #include "dir\api.cmm"
        void main() {
            byte a[32];
            addr high=#a;
            IF (high<=0xffffffffu) exit(1);
            IF (store(3, high, 123)!=16) exit(2);
            IF (DSBYTE[high]!=123) exit(3);
            IF (sizeof(dword)!=4) exit(4);
            k64_write("pointer width OK\r\n",18);
        }
    ''')
    add('/DIR/API.CMM', b'#include "impl.h"\n')
    add('/DIR/IMPL.H', b'''
        dword store(dword n, out, value) {
            ESBYTE[out]=value;
            return sizeof(n)+sizeof(out)+sizeof(value);
        }
    ''')

    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    with setup['machine'](work / 'vm', bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](work / 'vm', disk)

        def execute(command, text=None, status=0):
            run(command)
            if text:
                line(text)
            line(f'[Program exited] Status {status}')
            ui.key('esc')

        def read(path):
            return ktcc['Fat32'](disk.read_bytes(), long_names=True).read(path)

        execute('cmm -Werror -o /enc.bin ' + EXAMPLES.lower() + 'encode.c', 'C--: /enc.bin')
        execute('term --exec /enc.bin', 'S2V2aW4gdmFuIFpvbm5ldmVsZA==')
        for name, data in samples.items():
            execute('term --exec /enc.bin /' + name, 'Created /' + name + '.b64')
            assert read('/' + name.upper() + '.B64') == base64.b64encode(data)
        execute('term --exec /enc.bin /safe', 'Read failed or output unavailable', 1)
        assert read('/SAFE.B64') == b'preserve existing'
        execute('term --exec /enc.bin /missing', 'Cannot open input', 1)
        print('PASS original Base64 sample, binary chunks, padding, empty input and file errors')
        execute('cmm -Werror -o /probe.bin /probe.c', 'C--: /probe.bin')
        execute('term --exec /probe.bin', 'pointer width OK')
        image = read('/PROBE.BIN')
        execute('cmm -o /probe.bin /cycle.c', status=1)
        assert read('/PROBE.BIN') == image
        print('PASS nested relative includes, address width, scalar widths and include cycles')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-cmm-source.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
