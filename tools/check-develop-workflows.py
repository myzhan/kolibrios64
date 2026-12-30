#!/usr/bin/env python3
"""Run the original development paths against one set of K64 binaries."""
import argparse
import csv
from concurrent.futures import ThreadPoolExecutor, as_completed
import os
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
TESTS = ROOT / 'tests/stage2-desktop'
# A path is credited only if every suite listed against it succeeds.
SUITES = {
    'koldbg': ['KOLDBG'],
    'develop-3d': ['TEST_GLU1', 'TEST_GLU2', 'TEXTURES1', 'GEARS', 'INFO3DS', 'INFO3DS_U'],
    'tinybas': ['TINYBASIC'],
    'develop-paths': ['FASM', 'OBJCONV', 'TCC', 'C--'],
    'cobj-coff': ['COBJ'],
    'thread': ['THREAD'],
    'tinypad-ktcc': ['TINYPAD'],
    'cedit-path': ['CEDIT'],
    'mtdbg-ktcc': ['MTDBG', 'KOLDBG'],
    'entropyview-charsets': ['ENTROPYV', 'CHARSETS'],
    'h2d2b': ['H2D2B'],
    'console-examples': ['CONGET', 'TESTCON2'],
    'heed': ['HEED'],
    'mstate-scancode': ['MSTATE', 'SCANCODE'],
    'circle': ['CIRCLE'],
}


def targets():
    with (ROOT / 'docs/PROGRAM-PATHS.csv').open(newline='') as source:
        paths = [row['install_path'] for row in csv.DictReader(source)
                 if row['original_target'].startswith('programs/develop/')]
    by_name = {Path(path).name: path for path in paths}
    if len(by_name) != len(paths):
        raise ValueError('duplicate development program name')
    names = {name for group in SUITES.values() for name in group}
    if names != by_name.keys():
        raise ValueError(f'update development workflow list for {sorted(names ^ by_name.keys())}')
    return by_name


def run(name, bin_dir, work):
    command = [sys.executable, '-Bu', str(TESTS / f'check-{name}.py'), '--bin-dir', str(bin_dir)]
    if name == 'cobj-coff':
        command.append('--require-upstream')
    env = dict(os.environ, K64_TEST_FAILURE_DIR=str(work / name))
    with (work / f'{name}.log').open('wb') as log:
        return subprocess.run(command, cwd=ROOT, env=env, stdout=log, stderr=subprocess.STDOUT).returncode


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--jobs', type=int, default=2)
    args = parser.parse_args()
    if args.jobs < 1:
        parser.error('--jobs must be positive')
    programs = targets()
    work = Path(tempfile.mkdtemp(prefix='develop-', dir=ROOT / 'build'))
    print('Logs', work, flush=True)
    failed = set()
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        jobs = {pool.submit(run, name, args.bin_dir.resolve(), work): name for name in SUITES}
        for result in as_completed(jobs):
            name = jobs[result]
            if result.result() != 0:
                failed.update(SUITES[name])
                print('FAIL', name, work / f'{name}.log', flush=True)
            else:
                print('PASS', name, flush=True)
    for name in sorted(failed):
        print('Unverified', programs[name])
    print(f'Original development workflows: {len(programs)-len(failed)}/{len(programs)}')
    return bool(failed)


if __name__ == '__main__':
    sys.exit(main())
