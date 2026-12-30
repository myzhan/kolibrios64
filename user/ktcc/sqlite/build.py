#!/usr/bin/env python3
"""Unpack or reproduce the native KTCC SQLite 3.36.0 CLI and C amalgamation."""
import argparse
import lzma
import os
from pathlib import Path
import shutil
import struct
import subprocess
import sys
import tempfile
import zipfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
SOURCES = ('sqlite3.c', 'sqlite3.h')
IMAGE = 'cli.img'


def unpack(out):
    out.mkdir(parents=True, exist_ok=True)
    for name in (*SOURCES, IMAGE):
        data = lzma.decompress((HERE/(name+'.xz')).read_bytes())
        (out/name).write_bytes(data)
    # Ship only the small archive on the boot volume. Keep the build
    # reproducible regardless of the working tree timestamps or host OS.
    with zipfile.ZipFile(out/'sqlite.zip', 'w') as archive:
        for name in (*SOURCES, 'engine.c', 'vfs.c', 'cli.c'):
            member = zipfile.ZipInfo('SQLITE/'+name.upper())
            member.create_system = 0
            source = (out if name in SOURCES else HERE)/name
            archive.writestr(member, source.read_bytes(), zipfile.ZIP_DEFLATED, 9)
    magic, header, start, flags, entry, rx, rw = struct.unpack_from('<8sIIQQII', data)
    if (magic, header, start, flags) != (b'K64APP01', 24, 40, 1) or rx+rw != len(data):
        raise ValueError('expected a compact K64APP01 command image')
    if not 0x100400000+224 <= entry < 0x100400000+rx:
        raise ValueError('SQLite entry point outside text')
    (out/'meta.inc').write_text(f'kt_entry = {entry:#x}\nkt_source = {rx}\nkt_count = {rw}\n')


def reproduce(work, args):
    source = args.source/'contrib/sdk/sources/sqlite3'
    for name in SOURCES:
        shutil.copyfile(source/name, work/name)
    for name in ('engine.c', 'vfs.c', 'cli.c'):
        shutil.copyfile(HERE/name, work/name)
    shutil.copytree(HERE.parent/'include', work/'include')
    compiler = args.host
    if compiler is None:
        compiler = work/'ktcc'
        subprocess.run([sys.executable, '-B', ROOT/'tools/gen-ktcc.py', '--source',
                        args.source, '--host-only', compiler], check=True)
    else:
        compiler = compiler.resolve()
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    assembler = Path(os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')).resolve()
    for lib in ('libm', 'libtcc1'):
        subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE.parent/'lib'/(lib+'.inc'),
                        work/(lib+'.a')], env=dict(os.environ, INCLUDE=str(fork/'include')), check=True)
    for command in ('-Werror -Iinclude -c engine.c -o sql.o',
                    '-Werror -Iinclude -L. sql.o vfs.c cli.c -lm -o cli.img'):
        subprocess.run([compiler, command], cwd=work, check=True)
    for name in (*SOURCES, IMAGE):
        data = (work/name).read_bytes()
        packed = HERE/(name+'.xz')
        if args.refresh:
            packed.write_bytes(lzma.compress(data, preset=6))
        elif lzma.decompress(packed.read_bytes()) != data:
            raise SystemExit(f'{packed} differs from the current KTCC build')
        print(name, len(data), 'bytes')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument('--unpack', type=Path, metavar='DIR', help='offline input for fasm2 and the FAT image')
    mode.add_argument('--check', action='store_true', help='rebuild from local upstream and compare bytes')
    mode.add_argument('--refresh', action='store_true', help='replace source and executable snapshots')
    parser.add_argument('--source', type=Path, default=ROOT.parent/'kolibrios')
    parser.add_argument('--host', type=Path, help='existing gen-ktcc.py --host-only development compiler')
    args = parser.parse_args()
    if args.unpack:
        unpack(args.unpack)
    else:
        with tempfile.TemporaryDirectory(prefix='k64-sqlite.') as temp:
            reproduce(Path(temp), args)
