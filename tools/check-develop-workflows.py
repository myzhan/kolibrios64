#!/usr/bin/env python3
"""Run the recorded original program paths against one set of K64 binaries."""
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
DEVELOP = {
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


FILES = {
    'lod': ['LOD', 'OPENDIAL'],
    'archive-paths': ['MINIZIP', 'MINIUNZ', 'UNZ'],
    'managers-paths': ['KFM', 'KFAR'],
    # DGEN_OPEN belongs to programs/fs/wrap_open, the rest to programs/emulator.
    'emulator-paths': ['DGEN_OPEN', 'DGEN', 'CHIP8', 'E80'],
}
GROUPS = {
    'develop': (('develop',), DEVELOP),
    'files-emulators': (('fs', 'emulator'), FILES),
    'all': (('develop', 'fs', 'emulator'), {**DEVELOP, **FILES}),
}


def targets(groups, suites):
    prefixes = tuple(f'programs/{group}/' for group in groups)
    with (ROOT / 'docs/PROGRAM-PATHS.csv').open(newline='') as source:
        paths = [row['install_path'] for row in csv.DictReader(source)
                 if row['original_target'].startswith(prefixes)]
    by_name = {Path(path).name: path for path in paths}
    if len(by_name) != len(paths):
        raise ValueError('duplicate original program name')
    names = {name for group in suites.values() for name in group}
    if names != by_name.keys():
        raise ValueError(f'update original workflow list for {sorted(names ^ by_name.keys())}')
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
    parser.add_argument('--group', choices=GROUPS, default='develop',
                        help='all runs every recorded workflow category, including development')
    args = parser.parse_args()
    if args.jobs < 1:
        parser.error('--jobs must be positive')
    groups, suites = GROUPS[args.group]
    programs = targets(groups, suites)
    work = Path(tempfile.mkdtemp(prefix='develop-', dir=ROOT / 'build'))
    print('Logs', work, flush=True)
    failed = set()
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        jobs = {pool.submit(run, name, args.bin_dir.resolve(), work): name for name in suites}
        for result in as_completed(jobs):
            name = jobs[result]
            if result.result() != 0:
                failed.update(suites[name])
                print('FAIL', name, work / f'{name}.log', flush=True)
            else:
                print('PASS', name, flush=True)
    for name in sorted(failed):
        print('Unverified', programs[name])
    print(f'Original {args.group} workflows: {len(programs)-len(failed)}/{len(programs)}')
    return bool(failed)


if __name__ == '__main__':
    sys.exit(main())
