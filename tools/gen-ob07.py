#!/usr/bin/env python3
"""Cross-build the K64 seed from the original Linux x64 Oberon-07 compiler."""
import argparse
import os
from pathlib import Path
import shutil
import struct
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
APP = ROOT / 'user/ob07'


def generate(work, args):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    entry = work / 'entry.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", APP / 'entry.asm', entry],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    raw = entry.read_bytes()
    assert len(raw) == 32
    source = shutil.copytree(APP / 'source', work / 'source')
    start = ('(* Generated from entry.asm by fasm2. *)\nMODULE K64Start;\nIMPORT WR := WRITER;\n'
             'PROCEDURE emit*;\nBEGIN\n' + ''.join('    WR.WriteByte(%d);\n' % x for x in raw)
             + 'END emit;\nEND K64Start.\n')
    (source / 'K64Start.ob07').write_text(start)
    shutil.copytree(APP / 'lib', work / 'lib')
    cross = work / 'cross'
    seed = work / 'compiler.bin'
    runner = [args.runner.resolve()] if args.runner else []
    for compiler, target, output in ((args.compiler.resolve(), 'linux64exe', cross),
                                     (cross, 'kos64exe', seed)):
        subprocess.run([*runner, compiler, source / 'Compiler.ob07', target,
                        '-out', output, '-stk', '4'], check=True)
    image = seed.read_bytes()
    assert struct.unpack_from('<8sIIQ', image) == (b'K64APP01', 24, 32, 1)
    assert image[32:64] == raw
    asm = '; Oberon-07 self-hosted seed. See tools/gen-ob07.py and source/*.ob07.\n'
    asm += ''.join("db " + ','.join(map(str, image[i:i+32])) + '\n'
                   for i in range(0, len(image), 32))
    for path, data in ((APP / 'source/K64Start.ob07', start), (APP / 'ob07.asm', asm)):
        if args.check:
            if path.read_text() != data:
                raise SystemExit(f'Stale {path}')
        else:
            path.write_text(data)
    print('PASS native Oberon-07 seed', len(image), 'bytes')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--compiler', type=Path, required=True, help='upstream Linux AMD64 compiler')
    parser.add_argument('--runner', type=Path, help='optional host runner for Linux AMD64 executables')
    parser.add_argument('--check', action='store_true')
    with tempfile.TemporaryDirectory(prefix='k64-ob07-') as tmp:
        generate(Path(tmp), parser.parse_args())
