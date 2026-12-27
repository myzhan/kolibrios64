#!/usr/bin/env python3
"""Compile each installed KTCC sys header first in a fresh translation unit."""
import argparse
import json
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']


def check(work, bin_dir):
    prefix = suite['SDK'] + 'INCLUDE/'
    paths = json.loads((ROOT/'user/desktop-manifest.json').read_text())
    headers = sorted(p[len(prefix):].lower() for p in paths
                     if p.startswith(prefix + 'SYS/') and p.endswith('.H'))
    assert 'sys/file.h' in headers and 'sys/ksys.h' in headers
    files, commands = {}, []
    for i, name in enumerate(headers):
        source = work/f'h{i}.c'
        # Repeat each include after the umbrella to exercise the include guard.
        source.write_text(f'#include <{name}>\n#include <sys/ksys.h>\n'
                          f'#include <{name}>\nint probe(void) {{ return sizeof(void *); }}\n')
        files['/' + source.name.upper()] = source
        commands.append(f'-Werror -c /h{i}.c -o /h{i}.o')
    results = suite['run_batch'](work, bin_dir, files, commands)
    failed = [(name, code, output[:512]) for name, (code, output)
              in zip(headers, results, strict=True) if code]
    assert not failed, failed
    print(f'PASS {len(headers)} installed KTCC sys headers as first and repeated includes')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-headers.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
